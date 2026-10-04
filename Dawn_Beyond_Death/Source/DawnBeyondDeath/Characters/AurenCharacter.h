#pragma once

#include "CoreMinimal.h"
#include "Characters/DBDCharacterBase.h"
#include "Abilities/DBDAbilityTypes.h"
#include "AurenCharacter.generated.h"

class UDawnLightComponent;
class UPulseAbility;
class UBeamAbility;
class ULightStepAbility;
class USanctumAbility;
class USpringArmComponent;
class UCameraComponent;
class UPointLightComponent;
class UInputMappingContext;
class UInputAction;
class UDBDAnimInstance;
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

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dawn|Light")
	TObjectPtr<UPointLightComponent> AurenPointLight;

	/** Intensity of the point light at full light (1.0). Scales linearly with CurrentLight. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Light")
	float MaxLightIntensity = 8000.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dawn|Abilities")
	TObjectPtr<UPulseAbility> Pulse;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dawn|Abilities")
	TObjectPtr<UBeamAbility> Beam;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dawn|Abilities")
	TObjectPtr<ULightStepAbility> LightStep;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dawn|Abilities")
	TObjectPtr<USanctumAbility> Sanctum;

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

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Input")
	TObjectPtr<UInputAction> PauseAction;    // Esc

	/** Defaults to /Game/Input/Actions/IA_LightStep (Q / B) - no BP_Auren edit needed. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Input")
	TObjectPtr<UInputAction> LightStepAction;

	/** Defaults to /Game/Input/Actions/IA_Sanctum (F / Y). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Input")
	TObjectPtr<UInputAction> SanctumAction;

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

	/** Assign AM_Auren_HitReact in BP_Auren — played on any non-lethal hit */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dawn|Combat")
	TObjectPtr<UAnimMontage> HitReactMontage;

	/** Assign AM_Auren_Death in BP_Auren — played on death before respawn */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dawn|Combat")
	TObjectPtr<UAnimMontage> DeathMontage;

	// ── Actions (input-bound; public so scripted scenes and the test harness can drive them) ──
	void SprintStart();
	void SprintStop();
	UFUNCTION(BlueprintCallable, Category="Dawn|Abilities")
	void ActivatePulse();
	UFUNCTION(BlueprintCallable, Category="Dawn|Abilities")
	void BeamStart();
	UFUNCTION(BlueprintCallable, Category="Dawn|Abilities")
	void BeamStop();
	UFUNCTION(BlueprintCallable, Category="Dawn|Abilities")
	void ActivateLightStep();
	UFUNCTION(BlueprintCallable, Category="Dawn|Abilities")
	void ActivateSanctum();

	/** Whether this run has unlocked Ability yet (UDBDGameInstance; FINALE.md §2). */
	UFUNCTION(BlueprintPure, Category="Dawn|Abilities")
	bool HasAbility(EDBDAbility Ability) const;

	// ── Animation ─────────────────────────────────────────────────────────────
	/** Drive the skeleton from the native animation layer (Anim/DBDAnimInstance) instead of ABP_Auren + montages */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Animation")
	bool bUseNativeAnimation = true;

	/** Play the Resurrect clip and hold input when the level starts (the opening of the game) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dawn|Animation")
	bool bWakeOnStart = false;

	UPROPERTY(Transient, BlueprintReadOnly, Category="Dawn|Animation")
	TObjectPtr<UDBDAnimInstance> NativeAnim;

	/** Kneel in prayer (shrines). Auren stays kneeling until EndKneel. */
	UFUNCTION(BlueprintCallable, Category="Dawn|Animation")
	void BeginKneel();

	UFUNCTION(BlueprintCallable, Category="Dawn|Animation")
	void EndKneel();

	virtual void ApplyDamage(float Amount, AActor* DamageCauser, const FString& DamageCause) override;

	/** The IInteractable actor currently in front of Auren, if any — used by the HUD to show its prompt. */
	UFUNCTION(BlueprintPure, Category="Dawn|Interact")
	AActor* GetInteractTarget() const;

	// Light is Auren's only vital resource (GDD 7.1): hits cost Light (ApplyDamage), and he dies when it runs out.
	// The inherited Health value plays no part for him.

	/** Footsteps and the opening controls hint (tuning lives on the component). */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dawn|Feedback")
	TObjectPtr<class UAurenFeedbackComponent> Feedback;

	// -- Playtest console commands (open the console with the backtick key; do nothing in Shipping) ---------------
	/** DBDGoto Ashen|Veil|Cathedral|Dawn - loads that region with the abilities Auren would have by then. */
	UFUNCTION(Exec) void DBDGoto(const FString& Region);
	/** DBDTp <x> <y> - move to that spot (metres from the region centre; the region's ground is found for you). */
	UFUNCTION(Exec) void DBDTp(float XMetres, float YMetres);
	/** DBDUnlockAll - Beam, Light Step and Sanctum. */
	UFUNCTION(Exec) void DBDUnlockAll();
	/** DBDRefill - full Light and health. */
	UFUNCTION(Exec) void DBDRefill();
	/** DBDMercy <purified> <destroyed> - decides which ending the run earns. */
	UFUNCTION(Exec) void DBDMercy(int32 Purified, int32 Destroyed);

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	virtual void OnDeath_Implementation(AActor* DamageCauser, const FString& Cause) override;

private:
	bool bSprintHeld = false;

	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);
	void Interact();
	AActor* FindInteractTarget() const;
	void TogglePause();

	/** Scale walk speed with light level each tick (GDD: movement slows at low Light) */
	void UpdateMovementSpeed();

	UFUNCTION()
	void OnHit(float Amount, AActor* DamageCauser);

	void NotifyDialogueOfCombat();

	UFUNCTION()
	void HandleLightDepleted();

	TWeakObjectPtr<AActor> PendingDeathCauser;
	FString PendingDeathCause;

	/** The narration's two lines about Light (shrine glow, Light running low): edges, so each fires as it happens. */
	bool bWasAtShrine = false;
	bool bWasLow = false;
	static constexpr float LowLightHint = 0.25f;

	FTimerHandle RespawnTimer;
	FTimerHandle RespawnFadeTimer;
	FTimerHandle InputRestoreTimer;
	/** The world takes him back behind black: out over the end of his fall, back up as he rises at the shrine. */
	static constexpr float RespawnFadeOut = 0.6f;
	static constexpr float RespawnFadeIn = 1.0f;
	bool bKneeling = false;
	void RestoreInputAfterWake();
	void GetUpAfterDeath();
	UFUNCTION()
	void HandleClipFinished(FName ClipName);
	float PendingLightRestore = 0.20f;
	void ExecuteRespawn();
};
