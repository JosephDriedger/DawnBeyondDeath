#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PulseAbility.generated.h"

class AEnemyCharacterBase;
class UDawnLightComponent;
class UNiagaraSystem;

/**
 * UPulseAbility
 * Radial burst of light emitted from Auren (Left Mouse Button).
 * Pushes back all darkness enemies in radius. Damage scales with Light level.
 * Costs no Light. Short cooldown.
 * GDD §8.3 — Pulse
 */
UCLASS(ClassGroup=(Dawn), meta=(BlueprintSpawnableComponent))
class DAWNBEYONDDEATH_API UPulseAbility : public UActorComponent
{
	GENERATED_BODY()

public:
	UPulseAbility();

	/** World-space radius of the pulse */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Pulse")
	float PulseRadius = 600.0f;

	/** Base damage at full light level */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Pulse")
	float BaseDamage = 20.0f;

	/** Outward impulse applied to hit enemies */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Pulse")
	float RepelImpulse = 900.0f;

	/**
	 * Light spent per pulse, as a fraction of max Light. Light is the shared resource (FINALE.md section 3): a free
	 * Pulse made every Lurker pack harmless - a measured defender who only Pulsed took 0 damage from a nest for
	 * a minute. A pulse never takes the last of the Light (that would be death by Light depletion).
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Pulse")
	float LightCost = 0.012f;

	/** Seconds between pulses */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Pulse")
	float CooldownSeconds = 1.5f;

	/** 0 when ready, 1 the moment it was used, falling to 0 as the cooldown runs out (the HUD's cooldown fill). */
	float GetCooldownFraction() const;

	/** Assign NS_PulseBurst in BP_Auren — radial burst played when the pulse fires */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Pulse|VFX")
	TObjectPtr<UNiagaraSystem> PulseEffect;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dawn|Pulse")
	bool bOnCooldown = false;

	/**
	 * Fire the pulse. Returns true if it executed.
	 * Call from AurenCharacter::ActivatePulse.
	 */
	UFUNCTION(BlueprintCallable, Category="Dawn|Pulse")
	bool ActivatePulse();

	/** Broadcast when pulse fires — wire up VFX/SFX in Blueprint */
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPulseFired);
	UPROPERTY(BlueprintAssignable, Category="Dawn|Pulse")
	FOnPulseFired OnPulseFired;

protected:
	virtual void BeginPlay() override;

private:
	FTimerHandle CooldownTimer;
	void ResetCooldown();
};
