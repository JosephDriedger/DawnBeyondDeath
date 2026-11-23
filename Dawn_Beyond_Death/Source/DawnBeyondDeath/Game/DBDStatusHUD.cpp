#include "Game/DBDStatusHUD.h"

#include "Abilities/BeamAbility.h"
#include "Abilities/LightStepAbility.h"
#include "Abilities/PulseAbility.h"
#include "Abilities/SanctumAbility.h"
#include "Characters/AurenCharacter.h"
#include "Characters/SorenCharacter.h"
#include "Components/DawnLightComponent.h"
#include "Components/DeathSystemComponent.h"
#include "Components/GraceComponent.h"
#include "Components/RepentanceComponent.h"
#include "EngineUtils.h"
#include "Engine/World.h"
#include "Game/DBDControls.h"
#include "Game/DBDGameInstance.h"
#include "Game/DBDUIStyle.h"
#include "GameFramework/PlayerController.h"
#include "HAL/IConsoleManager.h"
#include "Brushes/SlateRoundedBoxBrush.h"
#include "Rendering/DrawElements.h"
#include "Styling/CoreStyle.h"
#include "Widgets/SLeafWidget.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/SOverlay.h"
#include "Widgets/Text/STextBlock.h"

static TAutoConsoleVariable<int32> CVarDBDShowHUD(
	TEXT("dbd.ShowHUD"), 1, TEXT("1 shows Auren's Light, abilities and stats on screen (and Soren's health in the fight); 0 hides them."), ECVF_Default);

namespace
{
	constexpr float StatusBarWidth = 280.0f;
	constexpr float StatusSlotSize = 52.0f;
	constexpr float StatusBossWidth = 520.0f;
	/** "Journey saved": how long it takes to appear, stays, and goes. */
	constexpr float SavedFadeIn = 0.25f;
	constexpr float SavedHold = 1.6f;
	constexpr float SavedFadeOut = 0.7f;
	/** Where the Beam locks and where he can no longer run: the notches on the Light bar (AurenCharacter / BeamAbility). */
	constexpr float StatusBeamLock = 0.25f;
	constexpr float StatusSprintLine = 0.60f;

	const FLinearColor StatusTrack(0.03f, 0.03f, 0.04f, 0.78f);
	const FLinearColor StatusEmber(1.0f, 0.42f, 0.22f);
	const FLinearColor StatusViolet(0.62f, 0.45f, 0.95f);

	TSharedRef<SWidget> StatusLabel(const TCHAR* Text, const FLinearColor& Colour = DBDUI::InkDim, int32 Size = 10)
	{
		return SNew(STextBlock).Text(FText::FromString(Text)).Font(DBDUI::Font("Bold", Size, 260)).ColorAndOpacity(Colour)
			.ShadowOffset(FVector2D(1.0f, 1.0f)).ShadowColorAndOpacity(FLinearColor(0.0f, 0.0f, 0.0f, 0.8f));
	}
}

EDBDAbility SDBDStatusWidget::AbilityAt(int32 Index)
{
	switch (Index)
	{
	case 0: return EDBDAbility::Pulse;
	case 1: return EDBDAbility::Beam;
	case 2: return EDBDAbility::LightStep;
	default: return EDBDAbility::Sanctum;
	}
}

float SDBDStatusWidget::SavedAlpha() const
{
	if (SavedElapsed < 0.0f) return 0.0f;
	if (SavedElapsed < SavedFadeIn) return SavedElapsed / SavedFadeIn;
	if (SavedElapsed < SavedFadeIn + SavedHold) return 1.0f;
	return FMath::Clamp(1.0f - (SavedElapsed - SavedFadeIn - SavedHold) / SavedFadeOut, 0.0f, 1.0f);
}

bool SDBDStatusWidget::IsOn() const
{
	return CVarDBDShowHUD.GetValueOnGameThread() != 0 && bHaveAuren;
}

