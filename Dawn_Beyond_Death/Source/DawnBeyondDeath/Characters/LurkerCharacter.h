#pragma once

#include "CoreMinimal.h"
#include "Characters/EnemyCharacterBase.h"
#include "LurkerCharacter.generated.h"

/** Internal AI state for the Lurker — not exposed to Blueprint (private impl). */
enum class ELurkerState : uint8 { Patrol, Standoff, Lunge };

/**
 * ALurkerCharacter
 * Fully consumed. Nothing of the Angel remains.
 * Fast, low health. Driven entirely by proximity to Auren's light.
 *
 * Behavior (GDD §9.2):
 *   - Repelled when Auren's Light is above LightFleeThreshold
 *   - Maintains a standoff distance at the edge of the light radius
 *   - Attacks (lunge) when Light drops below threshold
 *   - Patrols loosely when Auren is undetected
 */
UCLASS()
class DAWNBEYONDDEATH_API ALurkerCharacter : public AEnemyCharacterBase
{
	GENERATED_BODY()

public:
	ALurkerCharacter();

	/** Distance Lurker tries to hold from player while in standoff */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Lurker")
	float StandoffDistance = 480.0f;

	/** Distance at which a lunge is triggered */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Lurker")
	float LungeDistance = 220.0f;

	/** Impulse applied to Lurker during a lunge */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Lurker")
	float LungeImpulse = 1200.0f;

	/** How long before another lunge can occur */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Lurker")
	float LungeCooldown = 2.5f;

	/** How far the Lurker wanders while patrolling */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Lurker")
	float PatrolRadius = 800.0f;

	/** True during an active lunge — read by ABP_Lurker to trigger attack animation */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dawn|Lurker")
	bool bIsLunging = false;

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	virtual void OnStartFleeing_Implementation() override;
	virtual void OnStopFleeing_Implementation() override;
	virtual void OnDeath_Implementation(AActor* DamageCauser, const FString& Cause) override;

private:
	ELurkerState State = ELurkerState::Patrol;

	bool bLungeOnCooldown = false;
	FTimerHandle LungeCooldownTimer;
	FVector PatrolTarget = FVector::ZeroVector;

	TWeakObjectPtr<AActor> LungeTarget;
	FTimerHandle LungeHitTimer;

	AActor* FindPlayer() const;
	void TickPatrol(float DeltaTime);
	void TickStandoff(float DeltaTime, AActor* Player);
	void DoLunge(AActor* Player);
	void CheckLungeHit();
	void ResetLungeCooldown();
	void PickNewPatrolTarget();
};
