#include "Game/DBDHUD.h"
#include "Game/DBDDialogueSubsystem.h"
#include "Game/DBDGameInstance.h"
#include "Game/DBDGameUserSettings.h"
#include "Game/DBDObjectives.h"
#include "Characters/SorenCharacter.h"
#include "World/DBDRegionActor.h"
#include "World/DBDAmbush.h"
#include "EngineUtils.h"
#include "Game/DBDControls.h"
#include "Game/DBDSettingsWidget.h"
#include "Game/DBDStatusHUD.h"
#include "Game/DBDTravel.h"
#include "Game/DBDUIStyle.h"
#include "Widgets/Layout/SWidgetSwitcher.h"
#include "Characters/AurenCharacter.h"
#include "Interfaces/Interactable.h"
#include "Engine/GameViewportClient.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Styling/CoreStyle.h"
#include "Widgets/SCompoundWidget.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/SOverlay.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/SCanvas.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Text/STextBlock.h"

DECLARE_DELEGATE(FDBDPauseMenuAction);

// ─────────────────────────────────────────────────────────────────────────────
// SDBDHUDWidget - pure Slate, no UMG asset. DIALOGUE.md §6: the UI stays out of the way.
// ─────────────────────────────────────────────────────────────────────────────
class SDBDHUDWidget : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SDBDHUDWidget) {}
		SLATE_EVENT(FDBDPauseMenuAction, OnResumeClicked)
		SLATE_EVENT(FDBDPauseMenuAction, OnLeaveClicked)
		SLATE_ARGUMENT(TWeakObjectPtr<UDBDGameInstance>, GameInstance)
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs)
	{
		OnResumeClicked = InArgs._OnResumeClicked;
		OnLeaveClicked = InArgs._OnLeaveClicked;

		ChildSlot
		[
			SNew(SOverlay)
			.Visibility(EVisibility::SelfHitTestInvisible)

			// Light, Grace, Repentance, abilities, and Soren's health in the fight (DBDStatusHUD).
			+ SOverlay::Slot()
			[ SAssignNew(StatusWidget, SDBDStatusWidget) ]

			// The objective, top right, and its waymarker over the world (DBDObjectives).
			+ SOverlay::Slot()
			[ SAssignNew(ObjectiveLayer, SDBDObjectiveLayer) ]

			// World-space caption (DIALOGUE.md 2.3), positioned every frame by ADBDHUD.
			+ SOverlay::Slot()
			[
				SAssignNew(CaptionCanvas, SCanvas)
				.Visibility(EVisibility::HitTestInvisible)
				+ SCanvas::Slot()
				.Position(TAttribute<FVector2D>::Create(TAttribute<FVector2D>::FGetter::CreateSP(this, &SDBDHUDWidget::GetCaptionPos)))
				.Size(FVector2D(320.0f, 60.0f))
				[
					SAssignNew(CaptionText, STextBlock)
					.Text(FText::GetEmpty())
					.Justification(ETextJustify::Center)
					.AutoWrapText(true)
					.Font(FCoreStyle::GetDefaultFontStyle("Italic", 20))
					.ColorAndOpacity(TAttribute<FSlateColor>::Create(TAttribute<FSlateColor>::FGetter::CreateSP(this, &SDBDHUDWidget::GetCaptionColor)))
					.Visibility(TAttribute<EVisibility>::Create(TAttribute<EVisibility>::FGetter::CreateSP(this, &SDBDHUDWidget::GetCaptionVisibility)))
				]
			]

			// Interact prompt + Soren subtitle band, lower-third.
			+ SOverlay::Slot()
			.HAlign(HAlign_Center)
			.VAlign(VAlign_Bottom)
			.Padding(FMargin(0.0f, 0.0f, 0.0f, 110.0f))
			[
				SNew(SVerticalBox)
				.Visibility(EVisibility::HitTestInvisible)

				+ SVerticalBox::Slot()
				.AutoHeight()
				.HAlign(HAlign_Center)
				.Padding(FMargin(0.0f, 0.0f, 0.0f, 14.0f))
				[
					SAssignNew(InteractPromptText, STextBlock)
					.Text(FText::GetEmpty())
					.Font(FCoreStyle::GetDefaultFontStyle("Bold", 20))
					.ColorAndOpacity(FLinearColor(1.0f, 0.93f, 0.78f))
					.ShadowOffset(FVector2D(1.0f, 1.0f))
					.ShadowColorAndOpacity(FLinearColor(0.0f, 0.0f, 0.0f, 0.85f))
				]

				+ SVerticalBox::Slot()
				.AutoHeight()
				.HAlign(HAlign_Center)
				[
					SAssignNew(SubtitleBorder, SBorder)
					.Visibility(EVisibility::Collapsed)
					.BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush"))
					.BorderBackgroundColor(FLinearColor(0.02f, 0.02f, 0.03f, 0.78f))
					.Padding(FMargin(30.0f, 13.0f))
					.HAlign(HAlign_Center)
					[
						SAssignNew(SubtitleText, STextBlock)
						.Text(FText::GetEmpty())
						.Justification(ETextJustify::Center)
						.Font(FCoreStyle::GetDefaultFontStyle("Regular", 24))
						.ColorAndOpacity(FLinearColor(0.96f, 0.93f, 0.85f))
					]
				]
			]

			// Death screen - a black frame and one line (DIALOGUE.md §5).
			+ SOverlay::Slot()
			[
				SAssignNew(DeathBorder, SBorder)
				.BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush"))
				.BorderBackgroundColor(TAttribute<FSlateColor>::Create(TAttribute<FSlateColor>::FGetter::CreateSP(this, &SDBDHUDWidget::GetDeathBackgroundColor)))
				.Visibility(TAttribute<EVisibility>::Create(TAttribute<EVisibility>::FGetter::CreateSP(this, &SDBDHUDWidget::GetDeathVisibility)))
				.HAlign(HAlign_Center)
				.VAlign(VAlign_Center)
				[
					SAssignNew(DeathLineText, STextBlock)
					.Text(FText::GetEmpty())
					.Justification(ETextJustify::Center)
					.WrapTextAt(700.0f)
					.Font(FCoreStyle::GetDefaultFontStyle("Regular", 28))
					.ColorAndOpacity(TAttribute<FSlateColor>::Create(TAttribute<FSlateColor>::FGetter::CreateSP(this, &SDBDHUDWidget::GetDeathTextColor)))
				]
			]

			// Arriving in a region: its numeral and name, upper third, fading in and out (PRESENTATION.md).
			+ SOverlay::Slot()
			.HAlign(HAlign_Center)
			.VAlign(VAlign_Top)
			.Padding(FMargin(0.0f, 120.0f, 0.0f, 0.0f))
			[
				SNew(SVerticalBox)
				.Visibility_Lambda([this]() { return TitleAlpha() > 0.0f ? EVisibility::HitTestInvisible : EVisibility::Collapsed; })
				+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center).Padding(FMargin(0.0f, 0.0f, 0.0f, 8.0f))
				[
					SAssignNew(TitleNumeralText, STextBlock)
					.Font(DBDUI::Font("Regular", 15, 600))
					.ColorAndOpacity_Lambda([this]() { return FSlateColor(FLinearColor(DBDUI::Gold.R, DBDUI::Gold.G, DBDUI::Gold.B, TitleAlpha())); })
				]
				+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center).Padding(FMargin(0.0f, 0.0f, 0.0f, 12.0f))
				[
					SAssignNew(TitleNameText, STextBlock)
					.Font(DBDUI::Font("Light", 44, 460))
					.ColorAndOpacity_Lambda([this]() { return FSlateColor(FLinearColor(DBDUI::Ink.R, DBDUI::Ink.G, DBDUI::Ink.B, TitleAlpha())); })
					.ShadowOffset(FVector2D(0.0f, 2.0f))
					.ShadowColorAndOpacity_Lambda([this]() { return FLinearColor(0.0f, 0.0f, 0.0f, 0.8f * TitleAlpha()); })
				]
				+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center)
				[
					SNew(SBox)
					.WidthOverride_Lambda([this]() { return FOptionalSize(60.0f + 260.0f * FMath::Min(1.0f, TitleElapsed / (TitleFadeIn + 1.0f))); })
					.HeightOverride(1.5f)
					[
						SNew(SBorder)
						.BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush"))
						.BorderBackgroundColor_Lambda([this]() { return FSlateColor(FLinearColor(DBDUI::Gold.R, DBDUI::Gold.G, DBDUI::Gold.B, 0.75f * TitleAlpha())); })
					]
				]
			]

			// A new ability - its name and controls (FINALE.md §2), upper third, fades on its own.
			+ SOverlay::Slot()
			.HAlign(HAlign_Center)
			.VAlign(VAlign_Top)
			.Padding(FMargin(0.0f, 150.0f, 0.0f, 0.0f))
			[
				SNew(SVerticalBox)
				.Visibility_Lambda([this]() { return AbilityAlpha() > 0.0f ? EVisibility::HitTestInvisible : EVisibility::Collapsed; })
				+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center).Padding(FMargin(0.0f, 0.0f, 0.0f, 6.0f))
				[
					SAssignNew(AbilityNameText, STextBlock)
					.Font(DBDUI::Font("Light", 32, 360))
					.ColorAndOpacity_Lambda([this]() { return FSlateColor(FLinearColor(1.0f, 0.93f, 0.74f, AbilityAlpha())); })
					.ShadowOffset(FVector2D(1.0f, 1.0f))
					.ShadowColorAndOpacity_Lambda([this]() { return FLinearColor(0.0f, 0.0f, 0.0f, 0.85f * AbilityAlpha()); })
				]
				+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center)
				[
					SAssignNew(AbilityHintText, STextBlock)
					.Font(DBDUI::Font("Regular", 17, 120))
					.Justification(ETextJustify::Center)
					.ColorAndOpacity_Lambda([this]() { return FSlateColor(FLinearColor(0.85f, 0.82f, 0.76f, AbilityAlpha())); })
					.ShadowOffset(FVector2D(1.0f, 1.0f))
					.ShadowColorAndOpacity_Lambda([this]() { return FLinearColor(0.0f, 0.0f, 0.0f, 0.85f * AbilityAlpha()); })
				]
			]

			// The end card, over whatever the ending faded to (FINALE.md §6).
			+ SOverlay::Slot()
			[
				SNew(SBorder)
				.Visibility_Lambda([this]() { return EndCardElapsed >= 0.0f ? EVisibility::HitTestInvisible : EVisibility::Collapsed; })
				.BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush"))
				.BorderBackgroundColor_Lambda([this]()
				{
					const FLinearColor Bg = bEndCardLight ? FLinearColor(0.97f, 0.95f, 0.9f) : FLinearColor::Black;
					return FSlateColor(FLinearColor(Bg.R, Bg.G, Bg.B, EndCardAlpha(0.0f, 1.5f)));
				})
				.HAlign(HAlign_Center)
				.VAlign(VAlign_Center)
				[
					SNew(SVerticalBox)
					+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center).Padding(FMargin(0.0f, 0.0f, 0.0f, 22.0f))
					[
						SAssignNew(EndTitleText, STextBlock)
						.Font(FCoreStyle::GetDefaultFontStyle("Regular", 46))
						.ColorAndOpacity_Lambda([this]() { return FSlateColor(EndCardInk(EndCardAlpha(1.5f, 2.5f))); })
					]
					+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center)
					[
						SAssignNew(EndLineText, STextBlock)
						.Font(FCoreStyle::GetDefaultFontStyle("Italic", 20))
						.ColorAndOpacity_Lambda([this]() { return FSlateColor(EndCardInk(0.8f * EndCardAlpha(3.5f, 2.0f))); })
					]
				]
			]

			// Pause (DIALOGUE.md §6 - a few words, nothing more), over the dimmed game; Controls and Settings open in place.
			+ SOverlay::Slot()
			[
				SAssignNew(PauseLayer, SOverlay)
				.Visibility(EVisibility::Collapsed)
				+ SOverlay::Slot()
				[
					SNew(SBorder).BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush")).BorderBackgroundColor(FLinearColor(0.0f, 0.0f, 0.004f, 0.55f))
				]
				+ SOverlay::Slot().HAlign(HAlign_Center).VAlign(VAlign_Center)
				[
					SAssignNew(PauseRoot, SWidgetSwitcher)
					+ SWidgetSwitcher::Slot()
					[
						DBDUI::Panel(
							SAssignNew(PauseBox, SVerticalBox)
							+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 0.0f, 0.0f, 10.0f))[DBDUI::Heading(FText::FromString(TEXT("Rest")))]
							+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 0.0f, 0.0f, 12.0f))[DBDUI::Rule(200.0f)]
							+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center).Padding(FMargin(0.0f, 0.0f, 0.0f, 22.0f))
							[
								SNew(STextBlock).Text_Lambda([this]() { return StatusWidget.IsValid() ? StatusWidget->StatsLine() : FText::GetEmpty(); })
								.Font(DBDUI::Font("Regular", 12, 80)).ColorAndOpacity(DBDUI::InkDim)
							]
							+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 0.0f, 0.0f, 10.0f))
							[
								SAssignNew(ResumeEntry, SDBDMenuButton).Label(FText::FromString(TEXT("Resume")))
								.OnClicked(FDBDMenuClicked::CreateLambda([this]() { OnResumeClicked.ExecuteIfBound(); }))
							]
							+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 0.0f, 0.0f, 10.0f))
							[
								SNew(SDBDMenuButton).Label(FText::FromString(TEXT("Controls")))
								.OnClicked(FDBDMenuClicked::CreateLambda([this]() { PauseRoot->SetActiveWidgetIndex(2); }))
							]
							+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 0.0f, 0.0f, 10.0f))
							[
								SNew(SDBDMenuButton).Label(FText::FromString(TEXT("Settings")))
								.OnClicked(FDBDMenuClicked::CreateLambda([this]() { PauseRoot->SetActiveWidgetIndex(1); }))
							]
							+ SVerticalBox::Slot().AutoHeight()
							[
								SNew(SDBDMenuButton).Label(FText::FromString(TEXT("Leave"))).bDim(true)
								.OnClicked(FDBDMenuClicked::CreateLambda([this]() { OnLeaveClicked.ExecuteIfBound(); }))
							])
					]
					+ SWidgetSwitcher::Slot()
					[
						SNew(SDBDSettingsWidget)
						.OnBack(FDBDSettingsBack::CreateLambda([this]() { PauseRoot->SetActiveWidgetIndex(0); }))
					]
					+ SWidgetSwitcher::Slot()
					[
						SNew(SDBDControlsWidget).bInGame(true).GameInstance(InArgs._GameInstance)
						.OnBack(FDBDControlsBack::CreateLambda([this]() { PauseRoot->SetActiveWidgetIndex(0); }))
					]
				]
			]
		];
	}

	virtual void Tick(const FGeometry& AllottedGeometry, const double InCurrentTime, const float InDeltaTime) override
	{
		SCompoundWidget::Tick(AllottedGeometry, InCurrentTime, InDeltaTime);

		if (bDeathActive)
		{
			DeathElapsed += InDeltaTime;
			if (DeathElapsed >= DeathFadeIn + DeathHold + DeathFadeOut)
			{
				bDeathActive = false;
			}
		}

		if (EndCardElapsed >= 0.0f)
		{
			EndCardElapsed += InDeltaTime;
		}

		if (TitleElapsed >= 0.0f)
		{
			TitleElapsed += InDeltaTime;
			if (TitleElapsed >= TitleFadeIn + TitleHold + TitleFadeOut) TitleElapsed = -1.0f;
		}

		if (AbilityElapsed >= 0.0f)
		{
			AbilityElapsed += InDeltaTime;
			if (AbilityElapsed >= AbilityFadeIn + AbilityHold + AbilityFadeOut)
			{
				AbilityElapsed = -1.0f;
			}
		}
	}

	void ShowAbilityNotice(const FText& Name, const FText& Hint)
	{
		AbilityNameText->SetText(Name.ToUpper());
		AbilityHintText->SetText(Hint);
		AbilityElapsed = 0.0f;
	}

	void ShowEndCard(const FText& Title, const FText& Line, bool bLight)
	{
		EndTitleText->SetText(Title);
		EndLineText->SetText(Line);
		bEndCardLight = bLight;
		EndCardElapsed = 0.0f;
	}

	void SetSubtitle(const FText& Text)
	{
		SubtitleText->SetText(Text);
		// The band's background would otherwise sit on screen as an empty box between lines.
		SubtitleBorder->SetVisibility(Text.IsEmpty() ? EVisibility::Collapsed : EVisibility::HitTestInvisible);
	}
	void SetInteractPrompt(const FText& Text) { InteractPromptText->SetText(Text); }
	void SetCaptionText(const FText& Text) { CaptionText->SetText(Text); }
	void SetCaptionScreenPos(const FVector2D& Pos) { CaptionScreenPos = Pos; }

	void ShowDeathScreen(const FText& Line, bool bFullBeat)
	{
		DeathLineText->SetText(Line);
		bDeathFullBeat = bFullBeat;
		bDeathActive = true;
		DeathElapsed = 0.0f;
	}

	void SetPauseVisible(bool bVisible)
	{
		// Visible (not HitTestInvisible) so the menu buttons can receive clicks.
		PauseLayer->SetVisibility(bVisible ? EVisibility::Visible : EVisibility::Collapsed);
		PauseRoot->SetActiveWidgetIndex(0);
		bPauseOpen = bVisible;
	}

	void ShowPauseSettings() { PauseRoot->SetActiveWidgetIndex(1); }

	virtual bool SupportsKeyboardFocus() const override { return true; }

	// While paused, input is UI-only, so Escape never reaches Auren's Enhanced Input binding.
	// Escape backs out of Settings first, then resumes.
	virtual FReply OnKeyDown(const FGeometry& MyGeometry, const FKeyEvent& InKeyEvent) override
	{
		if (bPauseOpen && (InKeyEvent.GetKey() == EKeys::Escape || InKeyEvent.GetKey() == EKeys::Gamepad_Special_Right))
		{
			if (PauseRoot->GetActiveWidgetIndex() != 0)
			{
				PauseRoot->SetActiveWidgetIndex(0);
			}
			else
			{
				OnResumeClicked.ExecuteIfBound();
			}
			return FReply::Handled();
		}
		return SCompoundWidget::OnKeyDown(MyGeometry, InKeyEvent);
	}

