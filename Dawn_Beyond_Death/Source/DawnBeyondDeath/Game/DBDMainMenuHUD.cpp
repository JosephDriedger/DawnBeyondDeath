#include "Game/DBDMainMenuHUD.h"
#include "Game/DBDAudio.h"
#include "Game/DBDGameInstance.h"
#include "Game/DBDSettingsWidget.h"
#include "Engine/GameViewportClient.h"
#include "Widgets/Layout/SWidgetSwitcher.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Styling/CoreStyle.h"
#include "Widgets/SCompoundWidget.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/SOverlay.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Text/STextBlock.h"

DECLARE_DELEGATE(FDBDMainMenuAction);

// ─────────────────────────────────────────────────────────────────────────────
// SDBDMainMenuWidget - pure Slate, no UMG asset. Same approach as ADBDHUD's SDBDHUDWidget.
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

	void Construct(const FArguments& InArgs)
	{
		OnNewGame = InArgs._OnNewGame;
		OnContinue = InArgs._OnContinue;
		OnQuit = InArgs._OnQuit;

		TSharedRef<SVerticalBox> Buttons = SNew(SVerticalBox)
			+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center).Padding(FMargin(0.0f, 0.0f, 0.0f, 18.0f))
			[
				MakeMenuButton(TEXT("New Game"), FOnClicked::CreateSP(this, &SDBDMainMenuWidget::HandleNewGameClicked))
			];

		if (InArgs._bShowContinue)
		{
			Buttons->AddSlot().AutoHeight().HAlign(HAlign_Center).Padding(FMargin(0.0f, 0.0f, 0.0f, 18.0f))
			[
				MakeMenuButton(TEXT("Continue"), FOnClicked::CreateSP(this, &SDBDMainMenuWidget::HandleContinueClicked))
			];
		}

		Buttons->AddSlot().AutoHeight().HAlign(HAlign_Center).Padding(FMargin(0.0f, 0.0f, 0.0f, 18.0f))
		[
			MakeMenuButton(TEXT("Settings"), FOnClicked::CreateLambda([this]() { ShowSettings(true); return FReply::Handled(); }))
		];

		Buttons->AddSlot().AutoHeight().HAlign(HAlign_Center)
		[
			MakeMenuButton(TEXT("Quit"), FOnClicked::CreateSP(this, &SDBDMainMenuWidget::HandleQuitClicked))
		];

		ChildSlot
		[
			SNew(SOverlay)
			// Plain dark field - a background/art pass can replace this later.
			+ SOverlay::Slot()
			[
				SNew(SBorder)
				.BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush"))
				.BorderBackgroundColor(FLinearColor(0.008f, 0.008f, 0.012f, 1.0f))
			]
			+ SOverlay::Slot()
			.HAlign(HAlign_Center)
			.VAlign(VAlign_Center)
			[
				SAssignNew(Switcher, SWidgetSwitcher)
				+ SWidgetSwitcher::Slot()
				[
					SNew(SVerticalBox)
					+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center).Padding(FMargin(0.0f, 0.0f, 0.0f, 70.0f))
					[
						SNew(STextBlock)
						.Text(FText::FromString(TEXT("Dawn Beyond Death")))
						.Font(FCoreStyle::GetDefaultFontStyle("Bold", 42))
						.ColorAndOpacity(FLinearColor(0.96f, 0.92f, 0.82f))
					]
					+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center)
					[
						Buttons
					]
				]
				+ SWidgetSwitcher::Slot()
				[
					SNew(SDBDSettingsWidget)
					.OnBack(FDBDSettingsBack::CreateLambda([this]() { ShowSettings(false); }))
				]
			]
		];
	}

	virtual bool SupportsKeyboardFocus() const override { return true; }

	virtual FReply OnKeyDown(const FGeometry& MyGeometry, const FKeyEvent& InKeyEvent) override
	{
		if (Switcher.IsValid() && Switcher->GetActiveWidgetIndex() == 1 &&
		    (InKeyEvent.GetKey() == EKeys::Escape || InKeyEvent.GetKey() == EKeys::Gamepad_FaceButton_Right))
		{
			ShowSettings(false);
			return FReply::Handled();
		}
		return SCompoundWidget::OnKeyDown(MyGeometry, InKeyEvent);
	}

	void ShowSettings(bool bShow)
	{
		if (Switcher.IsValid())
		{
			Switcher->SetActiveWidgetIndex(bShow ? 1 : 0);
		}
	}

private:
	TSharedRef<SWidget> MakeMenuButton(const TCHAR* Label, FOnClicked OnClicked)
	{
		return SNew(SButton)
			.ButtonStyle(FCoreStyle::Get(), "NoBorder")
			.OnClicked(FOnClicked::CreateLambda([OnClicked]() { DBDAudio::PlayUi(TEXT("Ui_Click")); return OnClicked.Execute(); }))
			.ContentPadding(FMargin(10.0f, 4.0f))
			[
				SNew(STextBlock)
				.Text(FText::FromString(Label))
				.Font(FCoreStyle::GetDefaultFontStyle("Regular", 24))
				.ColorAndOpacity(FLinearColor(0.88f, 0.85f, 0.78f))
				.ShadowOffset(FVector2D(1.0f, 1.0f))
				.ShadowColorAndOpacity(FLinearColor(0.0f, 0.0f, 0.0f, 0.85f))
			];
	}

	FReply HandleNewGameClicked() { OnNewGame.ExecuteIfBound(); return FReply::Handled(); }
	FReply HandleContinueClicked() { OnContinue.ExecuteIfBound(); return FReply::Handled(); }
	FReply HandleQuitClicked() { OnQuit.ExecuteIfBound(); return FReply::Handled(); }

	FDBDMainMenuAction OnNewGame;
	FDBDMainMenuAction OnContinue;
	FDBDMainMenuAction OnQuit;
	TSharedPtr<SWidgetSwitcher> Switcher;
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
		InputMode.SetWidgetToFocus(MenuWidget);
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
	UGameplayStatics::OpenLevel(this, FName(TEXT("/Game/Maps/Regions/Lvl_AshenRise")));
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
