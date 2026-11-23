#include "Game/DBDMainMenuHUD.h"
#include "Game/DBDAudio.h"
#include "Game/DBDControls.h"
#include "Game/DBDGameInstance.h"
#include "Game/DBDMenuBackdrop.h"
#include "Game/DBDSettingsWidget.h"
#include "Game/DBDTravel.h"
#include "Game/DBDUIStyle.h"
#include "Engine/GameViewportClient.h"
#include "Framework/Application/SlateApplication.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Styling/CoreStyle.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SWidgetSwitcher.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/SCompoundWidget.h"
#include "Widgets/SOverlay.h"
#include "Widgets/Text/STextBlock.h"

#define LOCTEXT_NAMESPACE "DBDMainMenu"

DECLARE_DELEGATE(FDBDMainMenuAction);
DECLARE_DELEGATE_OneParam(FDBDMainMenuSlotAction, int32 /*Slot*/);

// ─────────────────────────────────────────────────────────────────────────────
// SDBDMainMenuWidget - pure Slate, no UMG asset. The world shows through it (ADBDMenuBackdrop); the left side darkens to
// carry a column with the title and the entries. Settings and Controls open as panels over the scene.
// ─────────────────────────────────────────────────────────────────────────────
class SDBDMainMenuWidget : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SDBDMainMenuWidget) {}
		SLATE_ARGUMENT(bool, bShowContinue)
		/** Set when every slot holds a journey: what a new one would replace (empty otherwise). */
		SLATE_ARGUMENT(FText, FullLine)
		/** One label per slot for the Load Game page, and whether the slot holds a journey. */
		SLATE_ARGUMENT(TArray<FText>, SlotLabels)
		SLATE_ARGUMENT(TArray<bool>, SlotUsed)
		SLATE_EVENT(FDBDMainMenuSlotAction, OnLoadSlot)
		SLATE_EVENT(FDBDMainMenuSlotAction, OnDeleteSlot)
		SLATE_EVENT(FDBDMainMenuAction, OnNewGame)
		SLATE_EVENT(FDBDMainMenuAction, OnContinue)
		SLATE_EVENT(FDBDMainMenuAction, OnQuit)
	SLATE_END_ARGS()

	enum EPage : int32 { Main = 0, Settings = 1, Controls = 2, ConfirmNew = 3, Load = 4, Delete = 5, ConfirmDelete = 6 };

	void Construct(const FArguments& InArgs)
	{
		TSharedRef<SVerticalBox> Entries = SNew(SVerticalBox);
		auto AddEntry = [&Entries](const FText& Label, FDBDMenuClicked OnClicked) -> TSharedRef<SDBDMenuButton>
		{
			TSharedRef<SDBDMenuButton> B = SNew(SDBDMenuButton).Label(Label).OnClicked(OnClicked);
			Entries->AddSlot().AutoHeight().HAlign(HAlign_Left).Padding(FMargin(0.0f, 0.0f, 0.0f, 12.0f))[B];
			return B;
		};
		const FDBDMainMenuAction NewGame = InArgs._OnNewGame, Continue = InArgs._OnContinue, Quit = InArgs._OnQuit;
		// Continue comes first when there is a save to continue.
		if (InArgs._bShowContinue)
		{
			FirstEntry = AddEntry(LOCTEXT("Continue", "Continue"), FDBDMenuClicked::CreateLambda([Continue]() { Continue.ExecuteIfBound(); }));
		}
		// A new journey goes into a free slot; only when every slot is used does New Game ask before it replaces one.
		const bool bFull = !InArgs._FullLine.IsEmpty();
		TSharedRef<SDBDMenuButton> NewGameEntry = AddEntry(LOCTEXT("NewGame", "New Game"), FDBDMenuClicked::CreateLambda([this, NewGame, bFull]()
		{
			if (bFull) { ShowPage(ConfirmNew); } else { NewGame.ExecuteIfBound(); }
		}));
		if (!FirstEntry.IsValid()) FirstEntry = NewGameEntry;
		if (InArgs._bShowContinue)
		{
			AddEntry(LOCTEXT("LoadGame", "Load Game"), FDBDMenuClicked::CreateLambda([this]() { ShowPage(Load); }));
			AddEntry(LOCTEXT("DeleteGame", "Delete Journey"), FDBDMenuClicked::CreateLambda([this]() { ShowPage(Delete); }));
		}

		// The Load Game page: one button per slot, the empty ones dim and doing nothing.
		TSharedRef<SVerticalBox> SlotButtons = SNew(SVerticalBox);
		for (int32 i = 0; i < InArgs._SlotLabels.Num(); ++i)
		{
			const bool bUsed = InArgs._SlotUsed.IsValidIndex(i) && InArgs._SlotUsed[i];
			const FDBDMainMenuSlotAction LoadSlot = InArgs._OnLoadSlot;
			TSharedRef<SDBDMenuButton> SlotButton = SNew(SDBDMenuButton).Label(InArgs._SlotLabels[i]).Size(20).bDim(!bUsed)
				.OnClicked(FDBDMenuClicked::CreateLambda([LoadSlot, i, bUsed]() { if (bUsed) LoadSlot.ExecuteIfBound(i); }));
			if (bUsed && !LoadFirst.IsValid()) LoadFirst = SlotButton;
			SlotButtons->AddSlot().AutoHeight().Padding(FMargin(0.0f, 0.0f, 0.0f, 10.0f))[SlotButton];
		}

		// The Delete Journey page: the same list; picking a journey asks before it is gone.
		TSharedRef<SVerticalBox> DeleteButtons = SNew(SVerticalBox);
		for (int32 i = 0; i < InArgs._SlotLabels.Num(); ++i)
		{
			const bool bUsed = InArgs._SlotUsed.IsValidIndex(i) && InArgs._SlotUsed[i];
			TSharedRef<SDBDMenuButton> DeleteButton = SNew(SDBDMenuButton).Label(InArgs._SlotLabels[i]).Size(20).bDim(!bUsed)
				.OnClicked(FDBDMenuClicked::CreateLambda([this, i, bUsed]() { if (bUsed) { PendingDelete = i; ShowPage(ConfirmDelete); } }));
			if (bUsed && !DeleteFirst.IsValid()) DeleteFirst = DeleteButton;
			DeleteButtons->AddSlot().AutoHeight().Padding(FMargin(0.0f, 0.0f, 0.0f, 10.0f))[DeleteButton];
		}
		const TArray<FText> SlotLabelsCopy = InArgs._SlotLabels;
		const FDBDMainMenuSlotAction DeleteSlot = InArgs._OnDeleteSlot;
		AddEntry(LOCTEXT("Controls", "Controls"), FDBDMenuClicked::CreateLambda([this]() { ShowPage(Controls); }));
		AddEntry(LOCTEXT("Settings", "Settings"), FDBDMenuClicked::CreateLambda([this]() { ShowPage(Settings); }));
		AddEntry(LOCTEXT("Quit", "Quit"), FDBDMenuClicked::CreateLambda([Quit]() { Quit.ExecuteIfBound(); }));

		// The left-hand shade: solid behind the column, then fading out over the world in steps.
		TSharedRef<SHorizontalBox> Shade = SNew(SHorizontalBox)
			+ SHorizontalBox::Slot().AutoWidth()[ShadeStrip(FVector2D(700.0f, 0.0f), 0.78f)];
		for (int32 i = 1; i <= 12; ++i)      // fine steps, so the fade has no visible bands
		{
			const float T = i / 13.0f;
			Shade->AddSlot().AutoWidth()[ShadeStrip(FVector2D(26.0f, 0.0f), 0.78f * (1.0f - T) * (1.0f - T))];
		}
		TSharedRef<SVerticalBox> Floor = SNew(SVerticalBox);
		for (int32 i = 1; i <= 10; ++i)
		{
			Floor->AddSlot().AutoHeight()[ShadeStrip(FVector2D(0.0f, 18.0f), 0.04f * i)];
		}

		ChildSlot
		[
			SNew(SOverlay)
			+ SOverlay::Slot()[Shade]
			// the bottom of the screen darkens a little too, under the world
			+ SOverlay::Slot().VAlign(VAlign_Bottom)[Floor]
			+ SOverlay::Slot()
			[
				SAssignNew(Switcher, SWidgetSwitcher)
				// Main: title and entries, left-aligned
				+ SWidgetSwitcher::Slot().HAlign(HAlign_Left).VAlign(VAlign_Center).Padding(FMargin(120.0f, 0.0f, 0.0f, 40.0f))
				[
					SNew(SVerticalBox)
					+ SVerticalBox::Slot().AutoHeight()
					[
						SNew(STextBlock).Text(LOCTEXT("Dawn", "DAWN BEYOND"))
						.Font(DBDUI::Font("Light", 50, 420)).ColorAndOpacity(DBDUI::Ink)
						.ShadowOffset(FVector2D(0.0f, 3.0f)).ShadowColorAndOpacity(FLinearColor(0.0f, 0.0f, 0.0f, 0.8f))
					]
					+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, -6.0f, 0.0f, 0.0f))
					[
						SNew(STextBlock).Text(LOCTEXT("Death", "DEATH"))
						.Font(DBDUI::Font("Bold", 76, 520)).ColorAndOpacity(DBDUI::Ink)
						.ShadowOffset(FVector2D(0.0f, 3.0f)).ShadowColorAndOpacity(FLinearColor(0.0f, 0.0f, 0.0f, 0.8f))
					]
					+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 18.0f, 0.0f, 54.0f))[DBDUI::Rule(300.0f)]
					+ SVerticalBox::Slot().AutoHeight()[Entries]
				]
				+ SWidgetSwitcher::Slot().HAlign(HAlign_Center).VAlign(VAlign_Center)
				[
					SNew(SDBDSettingsWidget).OnBack(FDBDSettingsBack::CreateLambda([this]() { ShowPage(Main); }))
				]
				+ SWidgetSwitcher::Slot().HAlign(HAlign_Center).VAlign(VAlign_Center)
				[
					SNew(SDBDControlsWidget).OnBack(FDBDControlsBack::CreateLambda([this]() { ShowPage(Main); }))
				]
				+ SWidgetSwitcher::Slot().HAlign(HAlign_Center).VAlign(VAlign_Center)
				[
					DBDUI::Panel(
						SNew(SVerticalBox)
						+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 0.0f, 0.0f, 10.0f))[DBDUI::Heading(LOCTEXT("BeginAgain", "Begin Again?"))]
						+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 0.0f, 0.0f, 18.0f))[DBDUI::Rule()]
						+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 0.0f, 0.0f, 28.0f))
						[
							SNew(STextBlock).Text(InArgs._FullLine.IsEmpty() ? LOCTEXT("BeginAgainLine", "The journey so far will be lost.") : InArgs._FullLine)
							.Font(DBDUI::Font("Light", 18)).ColorAndOpacity(DBDUI::InkDim)
						]
						+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 0.0f, 0.0f, 10.0f))
						[
							SAssignNew(KeepEntry, SDBDMenuButton).Label(LOCTEXT("Keep", "Keep My Journey"))
							.OnClicked(FDBDMenuClicked::CreateLambda([this]() { ShowPage(Main); }))
						]
						+ SVerticalBox::Slot().AutoHeight()
						[
							SNew(SDBDMenuButton).Label(LOCTEXT("Begin", "Begin Again")).bDim(true)
							.OnClicked(FDBDMenuClicked::CreateLambda([NewGame]() { NewGame.ExecuteIfBound(); }))
						])
				]
				+ SWidgetSwitcher::Slot().HAlign(HAlign_Center).VAlign(VAlign_Center)
				[
					DBDUI::Panel(
						SNew(SVerticalBox)
						+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 0.0f, 0.0f, 10.0f))[DBDUI::Heading(LOCTEXT("LoadGameTitle", "Load Game"))]
						+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 0.0f, 0.0f, 18.0f))[DBDUI::Rule()]
						+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 0.0f, 0.0f, 18.0f))[SlotButtons]
						+ SVerticalBox::Slot().AutoHeight()
						[
							SNew(SDBDMenuButton).Label(LOCTEXT("LoadBack", "Back")).Size(18)
							.OnClicked(FDBDMenuClicked::CreateLambda([this]() { ShowPage(Main); }))
						])
				]
				+ SWidgetSwitcher::Slot().HAlign(HAlign_Center).VAlign(VAlign_Center)
				[
					DBDUI::Panel(
						SNew(SVerticalBox)
						+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 0.0f, 0.0f, 10.0f))[DBDUI::Heading(LOCTEXT("DeleteTitle", "Delete Journey"))]
						+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 0.0f, 0.0f, 18.0f))[DBDUI::Rule()]
						+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 0.0f, 0.0f, 18.0f))[DeleteButtons]
						+ SVerticalBox::Slot().AutoHeight()
						[
							SNew(SDBDMenuButton).Label(LOCTEXT("DeleteBack", "Back")).Size(18)
							.OnClicked(FDBDMenuClicked::CreateLambda([this]() { ShowPage(Main); }))
						])
				]
				+ SWidgetSwitcher::Slot().HAlign(HAlign_Center).VAlign(VAlign_Center)
				[
					DBDUI::Panel(
						SNew(SVerticalBox)
						+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 0.0f, 0.0f, 10.0f))[DBDUI::Heading(LOCTEXT("DeleteSure", "Delete This Journey?"))]
						+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 0.0f, 0.0f, 18.0f))[DBDUI::Rule()]
						+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 0.0f, 0.0f, 28.0f))
						[
							SNew(STextBlock)
							.Text_Lambda([this, SlotLabelsCopy]() { return SlotLabelsCopy.IsValidIndex(PendingDelete) ? SlotLabelsCopy[PendingDelete] : FText::GetEmpty(); })
							.Font(DBDUI::Font("Light", 18)).ColorAndOpacity(DBDUI::InkDim)
						]
						+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 0.0f, 0.0f, 10.0f))
						[
							SAssignNew(KeepDeleteEntry, SDBDMenuButton).Label(LOCTEXT("KeepIt", "Keep It"))
							.OnClicked(FDBDMenuClicked::CreateLambda([this]() { ShowPage(Main); }))
						]
						+ SVerticalBox::Slot().AutoHeight()
						[
							SNew(SDBDMenuButton).Label(LOCTEXT("DeleteIt", "Delete It")).bDim(true)
							.OnClicked(FDBDMenuClicked::CreateLambda([this, DeleteSlot]() { DeleteSlot.ExecuteIfBound(PendingDelete); }))
						])
				]
			]
		];
	}

	/** Where keyboard and gamepad navigation starts. */
	TSharedPtr<SWidget> GetFirstFocus() const { return FirstEntry.IsValid() ? StaticCastSharedPtr<SWidget>(FirstEntry->GetButton()) : nullptr; }

	virtual bool SupportsKeyboardFocus() const override { return true; }

	virtual FReply OnKeyDown(const FGeometry& MyGeometry, const FKeyEvent& InKeyEvent) override
	{
		const FKey Key = InKeyEvent.GetKey();
		if (Switcher.IsValid() && Switcher->GetActiveWidgetIndex() != Main && (Key == EKeys::Escape || Key == EKeys::Gamepad_FaceButton_Right))
		{
			ShowPage(Main);
			return FReply::Handled();
		}
		return SCompoundWidget::OnKeyDown(MyGeometry, InKeyEvent);
	}

	void ShowPage(EPage Page)
	{
		if (!Switcher.IsValid()) return;
		Switcher->SetActiveWidgetIndex(Page);
		if (Page == Main && FirstEntry.IsValid())
		{
			FSlateApplication::Get().SetAllUserFocus(FirstEntry->GetButton(), EFocusCause::SetDirectly);
		}
		if (Page == Load && LoadFirst.IsValid())
		{
			FSlateApplication::Get().SetAllUserFocus(LoadFirst->GetButton(), EFocusCause::SetDirectly);
		}
		if (Page == Delete && DeleteFirst.IsValid())
		{
			FSlateApplication::Get().SetAllUserFocus(DeleteFirst->GetButton(), EFocusCause::SetDirectly);
		}
		if (Page == ConfirmDelete && KeepDeleteEntry.IsValid())
		{
			// the safe choice has the focus here too
			FSlateApplication::Get().SetAllUserFocus(KeepDeleteEntry->GetButton(), EFocusCause::SetDirectly);
		}
		if (Page == ConfirmNew && KeepEntry.IsValid())
		{
			// the safe choice has the focus: Enter twice does not throw a journey away
			FSlateApplication::Get().SetAllUserFocus(KeepEntry->GetButton(), EFocusCause::SetDirectly);
		}
	}

