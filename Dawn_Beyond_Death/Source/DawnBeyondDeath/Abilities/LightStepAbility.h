#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "LightStepAbility.generated.h"

/**
 * ULightStepAbility
 * Light Step (FINALE.md §2, given at Veilwood's Fork): a short dash in the direction Auren is
 * moving (or facing, if he isn't), untouchable while it lasts. Costs a little Light.
 *
 * Drives the CharacterMovementComponent's velocity rather than teleporting, so the dash follows
 * the ground and stops against walls. AAurenCharacter skips its own speed scaling while dashing.
 */
UCLASS(ClassGroup=(Dawn), meta=(BlueprintSpawnableComponent))
class DAWNBEYONDDEATH_API ULightStepAbility : public UActorComponent
{
	GENERATED_BODY()

public:
	ULightStepAbility();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|LightStep")
	float Distance = 750.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|LightStep")
	float DurationSeconds = 0.18f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|LightStep")
	float CooldownSeconds = 0.9f;

	/** 0 when ready, 1 the moment it was used, falling to 0 as the cooldown runs out (the HUD's cooldown fill). */
	float GetCooldownFraction() const;

	/** Light spent per step, normalised. Never spent if it would leave Auren with nothing. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|LightStep")
	float LightCost = 0.04f;

	/** Returns true if the step started. */
	UFUNCTION(BlueprintCallable, Category="Dawn|LightStep")
	bool TryStep();

	/** While true Auren takes no damage (AAurenCharacter::ApplyDamage). */
	UFUNCTION(BlueprintPure, Category="Dawn|LightStep")
	bool IsStepping() const { return bStepping; }

	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnLightStep);
	UPROPERTY(BlueprintAssignable, Category="Dawn|LightStep")
	FOnLightStep OnLightStep;

protected:
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

private:
	bool bStepping = false;
	bool bOnCooldown = false;
	float Elapsed = 0.0f;
	FVector Direction = FVector::ZeroVector;

	float SavedGroundFriction = 0.0f;
	float SavedBrakingDeceleration = 0.0f;

	FTimerHandle CooldownTimer;
	void EndStep();
};
