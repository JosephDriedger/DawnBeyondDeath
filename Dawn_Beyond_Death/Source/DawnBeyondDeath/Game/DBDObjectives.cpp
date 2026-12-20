#include "Game/DBDObjectives.h"

#include "Framework/Application/SlateApplication.h"
#include "Fonts/FontMeasure.h"
#include "Game/DBDGameInstance.h"
#include "Game/DBDUIStyle.h"
#include "Rendering/DrawElements.h"
#include "Styling/CoreStyle.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Text/STextBlock.h"
#include "World/DBDRegionDef.h"

// ─────────────────────────────────────────────────────────────────────────────
// Which objective, and where the marker stands
// ─────────────────────────────────────────────────────────────────────────────
namespace
{
	struct FRouteHit
	{
		/** Distance along the route from its start (cm). */
		float Arc = 0.0f;
		FVector2D Point = FVector2D::ZeroVector;
		float DistSq = TNumericLimits<float>::Max();
	};

	/** The point on the route nearest P, no further along it than MaxArc. */
	FRouteHit ProjectOntoRoute(const TArray<FVector2D>& Route, const FVector2D& P, float MaxArc)
	{
		FRouteHit Best;
		float Arc = 0.0f;
		for (int32 i = 0; i + 1 < Route.Num() && Arc <= MaxArc; ++i)
		{
			const FVector2D A = Route[i];
			const FVector2D Seg = Route[i + 1] - A;
			const float Len = Seg.Size();
			float T = Len > KINDA_SMALL_NUMBER ? FMath::Clamp(FVector2D::DotProduct(P - A, Seg) / (Len * Len), 0.0f, 1.0f) : 0.0f;
			if (Arc + T * Len > MaxArc) T = Len > KINDA_SMALL_NUMBER ? (MaxArc - Arc) / Len : 0.0f;
			const FVector2D Q = A + Seg * T;
			const float D = FVector2D::DistSquared(P, Q);
			if (D < Best.DistSq)
			{
				Best.Arc = Arc + T * Len;
				Best.Point = Q;
				Best.DistSq = D;
			}
			Arc += Len;
		}
		return Best;
	}

	FVector2D RouteAt(const TArray<FVector2D>& Route, float Arc)
	{
		for (int32 i = 0; i + 1 < Route.Num(); ++i)
		{
			const float Len = FVector2D::Distance(Route[i], Route[i + 1]);
			if (Arc <= Len) return FMath::Lerp(Route[i], Route[i + 1], Len > KINDA_SMALL_NUMBER ? Arc / Len : 0.0f);
			Arc -= Len;
		}
		return Route.Last();
	}

	/** Closer than this (cm) the marker stops following the road and stands on the objective itself. */
	constexpr float DirectRange = 3000.0f;
	/** The marker floats this high over the ground (cm): above Auren's head, under a ruin's lintel. */
	constexpr float MarkerLift = 260.0f;
}

int32 DBDObjectives::CurrentIndex(const FDBDRegionDef& Def, const UDBDGameInstance* GI)
{
	const int32 Num = Def.Objectives.Num();
	if (Num == 0) return INDEX_NONE;

	// done: its beat has fired, or a later one's has (taken out of order, it does not hold the list back)
	int32 LastDone = INDEX_NONE;
	for (int32 i = 0; i < Num; ++i)
	{
		const FName Beat = Def.Objectives[i].DoneBeat;
		if (GI && !Beat.IsNone() && GI->HasStoryBeatFired(Beat)) LastDone = i;
	}
	return LastDone + 1 < Num ? LastDone + 1 : INDEX_NONE;
}