private:
	/** 0 -> 1 between Start and Start+Fade seconds into the end card. */
	float EndCardAlpha(float Start, float Fade) const
	{
		if (EndCardElapsed < 0.0f) return 0.0f;
		return FMath::Clamp((EndCardElapsed - Start) / Fade, 0.0f, 1.0f);
	}

	FLinearColor EndCardInk(float Alpha) const
	{
		const FLinearColor Ink = bEndCardLight ? FLinearColor(0.22f, 0.18f, 0.13f) : FLinearColor(0.96f, 0.92f, 0.84f);
		return FLinearColor(Ink.R, Ink.G, Ink.B, Alpha);
	}

public:
	void ShowRegionTitle(const FText& Numeral, const FText& Name)
	{
		TitleNumeralText->SetText(Numeral);
		TitleNameText->SetText(Name.ToUpper());
		TitleElapsed = 0.0f;
	}

private:
	float TitleAlpha() const
	{
		if (TitleElapsed < 0.0f) return 0.0f;
		if (TitleElapsed < TitleFadeIn) return TitleElapsed / TitleFadeIn;
		if (TitleElapsed < TitleFadeIn + TitleHold) return 1.0f;
		return FMath::Clamp(1.0f - (TitleElapsed - TitleFadeIn - TitleHold) / TitleFadeOut, 0.0f, 1.0f);
	}

	float AbilityAlpha() const
	{
		if (AbilityElapsed < 0.0f) return 0.0f;
		if (AbilityElapsed < AbilityFadeIn) return AbilityElapsed / AbilityFadeIn;
		if (AbilityElapsed < AbilityFadeIn + AbilityHold) return 1.0f;
		return FMath::Clamp(1.0f - (AbilityElapsed - AbilityFadeIn - AbilityHold) / AbilityFadeOut, 0.0f, 1.0f);
	}

	float DeathAlpha() const
	{
		if (!bDeathActive) return 0.0f;
		if (DeathElapsed < DeathFadeIn) return DeathElapsed / DeathFadeIn;
		if (DeathElapsed < DeathFadeIn + DeathHold) return 1.0f;
		const float T = DeathElapsed - DeathFadeIn - DeathHold;
		return FMath::Clamp(1.0f - T / DeathFadeOut, 0.0f, 1.0f);
	}

	FSlateColor GetDeathBackgroundColor() const
	{
		const float A = bDeathFullBeat ? DeathAlpha() * 0.92f : 0.0f;
		return FSlateColor(FLinearColor(0.0f, 0.0f, 0.0f, A));
	}

	FSlateColor GetDeathTextColor() const
	{
		return FSlateColor(FLinearColor(0.95f, 0.9f, 0.82f, DeathAlpha()));
	}

	EVisibility GetDeathVisibility() const
	{
		return bDeathActive ? EVisibility::HitTestInvisible : EVisibility::Collapsed;
	}

	FVector2D GetCaptionPos() const { return CaptionScreenPos - FVector2D(160.0f, 30.0f); }

	FSlateColor GetCaptionColor() const
	{
		return FSlateColor(FLinearColor(1.0f, 0.96f, 0.88f, CaptionAlpha));
	}

	EVisibility GetCaptionVisibility() const
	{
		return CaptionAlpha > 0.0f ? EVisibility::HitTestInvisible : EVisibility::Collapsed;
	}

