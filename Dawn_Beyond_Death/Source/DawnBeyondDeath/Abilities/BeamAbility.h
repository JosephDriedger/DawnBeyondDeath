#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "BeamAbility.generated.h"

class AEnemyCharacterBase;
class ADBDCharacterBase;
class ADBDArenaPillar;
class UDawnLightComponent;
class UCameraComponent;
class UNiagaraSystem;
class UNiagaraComponent;
class UAudioComponent;
class UDBDLightBeamComponent;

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

	/** How far off the view an enemy may be (degrees) and still be taken by the Beam, if Auren can see it: aiming from
	 *  behind a shoulder, with the camera looking a little down, should not have to be exact. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Beam")
	float AimConeDegrees = 7.0f;

	/** The beam's colour and glow (UDBDLightBeamComponent). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Beam|VFX")
	FLinearColor BeamColor = FLinearColor(0.70f, 0.85f, 1.0f);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Beam|VFX")
	float BeamStrength = 4.0f;

	/** Assign NS_BeamImpact in BP_Auren — looping sparks at the hit point */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Beam|VFX")
	TObjectPtr<UNiagaraSystem> BeamImpactEffect;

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
	/** The held Beam's hum, faded out when it ends. */
	UPROPERTY(Transient)
	TObjectPtr<UAudioComponent> BeamHum;

	/** The beam itself (the same one the cutscenes draw). */
	UPROPERTY(Transient)
	TObjectPtr<UDBDLightBeamComponent> BeamVisual;

	UPROPERTY(Transient)
	TObjectPtr<UNiagaraComponent> ActiveImpactFX;

	TWeakObjectPtr<ADBDCharacterBase> CurrentTarget;
	float DiagTimer = 0.0f;

	/** Where the Beam goes this frame: the living enemy nearest the centre of the view (within AimConeDegrees, in range,
	 *  in Auren's sight) or, with none, along the view to the first surface. Relights a dark arena pillar it touches. */
	ADBDCharacterBase* Aim(FVector& OutEnd) const;
	/** Where the beam leaves Auren: his right hand, or his chest. */
	FVector BeamSource() const;

	void SpawnBeamVFX();
	void StopBeamVFX();
	void UpdateBeamVFX(const FVector& BeamEnd, bool bHasTarget);
};
