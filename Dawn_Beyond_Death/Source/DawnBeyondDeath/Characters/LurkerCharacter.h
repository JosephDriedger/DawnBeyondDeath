#pragma once

#include "CoreMinimal.h"
#include "Characters/EnemyCharacterBase.h"
#include "Animation/AnimMontage.h"
#include "LurkerCharacter.generated.h"

UENUM(BlueprintType)
enum class ELurkerState : uint8
{
	Patrol   UMETA(DisplayName = "Patrol"),
	Standoff UMETA(DisplayName = "Standoff"),
	Lunge    UMETA(DisplayName = "Lunge"),
};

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
	float LungeCooldown = 4.5f;

	/** How far the Lurker wanders while patrolling */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Lurker")
	float PatrolRadius = 800.0f;

	/** Assign AM_Lurker_Attack in BP_Lurker — played directly on lunge */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dawn|Lurker")
	TObjectPtr<UAnimMontage> AttackMontage;

	/** Current AI state — read by ABP_Lurker to drive animation */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dawn|Lurker")
	ELurkerState LurkerState = ELurkerState::Patrol;

	/** A Spitter (ENEMIES.md): holds 8-13 m away and throws slow dark bolts instead of lunging. Set before it finishes spawning. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dawn|Lurker")
	bool bSpitter = false;

	/** Spitter: seconds between bolts, and the band of distance it holds from Auren (cm). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dawn|Lurker", meta=(EditCondition="bSpitter"))
	float SpitInterval = 3.2f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dawn|Lurker", meta=(EditCondition="bSpitter"))
	float SpitMinRange = 800.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dawn|Lurker", meta=(EditCondition="bSpitter"))
	float SpitMaxRange = 1300.0f;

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
	bool bLungeOnCooldown = false;
	FTimerHandle LungeCooldownTimer;
	FVector PatrolTarget = FVector::ZeroVector;

	TWeakObjectPtr<AActor> LungeTarget;
	FTimerHandle LungeHitTimer;
	FTimerHandle LungeAnimTimer;

	void ClearLungeAnim();
	void TickPatrol(float DeltaTime);
	void TickStandoff(float DeltaTime, AActor* Player);
	void TickSpitter(float DeltaTime, AActor* Player, float Dist);
	float SpitCooldownLeft = 1.5f;
	void DoLunge(AActor* Player);
	void CheckLungeHit();
	void ResetLungeCooldown();
	void PickNewPatrolTarget();
};