public:
	/** ADBDHUD drives these from the dialogue subsystem's timers so the fade matches the hold duration. */
	float CaptionAlpha = 0.0f;

private:
	TSharedPtr<STextBlock> SubtitleText;
	TSharedPtr<SBorder> SubtitleBorder;
	TSharedPtr<STextBlock> InteractPromptText;
	TSharedPtr<SCanvas> CaptionCanvas;
	TSharedPtr<STextBlock> CaptionText;
	TSharedPtr<SBorder> DeathBorder;
	TSharedPtr<SDBDStatusWidget> StatusWidget;

public:
	TSharedPtr<SDBDObjectiveLayer> ObjectiveLayer;

private:
	TSharedPtr<STextBlock> DeathLineText;
	TSharedPtr<SVerticalBox> PauseBox;
	TSharedPtr<SWidgetSwitcher> PauseRoot;
	TSharedPtr<SOverlay> PauseLayer;
	TSharedPtr<SDBDMenuButton> ResumeEntry;

public:
	/** Where keyboard and gamepad navigation starts when the pause menu opens. */
	TSharedPtr<SWidget> GetPauseFocus() const { return ResumeEntry.IsValid() ? StaticCastSharedPtr<SWidget>(ResumeEntry->GetButton()) : nullptr; }

private:

	FDBDPauseMenuAction OnResumeClicked;
	FDBDPauseMenuAction OnLeaveClicked;
	bool bPauseOpen = false;

	FVector2D CaptionScreenPos = FVector2D::ZeroVector;

	TSharedPtr<STextBlock> EndTitleText;
	TSharedPtr<STextBlock> EndLineText;
	float EndCardElapsed = -1.0f;
	bool bEndCardLight = false;

	TSharedPtr<STextBlock> AbilityNameText;
	TSharedPtr<STextBlock> AbilityHintText;
	TSharedPtr<STextBlock> TitleNumeralText;
	TSharedPtr<STextBlock> TitleNameText;
	float TitleElapsed = -1.0f;
	static constexpr float TitleFadeIn = 1.6f;
	static constexpr float TitleHold = 3.5f;
	static constexpr float TitleFadeOut = 2.2f;

	float AbilityElapsed = -1.0f;
	static constexpr float AbilityFadeIn = 0.6f;
	static constexpr float AbilityHold = 5.5f;      // the name, the keys and a line of what it does
	static constexpr float AbilityFadeOut = 1.2f;

	bool bDeathActive = false;
	bool bDeathFullBeat = true;
	float DeathElapsed = 0.0f;
	static constexpr float DeathFadeIn = 0.4f;
	static constexpr float DeathHold = 2.6f;
	static constexpr float DeathFadeOut = 0.8f;
};

