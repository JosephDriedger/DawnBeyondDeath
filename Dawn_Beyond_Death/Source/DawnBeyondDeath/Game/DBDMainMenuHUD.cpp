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

// ─────────────────────────────────────────────────────────────────────────────
// SDBDMainMenuWidget - pure Slate, no UMG asset. The world shows through it (ADBDMenuBackdrop); the left side darkens to
// carry a column with the title and the entries. Settings and Controls open as panels over the scene.
// ─────────────────────────────────────────────────────────────────────────────
class SDBDMainMenuWidget : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SDBDMainMenuWidget) {}
		SLATE_ARGUMENT(bool, bShowContinue)
		SLATE_EVENT(FDBDMainMenuAction, OnNewGame)
		SLATE_EVENT(FDBDMainMenuAction, OnContinue)
		SLATE_EVENT(FDBDMainMenuAction, OnQuit)
	SLATE_END_ARGS()

	enum EPage : int32 { Main = 0, Settings = 1, Controls = 2, ConfirmNew = 3 };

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
		// With a journey to lose, New Game asks first.
		const bool bHasSave = InArgs._bShowContinue;
		TSharedRef<SDBDMenuButton> NewGameEntry = AddEntry(LOCTEXT("NewGame", "New Game"), FDBDMenuClicked::CreateLambda([this, NewGame, bHasSave]()
		{
			if (bHasSave) { ShowPage(ConfirmNew); } else { NewGame.ExecuteIfBound(); }
		}));
		if (!FirstEntry.IsValid()) FirstEntry = NewGameEntry;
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
						+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 0.0f, 0.0f, 10.0f))[DBDUI::Heading(LOCTEXT("BeginAgain", "Begin again?"))]
						+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 0.0f, 0.0f, 18.0f))[DBDUI::Rule()]
						+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 0.0f, 0.0f, 28.0f))
						[
							SNew(STextBlock).Text(LOCTEXT("BeginAgainLine", "The journey so far will be lost.")).Font(DBDUI::Font("Light", 18)).ColorAndOpacity(DBDUI::InkDim)
						]
						+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 0.0f, 0.0f, 10.0f))
						[
							SAssignNew(KeepEntry, SDBDMenuButton).Label(LOCTEXT("Keep", "Keep my journey"))
							.OnClicked(FDBDMenuClicked::CreateLambda([this]() { ShowPage(Main); }))
						]
						+ SVerticalBox::Slot().AutoHeight()
						[
							SNew(SDBDMenuButton).Label(LOCTEXT("Begin", "Begin again")).bDim(true)
							.OnClicked(FDBDMenuClicked::CreateLambda([NewGame]() { NewGame.ExecuteIfBound(); }))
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
};

// ─────────────────────────────────────────────────────────────────────────────
// ADBDMainMenuHUD
// ─────────────────────────────────────────────────────────────────────────────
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

	UDBDGameInstance* GI = Cast<UDBDGameInstance>(GetGameInstance());
	MenuWidget = SNew(SDBDMainMenuWidget)
		.bShowContinue(GI && GI->HasSaveGame())
		.OnNewGame(FDBDMainMenuAction::CreateUObject(this, &ADBDMainMenuHUD::HandleNewGame))
		.OnContinue(FDBDMainMenuAction::CreateUObject(this, &ADBDMainMenuHUD::HandleContinue))
		.OnQuit(FDBDMainMenuAction::CreateUObject(this, &ADBDMainMenuHUD::HandleQuit));

	if (GEngine && GEngine->GameViewport)
	{
		GEngine->GameViewport->AddViewportWidgetContent(MenuWidget.ToSharedRef(), 100);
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
	if (MenuWidget.IsValid() && GEngine && GEngine->GameViewport)
	{
		GEngine->GameViewport->RemoveViewportWidgetContent(MenuWidget.ToSharedRef());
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

void ADBDMainMenuHUD::HandleQuit()
{
	if (APlayerController* PC = GetOwningPlayerController())
	{
		UKismetSystemLibrary::QuitGame(this, PC, EQuitPreference::Quit, false);
	}
}

#undef LOCTEXT_NAMESPACE