DBDObjectives::FState DBDObjectives::Evaluate(const FDBDRegionDef& Def, const UDBDGameInstance* GI, const FVector& PlayerLoc)
{
	FState Out;
	Out.Index = CurrentIndex(Def, GI);
	if (Out.Index == INDEX_NONE) return Out;

	const FVector2D P(PlayerLoc.X, PlayerLoc.Y);

	// steps Auren has walked past along the road (FDBDObjectiveSpawn::PassBy) let go
	if (Def.Route.Num() >= 2)
	{
		const float PlayerArc = ProjectOntoRoute(Def.Route, P, TNumericLimits<float>::Max()).Arc;
		while (Out.Index != INDEX_NONE && Def.Objectives[Out.Index].PassBy > 0.0f)
		{
			const FDBDObjectiveSpawn& Step = Def.Objectives[Out.Index];
			const float TargetArc = ProjectOntoRoute(Def.Route, Step.Target, TNumericLimits<float>::Max()).Arc;
			if (PlayerArc <= TargetArc + Step.PassBy) break;
			Out.Index = Out.Index + 1 < Def.Objectives.Num() ? Out.Index + 1 : INDEX_NONE;
		}
		if (Out.Index == INDEX_NONE) return Out;
	}

	const FDBDObjectiveSpawn& Obj = Def.Objectives[Out.Index];
	Out.bValid = true;
	Out.Title = Obj.Title;
	Out.Detail = Obj.Detail;
	FVector2D Guide = Obj.Target;
	Out.Distance = FVector2D::Distance(P, Obj.Target);

	if (Def.Route.Num() >= 2 && Out.Distance > DirectRange)
	{
		// along the road: from where Auren is on it (never past the objective), LeadDistance on toward it. Off the road,
		// the lead shortens by how far off he is, so a long way off it the marker shows the way back to the road first.
		const FRouteHit AtTarget = ProjectOntoRoute(Def.Route, Obj.Target, TNumericLimits<float>::Max());
		const FRouteHit AtPlayer = ProjectOntoRoute(Def.Route, P, AtTarget.Arc);
		const float Off = FMath::Sqrt(AtPlayer.DistSq);
		const float GuideArc = FMath::Min(AtPlayer.Arc + FMath::Max(0.0f, LeadDistance - Off), AtTarget.Arc);
		Guide = GuideArc >= AtTarget.Arc - 1.0f ? Obj.Target : RouteAt(Def.Route, GuideArc);
		Out.Distance = FMath::Max(Out.Distance, Off + (AtTarget.Arc - AtPlayer.Arc) + FMath::Sqrt(AtTarget.DistSq));
	}

	Out.Guide = Def.GroundAt(Guide.X, Guide.Y, MarkerLift);
	return Out;
}

// ─────────────────────────────────────────────────────────────────────────────
// SDBDObjectiveLayer
// ─────────────────────────────────────────────────────────────────────────────
namespace
{
	constexpr float PanelFadeIn = 0.9f;
	constexpr float PanelFadeOut = 0.5f;
	/** A new objective's title is gold this long, then cools to the ink over GlowCool. */
	constexpr float GlowHold = 2.5f;
	constexpr float GlowCool = 2.0f;
	constexpr float MarkerFadeRate = 3.0f;
	/** Half the diamond's height (Slate units). */
	constexpr float DiamondR = 12.0f;
}

void SDBDObjectiveLayer::Construct(const FArguments& InArgs)
{
	SetVisibility(EVisibility::HitTestInvisible);

	ChildSlot
	.HAlign(HAlign_Right)
	.VAlign(VAlign_Top)
	.Padding(FMargin(0.0f, 20.0f, 20.0f, 0.0f))
	[
		// a faint shade behind it, so it reads over the Cathedral's white light as well as over the dark
		SNew(SBorder)
		.BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush"))
		.BorderBackgroundColor_Lambda([this]() { return FSlateColor(FLinearColor(0.0f, 0.0f, 0.01f, 0.34f * PanelAlpha)); })
		.Padding(FMargin(16.0f, 10.0f, 14.0f, 12.0f))
		.ColorAndOpacity_Lambda([this]() { return FLinearColor(1.0f, 1.0f, 1.0f, PanelAlpha); })
		.Visibility_Lambda([this]() { return PanelAlpha > 0.0f ? EVisibility::HitTestInvisible : EVisibility::Collapsed; })
		[
			SNew(SVerticalBox)
			+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Right)
			[
				SNew(STextBlock).Text(NSLOCTEXT("DBDObjective", "Label", "OBJECTIVE"))
				.Font(DBDUI::Font("Regular", 9, 300)).ColorAndOpacity(DBDUI::InkDim)
				.ShadowOffset(FVector2D(1.0f, 1.0f)).ShadowColorAndOpacity(FLinearColor(0.0f, 0.0f, 0.0f, 0.8f))
			]
			+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Right).Padding(FMargin(0.0f, 3.0f, 0.0f, 0.0f))
			[
				SAssignNew(TitleText, STextBlock)
				.Font(DBDUI::Font("Regular", 18, 40))
				.ColorAndOpacity_Lambda([this]() { return FSlateColor(TitleColor()); })
				.Justification(ETextJustify::Right)
				.ShadowOffset(FVector2D(1.0f, 1.0f)).ShadowColorAndOpacity(FLinearColor(0.0f, 0.0f, 0.0f, 0.85f))
			]
			+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Right).Padding(FMargin(0.0f, 2.0f, 0.0f, 0.0f))
			[
				SAssignNew(DetailText, STextBlock)
				.Font(FCoreStyle::GetDefaultFontStyle("Italic", 12))
				.ColorAndOpacity(DBDUI::InkDim)
				.Justification(ETextJustify::Right)
				.WrapTextAt(440.0f)
				.ShadowOffset(FVector2D(1.0f, 1.0f)).ShadowColorAndOpacity(FLinearColor(0.0f, 0.0f, 0.0f, 0.85f))
			]
		]
	];
}