FLinearColor SDBDStatusWidget::LightColour() const
{
	// gold; toward ember below a quarter, throbbing when it is nearly out
	const float Low = 1.0f - FMath::Clamp(DisplayedLight / StatusBeamLock, 0.0f, 1.0f);
	FLinearColor C = FMath::Lerp(DBDUI::Gold, StatusEmber, Low);
	C = FMath::Lerp(C, FLinearColor::White, 0.35f * Low * Pulse);
	return C;
}

TSharedRef<SWidget> SDBDStatusWidget::MakeBar(float Width, float Height, TFunction<float()> Fill, TFunction<FLinearColor()> Colour)
{
	return SNew(SBox).WidthOverride(Width).HeightOverride(Height)
	[
		SNew(SOverlay)
		+ SOverlay::Slot()
		[
			SNew(SBorder).BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush")).BorderBackgroundColor(StatusTrack)
		]
		+ SOverlay::Slot().HAlign(HAlign_Left)
		[
			SNew(SBox).WidthOverride_Lambda([Width, Fill]() { return Width * FMath::Clamp(Fill(), 0.0f, 1.0f); })
			[
				SNew(SBorder).BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush")).BorderBackgroundColor_Lambda([Colour]() { return FSlateColor(Colour()); })
			]
		]
	];
}

namespace
{
	/** A small mouse with one button lit: what the ability slots show for a mouse button instead of the letters LMB / RMB. */
	class SDBDMouseIcon : public SLeafWidget
	{
	public:
		enum EButton : int32 { Left = 0, Right = 1, Middle = 2 };

		SLATE_BEGIN_ARGS(SDBDMouseIcon) : _Button(Left) {}
			SLATE_ARGUMENT(int32, Button)
			/** The outline and the lines between the buttons. */
			SLATE_ATTRIBUTE(FLinearColor, Colour)
			/** The button that is meant. */
			SLATE_ATTRIBUTE(FLinearColor, LitColour)
		SLATE_END_ARGS()

		void Construct(const FArguments& InArgs)
		{
			Button = InArgs._Button;
			Colour = InArgs._Colour;
			LitColour = InArgs._LitColour;
		}

		virtual FVector2D ComputeDesiredSize(float) const override { return FVector2D(Width, Height); }

		virtual int32 OnPaint(const FPaintArgs&, const FGeometry& Geometry, const FSlateRect&, FSlateWindowElementList& Out, int32 Layer, const FWidgetStyle&, bool) const override
		{
			const FLinearColor C = Colour.Get(FLinearColor::White);
			const FLinearColor Lit = LitColour.Get(C);
			const FSlateBrush* Flat = FCoreStyle::Get().GetBrush("WhiteBrush");
			auto Rect = [&](const FSlateBrush* Brush, const FVector2D& Pos, const FVector2D& Size, const FLinearColor& Tint)
			{
				FSlateDrawElement::MakeBox(Out, Layer, Geometry.ToPaintGeometry(Size, FSlateLayoutTransform(Pos)), Brush, ESlateDrawEffect::None, Tint);
			};

			// the body, then the line between the two buttons and the one under them
			Rect(&BodyBrush, FVector2D::ZeroVector, FVector2D(Width, Height), FLinearColor(C.R, C.G, C.B, C.A * 0.55f));
			const FLinearColor Seam(0.0f, 0.0f, 0.0f, 0.75f);
			Rect(Flat, FVector2D(Width * 0.5f - 0.5f, 1.0f), FVector2D(1.0f, ButtonHeight + 1.0f), Seam);
			Rect(Flat, FVector2D(1.0f, 1.0f + ButtonHeight), FVector2D(Width - 2.0f, 1.0f), Seam);

			// the button that is meant, lit
			FVector2D Pos(1.5f, 1.5f), Size(Width * 0.5f - 2.0f, ButtonHeight - 0.5f);
			if (Button == Right) Pos.X = Width * 0.5f + 0.5f;
			if (Button == Middle) { Pos = FVector2D(Width * 0.5f - 1.0f, 3.0f); Size = FVector2D(2.0f, 5.0f); }
			Rect(Flat, Pos, Size, Lit);
			return Layer + 1;
		}