// ─────────────────────────────────────────────────────────────────────────────
// ADBDHUD
// ─────────────────────────────────────────────────────────────────────────────
ADBDHUD::ADBDHUD()
{
	PrimaryActorTick.bCanEverTick = true;
}

void ADBDHUD::BeginPlay()
{
	Super::BeginPlay();

	// This HUD exists only in play, so play gets the keys and the mouse. The main menu leaves the viewport in UI-only
	// input with a cursor (so its buttons get the keyboard), and that survives the level change: without this, after
	// New Game or Continue every key went to a menu that no longer existed.
	if (APlayerController* PC = GetOwningPlayerController())
	{
		PC->SetInputMode(FInputModeGameOnly());
		PC->SetShowMouseCursor(false);
		PC->FlushPressedKeys();
	}

	HUDWidget = SNew(SDBDHUDWidget)
		.GameInstance(Cast<UDBDGameInstance>(GetGameInstance()))
		.OnResumeClicked(FDBDPauseMenuAction::CreateUObject(this, &ADBDHUD::TogglePause))
		.OnLeaveClicked(FDBDPauseMenuAction::CreateUObject(this, &ADBDHUD::HandleLeaveToMainMenu));
	if (GetWorld() && GetWorld()->GetGameViewport())
	{
		GetWorld()->GetGameViewport()->AddViewportWidgetContent(HUDWidget.ToSharedRef(), 100);
	}

	if (UWorld* World = GetWorld())
	{
		if (UGameInstance* GI = World->GetGameInstance())
		{
			if (UDBDDialogueSubsystem* Dialogue = GI->GetSubsystem<UDBDDialogueSubsystem>())
			{
				Dialogue->OnSubtitleChanged.AddUObject(this, &ADBDHUD::HandleSubtitleChanged);
				Dialogue->OnCaptionChanged.AddUObject(this, &ADBDHUD::HandleCaptionChanged);
				Dialogue->OnDeathLine.AddUObject(this, &ADBDHUD::HandleDeathLine);
			}
			if (UDBDGameInstance* DBDGI = Cast<UDBDGameInstance>(GI))
			{
				DBDGI->OnAbilityUnlocked.AddUObject(this, &ADBDHUD::HandleAbilityUnlocked);
			}
		}
	}
}