private:
	/** A strip of shade; a zero in Size means "fill that way". */
	static TSharedRef<SWidget> ShadeStrip(const FVector2D& Size, float Alpha)
	{
		return SNew(SBox)
			.WidthOverride(Size.X > 0.0f ? FOptionalSize(Size.X) : FOptionalSize())
			.HeightOverride(Size.Y > 0.0f ? FOptionalSize(Size.Y) : FOptionalSize())
			[
				SNew(SBorder).BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush")).BorderBackgroundColor(FLinearColor(0.004f, 0.004f, 0.007f, Alpha))
			];
	}

	TSharedPtr<SWidgetSwitcher> Switcher;
	TSharedPtr<SDBDMenuButton> FirstEntry;
	TSharedPtr<SDBDMenuButton> KeepEntry;
	TSharedPtr<SDBDMenuButton> LoadFirst;
	TSharedPtr<SDBDMenuButton> DeleteFirst;
	TSharedPtr<SDBDMenuButton> KeepDeleteEntry;
	/** The slot the Delete Journey page has asked about. */
	int32 PendingDelete = -1;
};

// ─────────────────────────────────────────────────────────────────────────────
// ADBDMainMenuHUD
// ─────────────────────────────────────────────────────────────────────────────
namespace
{
	/** What a save slot reads like on the Load Game page: its number, where the journey stands, how it has gone, when. */
	FText SlotLabel(int32 Slot, const FDBDSaveSlotInfo& Info)
	{
		const FText Number = FText::AsNumber(Slot + 1);
		if (!Info.bExists)
		{
			return FText::Format(LOCTEXT("SlotEmpty", "{0}     Empty"), Number);
		}

		FText Place = LOCTEXT("PlaceAsh", "Ashen Rise");
		if (Info.LevelName.Contains(TEXT("Veilwood"))) Place = LOCTEXT("PlaceVeil", "Veilwood");
		else if (Info.LevelName.Contains(TEXT("Cathedral"))) Place = LOCTEXT("PlaceCath", "The Cathedral of Silence");
		else if (Info.LevelName.Contains(TEXT("BreakingDawn"))) Place = LOCTEXT("PlaceDawn", "The Breaking Dawn");

		const FText Falls = Info.TotalDeaths == 1 ? LOCTEXT("OneFall", "1 fall") : FText::Format(LOCTEXT("ManyFalls", "{0} falls"), FText::AsNumber(Info.TotalDeaths));
		if (Info.SavedAt.GetTicks() <= 0)
		{
			return FText::Format(LOCTEXT("SlotUsedNoDate", "{0}     {1}   /   {2}"), Number, Place, Falls);
		}
		// stored in UTC; shown in the player's own time
		const FDateTime Local = Info.SavedAt + (FDateTime::Now() - FDateTime::UtcNow());
		return FText::Format(LOCTEXT("SlotUsed", "{0}     {1}   /   {2}   /   {3}"), Number, Place, Falls, FText::FromString(Local.ToString(TEXT("%Y-%m-%d %H:%M"))));
	}
}

