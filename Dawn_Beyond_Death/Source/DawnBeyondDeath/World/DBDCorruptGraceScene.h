#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Abilities/DBDAbilityTypes.h"
#include "DBDCorruptGraceScene.generated.h"

class USphereComponent;
class ACorruptCharacter;

/**
 * ADBDCorruptGraceScene
 * STORY.md Scene 10 / WORLDS.md "Grace 3: The Fork" - a Corrupt already placed in the region
 * (found by proximity, not spawned here - e.g. Veilwood's ForkCorrupt) rises and steps into the
 * Lurkers blocking the path ahead. The Lurkers it shields Auren from are frozen in place, same
 * mechanism as ADBDSorenAppearScene's "Lurkers freeze while Soren is visible" - the path simply
 * stops being a threat. The camera holds on the Corrupt for a moment, then returns control.
 *
 * Unlike ADBDSorenAppearScene the Corrupt is never destroyed or walked off afterwards - it stays
 * there, surrounded, per STORY.md: "What happens to him is left to the player's imagination."
 */
UCLASS()
class DAWNBEYONDDEATH_API ADBDCorruptGraceScene : public AActor
{
	GENERATED_BODY()

public:
	ADBDCorruptGraceScene();

	/** Passed to UDBDStoryDirector::TryFireBeat - fires once per playthrough. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dawn|Story")
	FName BeatId = TEXT("Veil.Grace3");

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dawn|Story")
	float TriggerRadius = 700.0f;

	/** The Corrupt this scene moves is the nearest ACorruptCharacter within this radius of this actor. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dawn|Story")
	float CorruptSearchRadius = 800.0f;

	/** Where the Corrupt steps to, blocking the path. Zero vector = stand in place (only frees the Lurkers). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dawn|Story")
	FVector StepToLocation = FVector::ZeroVector;

	/** Lurkers within this radius of StepToLocation are frozen when the scene fires - the path "clears". */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dawn|Story")
	float FreezeLurkerRadius = 900.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dawn|Story")
	float HoldSeconds = 4.0f;

	/** Ability this Grace gives Auren (FINALE.md §2). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dawn|Story")
	EDBDAbility GrantsAbility = EDBDAbility::None;

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

private:
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USphereComponent> Trigger;

	UPROPERTY(Transient)
	TObjectPtr<ACorruptCharacter> Corrupt;

	bool bFired = false;
	bool bWalking = false;

	void CheckInside();

	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* Comp, AActor* Other, UPrimitiveComponent* OtherComp,
	                     int32 OtherBodyIndex, bool bFromSweep, const FHitResult& Sweep);

	ACorruptCharacter* FindNearbyCorrupt() const;
	void FreezeBlockedLurkers() const;
};
