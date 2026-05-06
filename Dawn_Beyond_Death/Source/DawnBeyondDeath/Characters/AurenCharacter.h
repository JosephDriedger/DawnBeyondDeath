#pragma once

#include "CoreMinimal.h"
#include "Characters/DBDCharacterBase.h"
#include "AurenCharacter.generated.h"

class UDawnLightComponent;
class UPulseAbility;
class UBeamAbility;
class USpringArmComponent;
class UCameraComponent;
class UInputMappingContext;
class UInputAction;
struct FInputActionValue;


/**
 * AAurenCharacter
 * The player character. An Angel of Light waking up in a dying world.
 *
 * Abilities (GDD §8.3):
 *   Pulse — LMB. Radial light burst. Repels enemies. Scales with Light. Free.
 *   Beam  — RMB hold. Sustained directed beam. Drains Light. Locked < 25%.
 *            Kills a Corrupt via Beam → purification fires.
 *
 * Movement (GDD §8.2):
 *   Walk/run with smooth blending. Sprint only when Light > 60%.
 *   Movement speed scales with Light level.
 */
UCLASS()
class DAWNBEYONDDEATH_API AAurenCharacter : public ADBDCharacterBase
{
	GENERATED_BODY()

public:
	AAurenCharacter();

	// ── Components ────────────────────────────────────────────────────────────
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dawn|Camera")
	TObjectPtr<USpringArmComponent> CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dawn|Camera")
	TObjectPtr<UCameraComponent> FollowCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dawn|Light")
	TObjectPtr<UDawnLightComponent> DawnLight;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dawn|Abilities")
	TObjectPtr<UPulseAbility> Pulse;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dawn|Abilities")
	TObjectPtr<UBeamAbility> Beam;

	// ── Input Actions ─────────────────────────────────────────────────────────
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Input")
	TObjectPtr<UInputMappingContext> DefaultMappingContext;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Input")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Input")
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Input")
	TObjectPtr<UInputAction> JumpAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Input")
	TObjectPtr<UInputAction> SprintAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Input")
	TObjectPtr<UInputAction> PulseAction;    // LMB

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Input")
	TObjectPtr<UInputAction> BeamAction;     // RMB hold

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Input")
	TObjectPtr<UInputAction> InteractAction; // E key

	// ── Movement config ───────────────────────────────────────────────────────
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Movement")
	float WalkSpeed = 400.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Movement")
	float SprintSpeed = 700.0f;

	/** Light threshold (normalised) above which sprinting is allowed (GDD: 0.60) */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Movement")
	float SprintLightThreshold = 0.60f;

	/** How far in front of Auren the interact trace reaches (cm) */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Interact")
	float InteractReach = 250.0f;

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	virtual void OnDeath_Implementation(AActor* DamageCauser, const FString& Cause) override;

private:
	bool bSprintHeld = false;

	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);
	void SprintStart();
	void SprintStop();
	void ActivatePulse();
	void BeamStart();
	void BeamStop();
	void Interact();

	/** Scale walk speed with light level each tick (GDD: movement slows at low Light) */
	void UpdateMovementSpeed();
};