void ADBDHUD::ShowRegionTitle(const FText& Numeral, const FText& Name)
{
	if (HUDWidget.IsValid())
	{
		HUDWidget->ShowRegionTitle(Numeral, Name);
	}
}

void ADBDHUD::ShowHint(const FText& Title, const FText& Hint)
{
	if (HUDWidget.IsValid())
	{
		HUDWidget->ShowAbilityNotice(Title, Hint);
	}
}

void ADBDHUD::HandleAbilityUnlocked(EDBDAbility Ability)
{
	if (HUDWidget.IsValid())
	{
		const FName Action = DBDControls::ActionFor(Ability);
		const FText Keys = FText::Format(NSLOCTEXT("DBDHUD", "AbilityKeys", "{0}   /   {1}"), DBDControls::KeysFor(Action, false), DBDControls::KeysFor(Action, true));
		// ...and what it does: the Beam's line is the only place in play that says it can free a Corrupt, and that choice
		// decides the ending (STORYPATH.md 1.4)
		const FText What = DBDControls::WhatFor(Ability);
		HUDWidget->ShowAbilityNotice(DBDAbility::DisplayName(Ability),
		                             What.IsEmpty() ? Keys : FText::Format(NSLOCTEXT("DBDHUD", "AbilityKeysWhat", "{0}\n{1}"), Keys, What));
	}
}

