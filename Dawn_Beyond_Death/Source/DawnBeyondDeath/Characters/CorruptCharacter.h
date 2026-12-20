#pragma once

#include "CoreMinimal.h"
#include "Characters/EnemyCharacterBase.h"
#include "CorruptCharacter.generated.h"

/**
 * ACorruptCharacter
 * A former Angel consumed before he could pass through death.
 * Still carries a remnant of original light — can be reached by Auren's Beam.
 *
 * Two defeat paths (GDD §9.3):
 *   Destroy  — Pulse or melee to HP 0. Dissolves into dark particles. Repentance decreases.
 *   Purify   — Beam held to HP 0 while bBeingBeamed=true. Purification sequence fires.
 *              Repentance increases. Small Light restore pulse emitted.
 *
 * BeamAbility sets bBeingBeamed each tick while targeting this actor.
 */
UCLASS()
class DAWNBEYONDDEATH_API ACorruptCharacter : public AEnemyCharacterBase
{
	GENERATED_BODY()

public:
	ACorruptCharacter();

	/** Light restored to Auren on successful purification (normalised 0–1) */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Corrupt")
	float PurificationLightRestore = 0.15f;

	/** Repentance added to player on purification */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Corrupt")
	float PurificationRepentanceGain = 20.0f;

	/** Repentance removed from player on destruction */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Corrupt")
	float DestructionRepentanceLoss = 15.0f;

	/** Set by BeamAbility each tick while this Corrupt is the active beam target */
	UFUNCTION(BlueprintCallable, Category="Dawn|Corrupt")
	void SetBeingBeamed(bool bActive);

	UFUNCTION(BlueprintPure, Category="Dawn|Corrupt")
	bool IsBeingBeamed() const { return bBeingBeamed; }

	/**
	 * Broadcast when purification fires — hook up VFX (brighten, flash, dissolve into light).
	 * The flash of the Corrupt's former Angelic self is driven from Blueprint.
	 */
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPurificationStarted);
	UPROPERTY(BlueprintAssignable, Category="Dawn|Corrupt")
	FOnPurificationStarted OnPurificationStarted;

	/** Broadcast when destroyed (not purified) — hook up dark particle dissolve VFX */
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnCorruptDestroyed);
	UPROPERTY(BlueprintAssignable, Category="Dawn|Corrupt")
	FOnCorruptDestroyed OnCorruptDestroyed;

	/** Start on its knees (Veilwood scenes): plays the kneel loop and stays put until purified or disturbed */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dawn|Corrupt")
	bool bStartKneeling = false;

	/**
	 * For a Corrupt placed in a region (FDBDCorruptSpawn), the story beat recorded when it is purified or destroyed:
	 * "Corrupt.<Region>.<Scene>". The region does not raise it again once that beat is in the run, so one Corrupt counts
	 * once toward the ending however often its ground streams back in. None for the risen of an ambush.
	 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dawn|Corrupt")
	FName StoryId;

	/** Play the melee attack clip. Damage lands on the clip's Strike event. Returns the clip length. */
	UFUNCTION(BlueprintCallable, Category="Dawn|Corrupt")
	float PlayAttackAnimation();

	/** Distance at which the attack triggers */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Corrupt")
	float MeleeRange = 220.0f;

	/** How long before another attack can start */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Corrupt")
	float AttackCooldownSeconds = 2.4f;

protected:
	virtual EDBDAnimCharacter GetAnimKind() const override { return EDBDAnimCharacter::Corrupt; }
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void OnDeath_Implementation(AActor* DamageCauser, const FString& Cause) override;

private:
	bool bBeingBeamed = false;
	bool bAttackOnCooldown = false;
	TWeakObjectPtr<AActor> AttackTarget;
	FTimerHandle AttackCooldownTimer;

	void ExecutePurification(AActor* DamageCauser);
	void ExecuteDestruction(AActor* DamageCauser);

	void StartAttack(AActor* Player);
	void ResetAttackCooldown();

	UFUNCTION()
	void HandleClipEvent(FName ClipName, FName EventName);
};
