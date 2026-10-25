#pragma once

#include "CoreMinimal.h"
#include "Abilities/DBDAbilityTypes.h"
#include "Widgets/SCompoundWidget.h"

/**
 * SDBDStatusWidget
 * What Auren's state looks like on screen, in the menus' own type and colours (DBDUIStyle):
 *   top left   LIGHT - his life and his power in one bar (he has no other health), with a notch where the Beam locks (25 %)
 *              and where he can no longer run (60 %); it burns ember and pulses when it is nearly out. Under it, Grace and
 *              Repentance as slim bars, and the four abilities with their keys, cooldowns and whether they are held.
 *   top centre Soren's health and phase while he fights.
 * It polls the player's pawn every frame, so it needs no wiring beyond being on screen. `dbd.ShowHUD 0` hides it.
 */
class DAWNBEYONDDEATH_API SDBDStatusWidget : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SDBDStatusWidget) {}
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);
	virtual void Tick(const FGeometry& AllottedGeometry, const double InCurrentTime, const float InDeltaTime) override;

	/** "Deaths 2   Purified 1   Destroyed 0   Shrines 5" for the pause menu. */
	FText StatsLine() const;

private:
	static constexpr int32 NumAbilities = 4;

	// polled each frame
	bool bHaveAuren = false;
	float Light = 0.0f;
	float Grace = 0.0f;
	float Repentance = 0.0f;
	int32 Deaths = 0;
	int32 Purified = 0;
	int32 Destroyed = 0;
	int32 Shrines = 0;
	bool bHeld[NumAbilities] = {};
	float Cooldown[NumAbilities] = {};
	bool bBeamOn = false;
	float Pulse = 0.0f;        // a slow throb while Light is low, 0..1

	bool bSorenFight = false;
	float SorenHealth = 0.0f;
	int32 SorenPhase = 1;
	float SorenSearch = 0.0f;
	TWeakObjectPtr<class ASorenCharacter> Soren;

	float Time = 0.0f;
	float DisplayedLight = 0.0f;     // eases toward Light so a hit reads as a drop, not a jump

	/** "Journey saved" under the bars after a save is written: seconds since, or -1 when it is not showing. */
	int32 SeenSaveWrites = -1;
	float SavedElapsed = -1.0f;
	float SavedAlpha() const;

	static EDBDAbility AbilityAt(int32 Index);
	bool IsOn() const;
	FLinearColor LightColour() const;
	TSharedRef<SWidget> MakeBar(float Width, float Height, TFunction<float()> Fill, TFunction<FLinearColor()> Colour);
	TSharedRef<SWidget> MakeAbilitySlot(int32 Index);
};