	private:
		static constexpr float Width = 16.0f;
		static constexpr float Height = 24.0f;
		static constexpr float ButtonHeight = 10.0f;

		int32 Button = Left;
		TAttribute<FLinearColor> Colour;
		TAttribute<FLinearColor> LitColour;
		/** An outline only; the colour comes from the tint it is drawn with. */
		FSlateRoundedBoxBrush BodyBrush = FSlateRoundedBoxBrush(FLinearColor(0.0f, 0.0f, 0.0f, 0.0f), 6.0f, FLinearColor::White, 1.5f);
	};
}

TSharedRef<SWidget> SDBDStatusWidget::MakeAbilitySlot(int32 Index)
{
	const EDBDAbility Ability = AbilityAt(Index);
	const FString KeyText = DBDControls::KeysFor(DBDControls::ActionFor(Ability), false).ToString();
	const FText Keys = FText::FromString(KeyText);

	// A mouse button is drawn as a small mouse with that button lit (the letters LMB / RMB read as noise at this size).
	int32 MouseButton = -1;
	if (KeyText.Equals(TEXT("Left Mouse"), ESearchCase::IgnoreCase)) MouseButton = SDBDMouseIcon::Left;
	else if (KeyText.Equals(TEXT("Right Mouse"), ESearchCase::IgnoreCase)) MouseButton = SDBDMouseIcon::Right;
	else if (KeyText.Equals(TEXT("Middle Mouse"), ESearchCase::IgnoreCase)) MouseButton = SDBDMouseIcon::Middle;
	const TSharedRef<SWidget> KeyLabel = MouseButton >= 0
		? StaticCastSharedRef<SWidget>(SNew(SDBDMouseIcon).Button(MouseButton).Colour_Lambda([this, Index]() { return (bHeld[Index] ? DBDUI::InkDim : DBDUI::InkFaint); })
			.LitColour_Lambda([this, Index]() { return (bHeld[Index] ? DBDUI::Gold : DBDUI::InkFaint); }))
		: StaticCastSharedRef<SWidget>(SNew(STextBlock).Text(Keys).Font(DBDUI::Font("Regular", 10, 100))
			.ColorAndOpacity_Lambda([this, Index]() { return FSlateColor(bHeld[Index] ? DBDUI::InkDim : DBDUI::InkFaint); })
			.ShadowOffset(FVector2D(1.0f, 1.0f)).ShadowColorAndOpacity(FLinearColor(0.0f, 0.0f, 0.0f, 0.8f)));

	return SNew(SBox).WidthOverride(StatusSlotSize + 14.0f).Padding(FMargin(0.0f, 0.0f, 8.0f, 0.0f))
	[
		SNew(SVerticalBox)
		+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center)
		[
			SNew(SBox).WidthOverride(StatusSlotSize).HeightOverride(StatusSlotSize)
			[
				SNew(SOverlay)
				// the frame: gold while the Beam is on, faint while he does not have it yet
				+ SOverlay::Slot()
				[
					SNew(SBorder).BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush"))
					.BorderBackgroundColor_Lambda([this, Index]()
					{
						if (!bHeld[Index]) return FSlateColor(FLinearColor(0.02f, 0.02f, 0.025f, 0.45f));
						return FSlateColor(bBeamOn && Index == 1 ? FLinearColor(0.35f, 0.27f, 0.10f, 0.9f) : StatusTrack);
					})
				]
				// the cooldown: a veil that drains away from the top
				+ SOverlay::Slot().VAlign(VAlign_Bottom)
				[
					SNew(SBox).HeightOverride_Lambda([this, Index]() { return StatusSlotSize * Cooldown[Index]; })
					[
						SNew(SBorder).BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush")).BorderBackgroundColor(FLinearColor(0.0f, 0.0f, 0.0f, 0.62f))
					]
				]
				// the first letter of its name, big
				+ SOverlay::Slot().HAlign(HAlign_Center).VAlign(VAlign_Center)
				[
					SNew(STextBlock).Text(FText::FromString(DBDAbility::DisplayName(Ability).ToString().Left(1)))
					.Font(DBDUI::Font("Light", 26, 40))
					.ColorAndOpacity_Lambda([this, Index]()
					{
						if (!bHeld[Index]) return FSlateColor(DBDUI::InkFaint);
						return FSlateColor(bBeamOn && Index == 1 ? DBDUI::Gold : (Cooldown[Index] > 0.0f ? DBDUI::InkDim : DBDUI::Ink));
					})
				]
				// the lit edge
				+ SOverlay::Slot().VAlign(VAlign_Top)
				[
					SNew(SBox).HeightOverride(2.0f)
					[
						SNew(SBorder).BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush"))
						.BorderBackgroundColor_Lambda([this, Index]() { return FSlateColor(bHeld[Index] && Cooldown[Index] <= 0.0f ? DBDUI::Gold : FLinearColor(0.0f, 0.0f, 0.0f, 0.0f)); })
					]
				]
			]
		]
		+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center).Padding(FMargin(0.0f, 3.0f, 0.0f, 0.0f))
		[
			KeyLabel
		]
	];
}

