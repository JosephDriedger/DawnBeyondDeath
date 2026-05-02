#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "BeamAbility.generated.h"

class AEnemyCharacterBase;
class UDawnLightComponent;
class UCameraComponent;

/**
 * UBeamAbility
 * Sustained directed beam of light (hold Right Mouse Button).
 * Continuously damages a targeted enemy. Drains Auren's Light while active.
 * Locked when Light drops below LightLockThreshold.
 * If held on a Corrupt until HP reaches 0 → purification fires instead of
 * standard dissolution (the Corrupt's OnBeamKilled delegate is broadcast).
 * GDD §8.3 — Beam
 */
UCLASS(ClassGroup=(Dawn), meta=(BlueprintSpawnableComponent))
class DAWNBEYONDDEATH_API UBeamAbility : public UActorComponent
{
	GENERATED_BODY()

public:
	UBeamAbility();

	/** Maximum trace distance for the beam */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Beam")
	float BeamRange = 1500.0f;

	/** Damage per second while beam is held on a target */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Beam")
	float DamagePerSecond = 30.0f;

	/** Normalised light drained per second while beam is active (0–1) */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Beam")
	float LightDrainPerSecond = 0.08f;

	/** Beam locks when Light drops below this normalised value */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Beam")
	float LightLockThreshold = 0.25f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dawn|Beam")
	bool bBeamActive = false;

	/** Begin firing the beam (call on input Started) */
	UFUNCTION(BlueprintCallable, Category="Dawn|Beam")
	void StartBeam();

	/** Release the beam (call on input Completed/Canceled) */
	UFUNCTION(BlueprintCallable, Category="Dawn|Beam")
	void StopBeam();

	/** Broadcast when beam state changes — wire up VFX/SFX in Blueprint */
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnBeamStateChanged, bool, bActive);
	UPROPERTY(BlueprintAssignable, Category="Dawn|Beam")
	FOnBeamStateChanged OnBeamStateChanged;

	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;

protected:
	virtual void BeginPlay() override;

private:
	TWeakObjectPtr<AEnemyCharacterBase> CurrentTarget;
	AEnemyCharacterBase* TraceForEnemy() const;
};
