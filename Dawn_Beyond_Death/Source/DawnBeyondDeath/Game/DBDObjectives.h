#pragma once

#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"

class FDBDRegionDef;
class UDBDGameInstance;
class STextBlock;

/**
 * Objectives and the waymarker (FDBDRegionDef::Objectives).
 * The current objective is the first in the region's list not yet done (its DoneBeat, or a later one's, has fired). The
 * marker does not point straight at it - most of the way is a road through ruins, trees or a nave - but at a point on
 * the region's Route a little ahead of Auren, so following it walks the road; near the end it settles on the target.
 */
namespace DBDObjectives
{
	struct FState
	{
		bool bValid = false;
		/** Index into the region's Objectives. */
		int32 Index = INDEX_NONE;
		FText Title;
		FText Detail;
		/** Where the marker stands (world, cm; a little above the ground). */
		FVector Guide = FVector::ZeroVector;
		/** To the objective by the road (cm). */
		float Distance = 0.0f;
	};

	/** The index of the current objective, INDEX_NONE if the region has none. */
	DAWNBEYONDDEATH_API int32 CurrentIndex(const FDBDRegionDef& Def, const UDBDGameInstance* GI);

	/** The current objective and where its marker stands, seen from Auren at PlayerLoc. */
	DAWNBEYONDDEATH_API FState Evaluate(const FDBDRegionDef& Def, const UDBDGameInstance* GI, const FVector& PlayerLoc);

	/** How far ahead of Auren along the road the marker walks (cm). */
	constexpr float LeadDistance = 6000.0f;
}

/**
 * SDBDObjectiveLayer
 * The objective in the top-right corner (fades in, and glows gold for a moment, when it changes) and the waymarker: a
 * gold diamond over the way with the distance under it, held to the edge of the screen with a chevron when the way
 * is off-screen or behind. ADBDHUD feeds it every frame.
 */
class SDBDObjectiveLayer : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SDBDObjectiveLayer) {}
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);

	/** The panel: an objective, or none (fades away). A different objective than before fades the new one in. */
	void SetObjective(int32 Key, const FText& Title, const FText& Detail, bool bShow);

	/**
	 * The marker. NormPos is 0..1 across the viewport; bOnScreen false means NormPos is already held to the edge and
	 * ArrowAngle (radians, screen space, 0 = right, y down) says which way the way lies.
	 */
	void SetMarker(bool bShow, const FVector2D& NormPos, bool bOnScreen, float ArrowAngle, float DistanceCm, float Fade);

	virtual void Tick(const FGeometry& AllottedGeometry, const double InCurrentTime, const float InDeltaTime) override;
	virtual int32 OnPaint(const FPaintArgs& Args, const FGeometry& AllottedGeometry, const FSlateRect& MyCullingRect,
		FSlateWindowElementList& OutDrawElements, int32 LayerId, const FWidgetStyle& InWidgetStyle, bool bParentEnabled) const override;

private:
	TSharedPtr<STextBlock> TitleText;
	TSharedPtr<STextBlock> DetailText;

	int32 ShownKey = INDEX_NONE;
	bool bPanelWanted = false;
	float PanelAlpha = 0.0f;
	/** Seconds since the objective changed (the gold glow), negative when it has settled. */
	float NewElapsed = -1.0f;

	bool bMarkerWanted = false;
	float MarkerAlpha = 0.0f;
	float MarkerFade = 1.0f;
	FVector2D MarkerPos = FVector2D(0.5f, 0.5f);
	bool bMarkerOnScreen = true;
	float MarkerArrow = 0.0f;
	float MarkerDistance = 0.0f;
	float Time = 0.0f;

	FLinearColor TitleColor() const;
};