ADBDMainMenuHUD::ADBDMainMenuHUD()
{
	PrimaryActorTick.bCanEverTick = false;
}

void ADBDMainMenuHUD::BeginPlay()
{
	Super::BeginPlay();

	// The world behind the title, fading up out of black.
	GetWorld()->SpawnActor<ADBDMenuBackdrop>(ADBDMenuBackdrop::StaticClass(), FTransform::Identity);
	DBDTravel::FadeIn(this, 2.0f);

	BuildMenu();
}

void ADBDMainMenuHUD::BuildMenu()
{
	if (MenuWidget.IsValid() && GetWorld() && GetWorld()->GetGameViewport())
	{
		GetWorld()->GetGameViewport()->RemoveViewportWidgetContent(MenuWidget.ToSharedRef());
	}

	UDBDGameInstance* GI = Cast<UDBDGameInstance>(GetGameInstance());
	TArray<FText> SlotLabels;
	TArray<bool> SlotUsed;
	FText FullLine;
	if (GI)
	{
		for (int32 Slot = 0; Slot < UDBDGameInstance::SaveSlotCount; ++Slot)
		{
			const FDBDSaveSlotInfo Info = GI->GetSaveSlotInfo(Slot);
			SlotLabels.Add(SlotLabel(Slot, Info));
			SlotUsed.Add(Info.bExists);
		}
		if (GI->HasSaveGame() && GI->FirstEmptySaveSlot() < 0)
		{
			FullLine = FText::Format(LOCTEXT("FullLine", "Every slot holds a journey. The oldest, slot {0}, will be lost."), FText::AsNumber(GI->OldestSaveSlot() + 1));
		}
	}
	MenuWidget = SNew(SDBDMainMenuWidget)
		.bShowContinue(GI && GI->HasSaveGame())
		.FullLine(FullLine)
		.SlotLabels(SlotLabels)
		.SlotUsed(SlotUsed)
		.OnLoadSlot(FDBDMainMenuSlotAction::CreateUObject(this, &ADBDMainMenuHUD::HandleLoadSlot))
		.OnDeleteSlot(FDBDMainMenuSlotAction::CreateUObject(this, &ADBDMainMenuHUD::HandleDeleteSlot))
		.OnNewGame(FDBDMainMenuAction::CreateUObject(this, &ADBDMainMenuHUD::HandleNewGame))
		.OnContinue(FDBDMainMenuAction::CreateUObject(this, &ADBDMainMenuHUD::HandleContinue))
		.OnQuit(FDBDMainMenuAction::CreateUObject(this, &ADBDMainMenuHUD::HandleQuit));

	if (GetWorld() && GetWorld()->GetGameViewport())
	{
		GetWorld()->GetGameViewport()->AddViewportWidgetContent(MenuWidget.ToSharedRef(), 100);
	}

	if (APlayerController* PC = GetOwningPlayerController())
	{
		PC->SetShowMouseCursor(true);
		FInputModeUIOnly InputMode;
		// Focus on the first entry, so the keyboard and a gamepad can walk the menu without the mouse.
		const TSharedPtr<SWidget> First = MenuWidget->GetFirstFocus();
		InputMode.SetWidgetToFocus(First.IsValid() ? First : TSharedPtr<SWidget>(MenuWidget));
		InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
		PC->SetInputMode(InputMode);
	}
}