void ADBDHUD::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (UWorld* World = GetWorld())
	{
		if (UGameInstance* GI = World->GetGameInstance())
		{
			if (UDBDDialogueSubsystem* Dialogue = GI->GetSubsystem<UDBDDialogueSubsystem>())
			{
				Dialogue->OnSubtitleChanged.RemoveAll(this);
				Dialogue->OnCaptionChanged.RemoveAll(this);
				Dialogue->OnDeathLine.RemoveAll(this);
			}
			if (UDBDGameInstance* DBDGI = Cast<UDBDGameInstance>(GI))
			{
				DBDGI->OnAbilityUnlocked.RemoveAll(this);
			}
		}
	}

	if (HUDWidget.IsValid() && GetWorld() && GetWorld()->GetGameViewport())
	{
		GetWorld()->GetGameViewport()->RemoveViewportWidgetContent(HUDWidget.ToSharedRef());
	}
	HUDWidget.Reset();

	Super::EndPlay(EndPlayReason);
}

void ADBDHUD::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	UpdateInteractPrompt();
	UpdateCaptionPosition(DeltaTime);
	UpdateObjectives(DeltaTime);
}

void ADBDHUD::UpdateObjectives(float DeltaTime)
{
	if (!HUDWidget.IsValid() || !HUDWidget->ObjectiveLayer.IsValid()) return;
	SDBDObjectiveLayer& Layer = *HUDWidget->ObjectiveLayer;

	// the region and Soren: looked for twice a second, not every frame
	ObjectiveSearch -= DeltaTime;
	if (ObjectiveSearch <= 0.0f)
	{
		ObjectiveSearch = 0.5f;
		if (!ObjectiveRegion.IsValid())
		{
			for (TActorIterator<ADBDRegionActor> It(GetWorld()); It; ++It) { ObjectiveRegion = *It; break; }
		}
		bSorenFighting = false;
		for (TActorIterator<ASorenCharacter> It(GetWorld()); It; ++It)
		{
			if (It->IsFighting()) { bSorenFighting = true; break; }
		}
	}

	const UDBDGameUserSettings* Settings = UDBDGameUserSettings::Get();
	const int32 Mode = Settings ? Settings->ObjectiveGuide : 0;
	APlayerController* PC = GetOwningPlayerController();
	AAurenCharacter* Auren = Cast<AAurenCharacter>(GetOwningPawn());
	const FDBDRegionDef* Def = ObjectiveRegion.IsValid() ? ObjectiveRegion->GetDefinition() : nullptr;

	// not while a scene has the controls (waking, a memory, a cutscene, dying), the game is paused, or Soren fights
	const bool bFree = PC && Auren && Def && Auren->InputEnabled() && PC->GetViewTarget() == Auren && !bPaused && !bSorenFighting && Mode != 2;

	// held by an ambush: what is left of the dark, and no marker (there is nowhere to go until it is driven back)
	if (const ADBDAmbush* Ambush = bFree ? ADBDAmbush::GetActive(GetWorld()) : nullptr)
	{
		const FText Detail = FText::Format(NSLOCTEXT("DBDAmbush", "Remain", "{0}   ·   {1} remain"), Ambush->GetDisplayName(), FText::AsNumber(Ambush->GetRemaining()));
		Layer.SetObjective(HashCombine(GetTypeHash(Ambush->ClearedBeat()), 0x0A3B), NSLOCTEXT("DBDAmbush", "Title", "Drive back the dark"), Detail, true);
		Layer.SetMarker(false, FVector2D::ZeroVector, true, 0.0f, 0.0f, 0.0f);
		return;
	}

	const DBDObjectives::FState State = bFree
		? DBDObjectives::Evaluate(*Def, Cast<UDBDGameInstance>(GetGameInstance()), Auren->GetActorLocation())
		: DBDObjectives::FState();

	const int32 ObjectiveKey = State.bValid ? static_cast<int32>(HashCombine(GetTypeHash(Def->Id), State.Index)) : INDEX_NONE;
	if (ObjectiveKey != LoggedObjectiveKey && bFree)
	{
		LoggedObjectiveKey = ObjectiveKey;
		UE_LOG(LogTemp, Display, TEXT("DBDObjective: %s - %s"), State.bValid ? *State.Title.ToString() : TEXT("(none)"), *State.Detail.ToString());
	}
	Layer.SetObjective(ObjectiveKey, State.Title, State.Detail, State.bValid);
	if (!State.bValid || Mode == 1)
	{
		Layer.SetMarker(false, FVector2D::ZeroVector, true, 0.0f, 0.0f, 0.0f);
		return;
	}

	int32 ViewX = 0, ViewY = 0;
	PC->GetViewportSize(ViewX, ViewY);
	if (ViewX <= 0 || ViewY <= 0) return;
	const FVector2D View(ViewX, ViewY);

	// Held inside this frame (fractions of the screen): off it, the marker waits at the edge, pointing the way.
	const FVector2D Centre = View * FVector2D(0.5f, 0.49f);
	const FVector2D Half = View * FVector2D(0.45f, 0.40f);

	FVector CamLoc;
	FRotator CamRot;
	PC->GetPlayerViewPoint(CamLoc, CamRot);
	const FVector Local = CamRot.UnrotateVector(State.Guide - CamLoc);     // x ahead, y right, z up

	FVector2D Pixel;
	FVector2D Dir;
	bool bOnScreen = false;
	if (Local.X > 1.0f && PC->ProjectWorldLocationToScreen(State.Guide, Pixel, true))
	{
		Dir = Pixel - Centre;
		bOnScreen = FMath::Abs(Dir.X) <= Half.X && FMath::Abs(Dir.Y) <= Half.Y;
	}
	else
	{
		// behind the camera: left or right by which side it lies, and low on the screen (it is on the ground behind)
		Dir = FVector2D(Local.Y, FMath::Max(-Local.Z, FMath::Abs(Local.Y) * 0.25f + 1.0f));
	}
	if (!bOnScreen)
	{
		if (Dir.IsNearlyZero()) Dir = FVector2D(0.0f, 1.0f);
		const float Scale = FMath::Min(Dir.X != 0.0f ? Half.X / FMath::Abs(Dir.X) : BIG_NUMBER, Dir.Y != 0.0f ? Half.Y / FMath::Abs(Dir.Y) : BIG_NUMBER);
		Pixel = Centre + Dir * Scale;
	}

	// it fades as Auren arrives (the place itself is the marker then)
	const float Fade = FMath::Clamp((State.Distance - 1000.0f) / 1000.0f, 0.0f, 1.0f);
	Layer.SetMarker(true, Pixel / View, bOnScreen, FMath::Atan2(Dir.Y, Dir.X), State.Distance, Fade);
}

