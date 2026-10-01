#pragma once

#include "CoreMinimal.h"
#include "DBDAbilityTypes.generated.h"

/**
 * Auren's abilities, in the order the game gives them (FINALE.md §2). Each is granted at a Grace
 * moment; UDBDGameInstance keeps which ones are unlocked and saves them with the run.
 */
UENUM(BlueprintType)
enum class EDBDAbility : uint8
{
	None,
	Pulse,      // from the start
	Beam,       // Ashen Rise, the Debris Arch
	LightStep,  // Veilwood, the Fork
	Sanctum,    // Cathedral, the frozen forms waking
};

namespace DBDAbility
{
	inline FText DisplayName(EDBDAbility Ability)
	{
		switch (Ability)
		{
		case EDBDAbility::Pulse: return NSLOCTEXT("DBDAbility", "Pulse", "Pulse");
		case EDBDAbility::Beam: return NSLOCTEXT("DBDAbility", "Beam", "Beam");
		case EDBDAbility::LightStep: return NSLOCTEXT("DBDAbility", "LightStep", "Light Step");
		case EDBDAbility::Sanctum: return NSLOCTEXT("DBDAbility", "Sanctum", "Sanctum");
		default: return FText::GetEmpty();
		}
	}

	/** Keyboard / controller binding, as actually mapped in IMC_Default. */
	inline FText ControlHint(EDBDAbility Ability)
	{
		switch (Ability)
		{
		case EDBDAbility::Pulse: return NSLOCTEXT("DBDAbility", "PulseHint", "Left Mouse  /  RB");
		case EDBDAbility::Beam: return NSLOCTEXT("DBDAbility", "BeamHint", "Hold Right Mouse  /  Hold RT");
		case EDBDAbility::LightStep: return NSLOCTEXT("DBDAbility", "LightStepHint", "Q  /  B");
		case EDBDAbility::Sanctum: return NSLOCTEXT("DBDAbility", "SanctumHint", "F  /  X");
		default: return FText::GetEmpty();
		}
	}
}