void ADBDMainMenuHUD::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (MenuWidget.IsValid() && GetWorld() && GetWorld()->GetGameViewport())
	{
		GetWorld()->GetGameViewport()->RemoveViewportWidgetContent(MenuWidget.ToSharedRef());
	}
	MenuWidget.Reset();

	Super::EndPlay(EndPlayReason);
}

void ADBDMainMenuHUD::HandleNewGame()
{
	if (UDBDGameInstance* GI = Cast<UDBDGameInstance>(GetGameInstance()))
	{
		GI->ResetForNewGame();
	}
	DBDTravel::FadeAndOpen(this, FName(TEXT("/Game/Maps/Regions/Lvl_AshenRise")));
}

void ADBDMainMenuHUD::HandleContinue()
{
	if (UDBDGameInstance* GI = Cast<UDBDGameInstance>(GetGameInstance()))
	{
		GI->LoadSaveGameAndTravel();
	}
}

void ADBDMainMenuHUD::HandleLoadSlot(int32 Slot)
{
	if (UDBDGameInstance* GI = Cast<UDBDGameInstance>(GetGameInstance()))
	{
		GI->LoadSaveGameAndTravel(Slot);
	}
}

void ADBDMainMenuHUD::HandleDeleteSlot(int32 Slot)
{
	if (UDBDGameInstance* GI = Cast<UDBDGameInstance>(GetGameInstance()))
	{
		GI->DeleteSaveSlot(Slot);
	}
	// Continue, Load Game and the list are made from the saves: make the menu again, once this button's click is over.
	GetWorldTimerManager().SetTimerForNextTick(this, &ADBDMainMenuHUD::BuildMenu);
}

void ADBDMainMenuHUD::HandleQuit()
{
	if (APlayerController* PC = GetOwningPlayerController())
	{
		UKismetSystemLibrary::QuitGame(this, PC, EQuitPreference::Quit, false);
	}
}

#undef LOCTEXT_NAMESPACE