void SDBDStatusWidget::Construct(const FArguments& InArgs)
{
	ChildSlot
	[
		SNew(SOverlay)
		.Visibility_Lambda([this]() { return IsOn() ? EVisibility::HitTestInvisible : EVisibility::Collapsed; })

		// ── top left: Light, Grace, Repentance, abilities ──
		+ SOverlay::Slot().HAlign(HAlign_Left).VAlign(VAlign_Top).Padding(FMargin(34.0f, 30.0f, 0.0f, 0.0f))
		[
			SNew(SVerticalBox)
			+ SVerticalBox::Slot().AutoHeight()
			[
				SNew(SBox).WidthOverride(StatusBarWidth)
				[
					SNew(SHorizontalBox)
					+ SHorizontalBox::Slot().FillWidth(1.0f).VAlign(VAlign_Bottom)
					[
						StatusLabel(TEXT("LIGHT"), DBDUI::Ink, 11)
					]
					+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Bottom)
					[
						SNew(STextBlock).Text_Lambda([this]() { return FText::AsNumber(FMath::RoundToInt(DisplayedLight * 100.0f)); })
						.Font(DBDUI::Font("Light", 20, 40)).ColorAndOpacity_Lambda([this]() { return FSlateColor(LightColour()); })
						.ShadowOffset(FVector2D(1.0f, 1.0f)).ShadowColorAndOpacity(FLinearColor(0.0f, 0.0f, 0.0f, 0.8f))
					]
				]
			]
			+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 4.0f, 0.0f, 0.0f))
			[
				SNew(SOverlay)
				+ SOverlay::Slot()
				[
					MakeBar(StatusBarWidth, 12.0f, [this]() { return DisplayedLight; }, [this]() { return LightColour(); })
				]
				// the notches
				+ SOverlay::Slot().HAlign(HAlign_Left).Padding(FMargin(StatusBarWidth * StatusBeamLock, 0.0f, 0.0f, 0.0f))
				[
					SNew(SBox).WidthOverride(1.0f).HeightOverride(12.0f)[SNew(SBorder).BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush")).BorderBackgroundColor(FLinearColor(0.0f, 0.0f, 0.0f, 0.75f))]
				]
				+ SOverlay::Slot().HAlign(HAlign_Left).Padding(FMargin(StatusBarWidth * StatusSprintLine, 0.0f, 0.0f, 0.0f))
				[
					SNew(SBox).WidthOverride(1.0f).HeightOverride(12.0f)[SNew(SBorder).BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush")).BorderBackgroundColor(FLinearColor(0.0f, 0.0f, 0.0f, 0.75f))]
				]
			]
			+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 9.0f, 0.0f, 0.0f))
			[
				SNew(SHorizontalBox)
				+ SHorizontalBox::Slot().AutoWidth()
				[
					SNew(SVerticalBox)
					+ SVerticalBox::Slot().AutoHeight()[StatusLabel(TEXT("GRACE"), DBDUI::InkDim, 9)]
					+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 2.0f, 0.0f, 0.0f))
					[
						MakeBar(StatusBarWidth * 0.5f - 8.0f, 4.0f, [this]() { return Grace; }, []() { return FLinearColor(0.95f, 0.88f, 0.62f); })
					]
				]
				+ SHorizontalBox::Slot().AutoWidth().Padding(FMargin(16.0f, 0.0f, 0.0f, 0.0f))
				[
					SNew(SVerticalBox)
					+ SVerticalBox::Slot().AutoHeight()[StatusLabel(TEXT("REPENTANCE"), DBDUI::InkDim, 9)]
					+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 2.0f, 0.0f, 0.0f))
					[
						MakeBar(StatusBarWidth * 0.5f - 8.0f, 4.0f, [this]() { return Repentance; }, []() { return StatusViolet; })
					]
				]
			]
			+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 14.0f, 0.0f, 0.0f))
			[
				SNew(SHorizontalBox)
				+ SHorizontalBox::Slot().AutoWidth()[MakeAbilitySlot(0)]
				+ SHorizontalBox::Slot().AutoWidth()[MakeAbilitySlot(1)]
				+ SHorizontalBox::Slot().AutoWidth()[MakeAbilitySlot(2)]
				+ SHorizontalBox::Slot().AutoWidth()[MakeAbilitySlot(3)]
			]
		]

		// ── bottom left: a save was written ──
		+ SOverlay::Slot().HAlign(HAlign_Left).VAlign(VAlign_Bottom).Padding(FMargin(34.0f, 0.0f, 0.0f, 30.0f))
		[
			SNew(STextBlock).Text(NSLOCTEXT("DBDStatus", "Saved", "JOURNEY SAVED"))
			.Font(DBDUI::Font("Regular", 11, 260))
			.ColorAndOpacity_Lambda([this]() { return FSlateColor(FLinearColor(DBDUI::InkDim.R, DBDUI::InkDim.G, DBDUI::InkDim.B, SavedAlpha())); })
			.ShadowOffset(FVector2D(1.0f, 1.0f)).ShadowColorAndOpacity_Lambda([this]() { return FLinearColor(0.0f, 0.0f, 0.0f, 0.8f * SavedAlpha()); })
		]

		// ── top centre: Soren, while he fights ──
		+ SOverlay::Slot().HAlign(HAlign_Center).VAlign(VAlign_Top).Padding(FMargin(0.0f, 34.0f, 0.0f, 0.0f))
		[
			SNew(SVerticalBox)
			.Visibility_Lambda([this]() { return bSorenFight ? EVisibility::HitTestInvisible : EVisibility::Collapsed; })
			+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center)
			[
				SNew(STextBlock).Text_Lambda([this]()
				{
					static const TCHAR* Numerals[] = {TEXT("I"), TEXT("II"), TEXT("III")};
					return FText::FromString(FString::Printf(TEXT("SOREN    %s"), Numerals[FMath::Clamp(SorenPhase, 1, 3) - 1]));
				})
				.Font(DBDUI::Font("Regular", 14, 360)).ColorAndOpacity(DBDUI::Ink)
				.ShadowOffset(FVector2D(1.0f, 1.0f)).ShadowColorAndOpacity(FLinearColor(0.0f, 0.0f, 0.0f, 0.85f))
			]
			+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center).Padding(FMargin(0.0f, 6.0f, 0.0f, 0.0f))
			[
				MakeBar(StatusBossWidth, 8.0f, [this]() { return SorenHealth; }, []() { return FLinearColor(0.78f, 0.74f, 0.70f); })
			]
		]
	];
}

