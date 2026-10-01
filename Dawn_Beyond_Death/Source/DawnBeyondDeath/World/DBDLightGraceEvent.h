#pragma once

#include "CoreMinimal.h"
#include "Abilities/DBDAbilityTypes.h"
#include "Actors/GraceEventActor.h"
#include "DBDLightGraceEvent.generated.h"

/**
 * ADBDLightGraceEvent
 * The simplest Grace event: restores Light to Auren when it fires, no VFX/UI of its own
 * (STORY.md's Grace beats are quiet - "no fanfare"). One placed per region landmark via
 * FDBDRegionDef::GraceEvents / ADBDRegionActor - see e.g. Ashen Rise's Debris Arch
 * (STORY.md Scene 4/5: the path opens, unearned, after Auren's first death).
 */
UCLASS()
class DAWNBEYONDDEATH_API ADBDLightGraceEvent : public AGraceEventActor
{
	GENERATED_BODY()

public:
	/** Light restored to Auren, normalised 0-1. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dawn|Grace")
	float LightRestoreNormalized = 0.25f;

	/** If set, fires this UDBDDialogueSubsystem line alongside the restore (e.g. Cath.Soren.05, DIALOGUE.md 3.4). NAME_None = silent. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dawn|Grace")
	FName LineId = NAME_None;

	/** Ability this Grace gives Auren (FINALE.md §2). None = Light only. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dawn|Grace")
	EDBDAbility GrantsAbility = EDBDAbility::None;

protected:
	virtual void BeginPlay() override;

private:
	UFUNCTION()
	void HandleFired();
};