FLinearColor SDBDObjectiveLayer::TitleColor() const
{
	if (NewElapsed < 0.0f) return DBDUI::Ink;
	const float T = FMath::Clamp((NewElapsed - GlowHold) / GlowCool, 0.0f, 1.0f);
	return FMath::Lerp(DBDUI::Gold, DBDUI::Ink, T);
}

void SDBDObjectiveLayer::SetObjective(int32 Key, const FText& Title, const FText& Detail, bool bShow)
{
	bPanelWanted = bShow;
	if (!bShow) return;
	if (Key == ShownKey)
	{
		// the same objective, its words changed (an ambush's count): no fade, no glow
		if (!DetailText->GetText().EqualTo(Detail)) DetailText->SetText(Detail);
		return;
	}

	// a new objective (or the first): it fades in from nothing, and glows for a moment
	ShownKey = Key;
	TitleText->SetText(Title);
	DetailText->SetText(Detail);
	PanelAlpha = 0.0f;
	NewElapsed = 0.0f;
}

void SDBDObjectiveLayer::SetMarker(bool bShow, const FVector2D& NormPos, bool bOnScreen, float ArrowAngle, float DistanceCm, float Fade)
{
	bMarkerWanted = bShow;
	if (!bShow) return;
	MarkerPos = NormPos;
	bMarkerOnScreen = bOnScreen;
	MarkerArrow = ArrowAngle;
	MarkerDistance = DistanceCm;
	MarkerFade = FMath::Clamp(Fade, 0.0f, 1.0f);
}

void SDBDObjectiveLayer::Tick(const FGeometry& AllottedGeometry, const double InCurrentTime, const float InDeltaTime)
{
	SCompoundWidget::Tick(AllottedGeometry, InCurrentTime, InDeltaTime);
	Time += InDeltaTime;

	PanelAlpha = bPanelWanted ? FMath::Min(1.0f, PanelAlpha + InDeltaTime / PanelFadeIn) : FMath::Max(0.0f, PanelAlpha - InDeltaTime / PanelFadeOut);
	if (NewElapsed >= 0.0f)
	{
		NewElapsed += InDeltaTime;
		if (NewElapsed > GlowHold + GlowCool) NewElapsed = -1.0f;
	}

	const float MarkerTarget = bMarkerWanted ? MarkerFade : 0.0f;
	MarkerAlpha = FMath::FInterpConstantTo(MarkerAlpha, MarkerTarget, InDeltaTime, MarkerFadeRate);
}