void SDBDStatusWidget::Tick(const FGeometry& AllottedGeometry, const double InCurrentTime, const float InDeltaTime)
{
	SCompoundWidget::Tick(AllottedGeometry, InCurrentTime, InDeltaTime);

	Time += InDeltaTime;
	if (SavedElapsed >= 0.0f)
	{
		SavedElapsed += InDeltaTime;
		if (SavedElapsed > SavedFadeIn + SavedHold + SavedFadeOut) SavedElapsed = -1.0f;
	}
	UWorld* World = DBDUI::GameWorld();
	APlayerController* PC = World && World->IsGameWorld() ? World->GetFirstPlayerController() : nullptr;
	AAurenCharacter* Auren = PC ? Cast<AAurenCharacter>(PC->GetPawn()) : nullptr;
	// (not while a scene has the controls: a memory, a cutscene, waking, dying)
	bHaveAuren = Auren != nullptr && Auren->DawnLight != nullptr && Auren->InputEnabled();
	if (!bHaveAuren)
	{
		return;
	}

	Light = Auren->DawnLight->GetLightNormalized();
	DisplayedLight = FMath::FInterpTo(DisplayedLight, Light, InDeltaTime, Light < DisplayedLight ? 5.0f : 3.0f);
	Pulse = 0.5f + 0.5f * FMath::Sin(Time * 7.0f);
	Grace = Auren->GetGraceSystem() ? Auren->GetGraceSystem()->GetGraceNormalized() : 0.0f;
	Repentance = Auren->GetRepentanceSystem() ? Auren->GetRepentanceSystem()->GetRepentanceNormalized() : 0.0f;
	Deaths = Auren->GetDeathSystem() ? Auren->GetDeathSystem()->DeathCount : 0;

	for (int32 i = 0; i < NumAbilities; ++i)
	{
		bHeld[i] = Auren->HasAbility(AbilityAt(i));
	}
	Cooldown[0] = Auren->Pulse ? Auren->Pulse->GetCooldownFraction() : 0.0f;
	Cooldown[1] = 0.0f;
	Cooldown[2] = Auren->LightStep ? Auren->LightStep->GetCooldownFraction() : 0.0f;
	Cooldown[3] = Auren->Sanctum ? Auren->Sanctum->GetCooldownFraction() : 0.0f;
	bBeamOn = Auren->Beam && Auren->Beam->bBeamActive;
	// the Beam is locked below a quarter of his Light: shown by veiling it
	if (bHeld[1] && Light < StatusBeamLock) Cooldown[1] = 1.0f;

	if (const UDBDGameInstance* GI = Cast<UDBDGameInstance>(Auren->GetGameInstance()))
	{
		// a save written since the last look: say so for a moment (not for one written before this widget existed)
		const int32 Writes = GI->GetSaveWriteCount();
		if (SeenSaveWrites >= 0 && Writes != SeenSaveWrites) SavedElapsed = 0.0f;
		SeenSaveWrites = Writes;
		Purified = GI->GetPurifiedCount();
		Destroyed = GI->GetDestroyedCount();
		Shrines = GI->GetTouchedShrineCount();
	}

	// Soren: found twice a second, not every frame
	SorenSearch -= InDeltaTime;
	if (SorenSearch <= 0.0f)
	{
		SorenSearch = 0.5f;
		Soren.Reset();
		for (TActorIterator<ASorenCharacter> It(World); It; ++It)
		{
			if (It->IsFighting()) { Soren = *It; break; }
		}
	}
	bSorenFight = Soren.IsValid() && Soren->IsFighting();
	if (bSorenFight)
	{
		SorenHealth = Soren->GetHealthNormalized();
		SorenPhase = Soren->GetPhaseNumber();
	}
}

FText SDBDStatusWidget::StatsLine() const
{
	return FText::Format(NSLOCTEXT("DBDStatus", "Stats", "Falls  {0}      Purified  {1}      Destroyed  {2}      Shrines  {3}"),
		FText::AsNumber(Deaths), FText::AsNumber(Purified), FText::AsNumber(Destroyed), FText::AsNumber(Shrines));
}
