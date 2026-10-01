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
};
