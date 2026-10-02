#pragma once

#include "CoreMinimal.h"

/** The world traces of Soren's past (SOREN.md section 1). See ADBDKeepsake. */
UENUM()
enum class EDBDKeepsake : uint8
{
	/** The vigil-lantern: cold in Ashen Rise, lit along the Last Road. */
	Lantern,
	/** His post: a long low bench-stone, worn on one side, on the ridges where he keeps watch. */
	PostStone,
	/** Two plinths for two Angels, one fallen toward the other - the empty place beside. */
	PairedPlinths,
	/** Two sets of boot prints side by side that become one: the smaller set stops, the larger goes on. */
	Footprints,
	/** A stele with two Angels in relief, one a half-step in front of the other: "behind me". */
	WingRelief,
};