void ADBDHUD::UpdateInteractPrompt()
{
	if (!HUDWidget.IsValid()) return;

	AAurenCharacter* Auren = Cast<AAurenCharacter>(GetOwningPawn());
	if (!Auren)
	{
		HUDWidget->SetInteractPrompt(FText::GetEmpty());
		return;
	}

	if (AActor* Target = Auren->GetInteractTarget())
	{
		HUDWidget->SetInteractPrompt(IInteractable::Execute_GetInteractPromptText(Target));
	}
	else
	{
		HUDWidget->SetInteractPrompt(FText::GetEmpty());
	}
}

void ADBDHUD::UpdateCaptionPosition(float DeltaTime)
{
	if (!HUDWidget.IsValid()) return;

	AActor* Anchor = CaptionAnchor.Get();
	if (!Anchor)
	{
		HUDWidget->CaptionAlpha = FMath::Max(0.0f, HUDWidget->CaptionAlpha - DeltaTime);
		return;
	}

	APlayerController* PC = GetOwningPlayerController();
	FVector2D ScreenPos;
	if (PC && UGameplayStatics::ProjectWorldToScreen(PC, Anchor->GetActorLocation() + FVector(0, 0, 120.0f), ScreenPos))
	{
		HUDWidget->SetCaptionScreenPos(ScreenPos);
	}
}

