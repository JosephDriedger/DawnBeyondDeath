#pragma once

#include "CoreMinimal.h"
#include "Characters/DBDCharacterBase.h"
#include "Anim/DBDAnimLibrary.h"
#include "EnemyCharacterBase.generated.h"

class UDBDAnimInstance;

/**
 * AEnemyCharacterBase
 * Base class for all corrupted enemies.
 * Enemies flee from or are repelled by Auren's divine light.
 * Aggression scales with Repentance level.
 */
UCLASS(Abstract)
class DAWNBEYONDDEATH_API AEnemyCharacterBase : public ADBDCharacterBase
{
	GENERATED_BODY()

public:
	AEnemyCharacterBase();

	/** How much damage this enemy deals per hit */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Enemy")
	float AttackDamage = 15.0f;

	/**
	 * Max detection range — reached when Auren's Light is at full.
	 * Brighter Auren = detectable from farther away (GDD §9.1).
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Enemy")
	float DetectionRadius = 800.0f;

	/**
	 * Detection range floor when Auren's Light is at 0.
	 * Ensures enemies still sense Auren when he's right on top of them in the dark.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Enemy")
	float MinDetectionRange = 200.0f;

	/** Light level at which this enemy flees instead of attacks */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Enemy")
	float LightFleeThreshold = 0.75f;

	/** True once the player has been detected; cleared only when Auren moves past the lose range */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dawn|Enemy")
	bool bPlayerDetected = false;

	/** How much Grace the player gains for defeating this enemy */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Enemy")
	float GraceOnDefeat = 10.0f;

	/** Whether this enemy is currently fleeing from light */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dawn|Enemy")
	bool bIsFleeing = false;

	/** Distance within which this enemy continuously drains Auren's Light */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Enemy")
	float ProximityDrainRadius = 200.0f;

	/** Light drained per second when Auren is within ProximityDrainRadius */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Enemy")
	float ProximityLightDrainRate = 0.005f;

	/** Drive the skeleton from the native animation layer (Anim/DBDAnimInstance) instead of the Animation Blueprint */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Animation")
	bool bUseNativeAnimation = true;

	UPROPERTY(Transient, BlueprintReadOnly, Category="Dawn|Animation")
	TObjectPtr<UDBDAnimInstance> NativeAnim;

	/** Called by DawnLightComponent when light enters/leaves this enemy's range */
	UFUNCTION(BlueprintCallable, Category="Dawn|Enemy")
	void ReactToLight(float LightLevel);

	/** Story-director cutscene hook: a frozen enemy stops hunting, attacking and moving (WORLDS.md: "Lurkers freeze while Soren is visible"). */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dawn|Enemy")
	bool bFrozen = false;

	UFUNCTION(BlueprintCallable, Category="Dawn|Enemy")
	void SetFrozen(bool bInFrozen) { bFrozen = bInFrozen; }

	/**
	 * Farther than this from Auren (cm) an enemy rests: it stops thinking and moving, and animates only while on
	 * screen, until he comes back within it. A region keeps every nest within ~800 m alive, and all of them hunting
	 * and patrolling at full rate was most of the game thread's work for things no one could see.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Enemy")
	float RestDistance = 9000.0f;

	bool IsResting() const { return bResting; }

protected:
	/** Which baked clip set this enemy uses */
	virtual EDBDAnimCharacter GetAnimKind() const { return EDBDAnimCharacter::Lurker; }

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void OnDeath_Implementation(AActor* DamageCauser, const FString& Cause) override;

	/**
	 * Light-scaled detection check. Call once per subclass Tick instead of
	 * rolling a local FindPlayer. Returns the player pawn when detected, nullptr when not.
	 *
	 * Acquire range = Lerp(MinDetectionRange, DetectionRadius, AurenLightNormalized)
	 * Lose range    = DetectionRadius * 1.5  (fixed — so detection doesn't flicker)
	 *
	 * bPlayerDetected persists between frames; call this every Tick to keep it current.
	 */
	AActor* UpdatePlayerDetection();

	/** Auren's normalised Light level, cached by the base Tick each frame */
	float CachedPlayerLightNormalized = 0.0f;

	UFUNCTION(BlueprintNativeEvent, Category="Dawn|Enemy")
	void OnStartFleeing();
	virtual void OnStartFleeing_Implementation() {}

	UFUNCTION(BlueprintNativeEvent, Category="Dawn|Enemy")
	void OnStopFleeing();
	virtual void OnStopFleeing_Implementation() {}

private:
	UFUNCTION()
	void OnHit(float Amount, AActor* DamageCauser);

	/** Twice a second: rest when Auren is past RestDistance, wake when he is back inside it. */
	void UpdateRest();
	void SetResting(bool bRest);
	FTimerHandle RestTimer;
	bool bResting = false;
	/** The components (and controller) resting stopped, to start again on waking. */
	TArray<TWeakObjectPtr<UActorComponent>> RestedComponents;
	TWeakObjectPtr<AController> RestedController;
	/** The mesh's EVisibilityBasedAnimTickOption while awake. */
	uint8 AwakeAnimTickOption = 0;
};
