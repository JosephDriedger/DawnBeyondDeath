#pragma once

#include "CoreMinimal.h"

class UMaterialInstanceDynamic;
class UMaterialInterface;

/**
 * One place for the game's shared look: the asset paths that C++ loads by name, and the palette. Everything that glows
 * gold (the lantern, a memory, Soren's wounds) or violet (the dark, a Spitter's bolt) takes its colour from here, so the
 * thread stays one thread and a path is spelled once.
 */
namespace DBDAssets
{
	/** Additive unlit glow: params Color, Strength. */
	inline constexpr const TCHAR* GlowMaterialPath = TEXT("/Game/World/Materials/M_DBD_Beam.M_DBD_Beam");
	/** Additive crack-network overlay: params Color, Strength. */
	inline constexpr const TCHAR* CracksMaterialPath = TEXT("/Game/World/Materials/M_DBD_Cracks.M_DBD_Cracks");
	/** Gold restoration overlay: params Restoration, Height, MaxOpacity, Color. */
	inline constexpr const TCHAR* RestoreMaterialPath = TEXT("/Game/World/Materials/M_DBD_Restore.M_DBD_Restore");
	/** Plain stone and dark stone, for things built on the spot (cutscene altars and steps, a figure bursting into motes). */
	/** Rising smoke: translucent, vertex colour B density, G ember underglow (DBDSection::Smoke). */
	inline constexpr const TCHAR* SmokeMaterialPath = TEXT("/Game/World/Materials/M_DBD_Smoke.M_DBD_Smoke");
	inline constexpr const TCHAR* StoneMaterialPath = TEXT("/Game/World/Materials/MI_Dawn_Stone.MI_Dawn_Stone");
	inline constexpr const TCHAR* DarkStoneMaterialPath = TEXT("/Game/World/Materials/MI_Dawn_DarkStone.MI_Dawn_DarkStone");

	/** A dynamic glow (M_DBD_Beam) in Color at Strength, owned by Outer. Null if the material is missing. */
	DAWNBEYONDDEATH_API UMaterialInstanceDynamic* MakeGlow(UObject* Outer, const FLinearColor& Color, float Strength);

	/** A dynamic crack-light overlay (M_DBD_Cracks) in Color at Strength, owned by Outer. Null if the material is missing. */
	DAWNBEYONDDEATH_API UMaterialInstanceDynamic* MakeCracks(UObject* Outer, const FLinearColor& Color, float Strength);
}

/** The palette. Gold is Soren as he was and the lantern; Violet is the dark; Cold is Auren's own light. */
namespace DBDPalette
{
	inline const FLinearColor Gold(1.0f, 0.82f, 0.48f);
	inline const FLinearColor WarmLight(1.0f, 0.80f, 0.45f);
	inline const FLinearColor Violet(0.55f, 0.30f, 1.0f);
	inline const FLinearColor Cold(0.45f, 0.55f, 0.75f);
	/** Fire: the burning city, what falls out of its sky. */
	inline const FLinearColor Ember(1.0f, 0.36f, 0.08f);
}