int32 SDBDObjectiveLayer::OnPaint(const FPaintArgs& Args, const FGeometry& AllottedGeometry, const FSlateRect& MyCullingRect,
	FSlateWindowElementList& OutDrawElements, int32 LayerId, const FWidgetStyle& InWidgetStyle, bool bParentEnabled) const
{
	LayerId = SCompoundWidget::OnPaint(Args, AllottedGeometry, MyCullingRect, OutDrawElements, LayerId, InWidgetStyle, bParentEnabled);
	if (MarkerAlpha <= 0.01f) return LayerId;

	const FVector2D Size = AllottedGeometry.GetLocalSize();
	const FVector2D C = MarkerPos * Size;
	// a slow breath, so it reads as a light and not a sticker
	const float A = MarkerAlpha * (0.86f + 0.14f * FMath::Sin(Time * 2.2f));
	const FLinearColor MarkGold(DBDUI::Gold.R, DBDUI::Gold.G, DBDUI::Gold.B, A);
	const FLinearColor MarkShade(0.0f, 0.0f, 0.0f, 0.75f * A);
	const FPaintGeometry Paint = AllottedGeometry.ToPaintGeometry();

	auto Diamond = [&C](float R, const FVector2D& Offset)
	{
		const FVector2D O = C + Offset;
		return TArray<FVector2D>{O + FVector2D(0, -R), O + FVector2D(R * 0.8f, 0), O + FVector2D(0, R), O + FVector2D(-R * 0.8f, 0), O + FVector2D(0, -R)};
	};
	auto Lines = [&](const TArray<FVector2D>& Points, const FLinearColor& Colour, float Thickness, int32 Layer)
	{
		FSlateDrawElement::MakeLines(OutDrawElements, Layer, Paint, Points, ESlateDrawEffect::None, Colour, true, Thickness);
	};

	// the diamond: a dark outline under a gold one, and a small solid core
	const FVector2D Drop(1.0f, 1.5f);
	Lines(Diamond(DiamondR, Drop), MarkShade, 5.0f, LayerId + 1);
	Lines(Diamond(DiamondR, FVector2D::ZeroVector), MarkGold, 2.0f, LayerId + 2);
	Lines(Diamond(3.5f, FVector2D::ZeroVector), MarkGold, 4.0f, LayerId + 2);

	// held to the edge: a chevron beyond it, pointing the way
	if (!bMarkerOnScreen)
	{
		const FVector2D Dir(FMath::Cos(MarkerArrow), FMath::Sin(MarkerArrow));
		const FVector2D Side(-Dir.Y, Dir.X);
		const FVector2D Tip = C + Dir * (DiamondR + 15.0f);
		const FVector2D Back = C + Dir * (DiamondR + 6.0f);
		const TArray<FVector2D> Chevron{Back + Side * 7.0f, Tip, Back - Side * 7.0f};
		TArray<FVector2D> ChevronShadow;
		for (const FVector2D& V : Chevron) ChevronShadow.Add(V + Drop);
		Lines(ChevronShadow, MarkShade, 5.0f, LayerId + 1);
		Lines(Chevron, MarkGold, 2.0f, LayerId + 2);
	}

	// the distance, under it (over it near the bottom of the screen)
	const float Metres = MarkerDistance / 100.0f;
	const int32 Shown = Metres < 100.0f ? FMath::RoundToInt(Metres) : FMath::RoundToInt(Metres / 10.0f) * 10;
	const FText Label = FText::Format(NSLOCTEXT("DBDObjective", "Distance", "{0} m"), FText::AsNumber(Shown));
	const FSlateFontInfo Font = DBDUI::Font("Regular", 11, 80);
	const FVector2D TextSize = FSlateApplication::Get().GetRenderer()->GetFontMeasureService()->Measure(Label, Font);
	const float Below = MarkerPos.Y > 0.85f ? -(DiamondR + 6.0f + TextSize.Y) : DiamondR + 6.0f;
	const FVector2D TextAt(C.X - TextSize.X * 0.5f, C.Y + Below);
	const FLinearColor MarkInk(DBDUI::Ink.R, DBDUI::Ink.G, DBDUI::Ink.B, A);
	FSlateDrawElement::MakeText(OutDrawElements, LayerId + 1, AllottedGeometry.ToPaintGeometry(TextSize, FSlateLayoutTransform(TextAt + Drop)),
		Label, Font, ESlateDrawEffect::None, FLinearColor(0.0f, 0.0f, 0.0f, 0.8f * A));
	FSlateDrawElement::MakeText(OutDrawElements, LayerId + 2, AllottedGeometry.ToPaintGeometry(TextSize, FSlateLayoutTransform(TextAt)),
		Label, Font, ESlateDrawEffect::None, MarkInk);

	return LayerId + 2;
}