void ADBDHUD::HandleSubtitleChanged(const FText& Text)
{
	if (HUDWidget.IsValid())
	{
		HUDWidget->SetSubtitle(Text);
	}
}

void ADBDHUD::HandleCaptionChanged(const FText& Text, AActor* AtActor)
{
	if (!HUDWidget.IsValid()) return;

	HUDWidget->SetCaptionText(Text);
	HUDWidget->CaptionAlpha = Text.IsEmpty() ? 0.0f : 1.0f;
	CaptionAnchor = AtActor;
}

void ADBDHUD::HandleDeathLine(const FText& Line, bool bFullBeat)
{
	if (HUDWidget.IsValid())
	{
		HUDWidget->ShowDeathScreen(Line, bFullBeat);
	}
}

void ADBDHUD::TogglePause()
{
	APlayerController* PC = GetOwningPlayerController();
	if (!PC) return;

	bPaused = !bPaused;
	PC->SetPause(bPaused);
	PC->SetShowMouseCursor(bPaused);

	if (bPaused)
	{
		FInputModeUIOnly InputMode;
		if (HUDWidget.IsValid())
		{
			// the first entry, so the keyboard and a gamepad can walk the menu; Escape still reaches the widget
			const TSharedPtr<SWidget> First = HUDWidget->GetPauseFocus();
			InputMode.SetWidgetToFocus(First.IsValid() ? First : TSharedPtr<SWidget>(HUDWidget));
		}
		InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
		PC->SetInputMode(InputMode);
	}
	else
	{
		PC->SetInputMode(FInputModeGameOnly());
	}

	if (HUDWidget.IsValid())
	{
		HUDWidget->SetPauseVisible(bPaused);
	}
	UpdateObjectives(0.0f);      // (the HUD does not tick while paused: hide the objective now, under the menu)
}

void ADBDHUD::ShowEndCard(const FText& Title, const FText& Line, bool bLight)
{
	if (HUDWidget.IsValid())
	{
		HUDWidget->ShowEndCard(Title, Line, bLight);
	}
}

void ADBDHUD::OpenSettings()
{
	if (!bPaused)
	{
		TogglePause();
	}
	if (HUDWidget.IsValid())
	{
		HUDWidget->ShowPauseSettings();
	}
}

void ADBDHUD::HandleLeaveToMainMenu()
{
	// Same checkpoint behaviour as a shrine touch - the player shouldn't lose progress by leaving.
	if (UDBDGameInstance* GI = Cast<UDBDGameInstance>(GetGameInstance()))
	{
		GI->WriteSaveGame();
	}
	if (bPaused)
	{
		TogglePause();      // close the menu and unpause: the fade runs on the game clock
	}
	DBDTravel::FadeAndOpen(this, FName(TEXT("/Game/Maps/Lvl_MainMenu")));
}
