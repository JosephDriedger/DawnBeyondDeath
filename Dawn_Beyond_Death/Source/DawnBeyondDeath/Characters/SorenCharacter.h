#pragma once

#include "CoreMinimal.h"
#include "Characters/DBDCharacterBase.h"
#include "Anim/DBDAnimLibrary.h"
#include "SorenCharacter.generated.h"

class UDBDAnimInstance;
class UMaterialInstanceDynamic;
class AAurenCharacter;
class ADBDArenaPillar;
class ADBDWrathRing;
class ALurkerCharacter;

/**
 * Where Soren is in the finale (FINALE.md §3).
 * Cinematic : regional encounters - he watches, speaks, never fights.
 * Phase1-3  : the fight on the Dawn Terrace, each third of his health one phase.
 * Broken    : between phases - he's on his knees and can't be hurt; the memory cutscenes go here.
 * Defeated  : Auren has won. What happens next is the ending (decided by the run's mercy).
 */
UENUM(BlueprintType)
enum class ESorenPhase : uint8
{
	Cinematic,
	Phase1,
	Phase2,
	Phase3,
	Broken,
	Defeated,
};

/** How Soren fights in one phase. Each phase is harder than the last. */
USTRUCT(BlueprintType)
struct FSorenPhaseTuning
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Soren")
	float WalkSpeed = 300.0f;

	/** Seconds between Strikes once he's in reach. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Soren")
	float StrikeCooldown = 2.6f;

	/** Seconds between Wraths. 0 = no Wrath this phase. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Soren")
	float WrathCooldown = 0.0f;

	/** Lurkers he calls from the cliff edge whenever fewer than this remain. 0 = none. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Soren")
	int32 LurkerPack = 0;

	/** Light drained from Auren per second when near him, unless Auren stands on holy ground. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Soren")
	float LightDrainPerSecond = 0.0f;

	/** Seconds between putting out an arena pillar. 0 = no pillars this phase. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Soren")
	float ExtinguishInterval = 0.0f;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSorenPhaseBroken, int32, NextPhase);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnSorenDefeated);

/**
 * ASorenCharacter
 * The antagonist. An Angel who refused to pass through death, and Auren's brother in arms.
 *
 * The final fight (FINALE.md §3) is winnable and runs entirely in C++: three phases on the Dawn
 * Terrace, a third of his health each. Phase 1 walks Auren down and Strikes; phase 2 adds Wrath
 * (a growing ground ring, then a blast) and calls Lurkers; phase 3 drains Auren's Light and puts
 * out the arena's pillars of light one by one. Between phases he breaks and kneels (OnPhaseBroken);
 * at the end he is Defeated (OnSorenDefeated). If Auren dies mid-fight, he returns at the arena
 * edge and the current phase restarts.
 *
 * His health shows on him, not on a bar: gold light breaks through his darkness as he weakens.
 */
UCLASS()
class DAWNBEYONDDEATH_API ASorenCharacter : public ADBDCharacterBase
{
	GENERATED_BODY()

public:
	ASorenCharacter();

	// ── Animation (native layer, Tools/anim clips) ────────────────────────────
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Animation")
	bool bUseNativeAnimation = true;

	UPROPERTY(Transient, BlueprintReadOnly, Category="Dawn|Animation")
	TObjectPtr<UDBDAnimInstance> NativeAnim;

	UFUNCTION(BlueprintCallable, Category="Dawn|Animation")
	float PlayStrikeAnimation();

	UFUNCTION(BlueprintCallable, Category="Dawn|Animation")
	float PlayWrathAnimation();

	/** Kneels and stays there (KneelLoop). */
	UFUNCTION(BlueprintCallable, Category="Dawn|Animation")
	float PlayKneelAnimation();

	/** Stand with arms folded, watching (regional encounters) vs. hands-behind-back idle (default). */
	UFUNCTION(BlueprintCallable, Category="Dawn|Animation")
	void SetWatching(bool bWatching);

	// ── The fight ─────────────────────────────────────────────────────────────
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dawn|Soren")
	ESorenPhase Phase = ESorenPhase::Cinematic;

	/** Tuning for phases 1, 2 and 3 (index 0-2). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Soren")
	TArray<FSorenPhaseTuning> PhaseTuning;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Soren")
	float StrikeRange = 280.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Soren")
	float StrikeDamage = 18.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Soren")
	float WrathRadius = 650.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Soren")
	float WrathDamage = 30.0f;

	/** How long he stays on his knees between phases. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Soren")
	float BreakSeconds = 4.0f;

	/** Phase 3's drain reaches this far. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Soren")
	float DrainRadius = 1800.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Soren")
	int32 ArenaPillarCount = 6;

	/** Pillars stand on a ring this far from where the fight began. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Soren")
	float ArenaPillarRingRadius = 5000.0f;

	/** He only puts out a pillar Auren is using: one this near him. A pillar lost while he crosses the arena stayed lost, and
	 *  the next holy ground was 50 m on, under the drain. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Soren")
	float PillarReach = 800.0f;

	/** The Light (fraction) Auren has when a new phase begins: the break and the memory are a breath between them. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Soren")
	float PhaseBreakLight = 0.80f;

	/** Lurkers come from the edge of a ring this far out. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Soren")
	float LurkerSpawnRadius = 6500.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Soren")
	float LurkerCallInterval = 18.0f;

	/** 1-3 while fighting or broken (the phase he's in or about to enter); 0 before. */
	UFUNCTION(BlueprintPure, Category="Dawn|Soren")
	int32 GetPhaseNumber() const { return PhaseNumber; }

	UFUNCTION(BlueprintPure, Category="Dawn|Soren")
	bool IsAttacking() const { return bAttacking; }
	bool IsFighting() const { return Phase == ESorenPhase::Phase1 || Phase == ESorenPhase::Phase2 || Phase == ESorenPhase::Phase3; }

	/** Start the fight where he stands (the Dawn Terrace). Called by ADBDSorenAppearScene. */
	UFUNCTION(BlueprintCallable, Category="Dawn|Soren")
	void BeginBossFight();

	UPROPERTY(BlueprintAssignable, Category="Dawn|Soren")
	FOnSorenPhaseBroken OnPhaseBroken;

	UPROPERTY(BlueprintAssignable, Category="Dawn|Soren")
	FOnSorenDefeated OnSorenDefeated;

	/** Keep him on his knees past BreakSeconds (a memory is playing). Call from OnPhaseBroken. */
	void HoldBreak();

	/** He rises and the next phase begins. Only while Broken. */
	void EndBreak();

	/** Cutscenes set the light on him directly (the endings); bOn=false gives it back to his health. */
	void SetGlowOverride(bool bOn, const FLinearColor& Color, float Strength);

	/** Only takes damage while fighting, and never past the end of the current phase. */
	virtual void ApplyDamage(float Amount, AActor* DamageCauser, const FString& DamageCause) override;

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	/** He is never killed - running out of health is Defeated, not death. */
	virtual void OnDeath_Implementation(AActor* DamageCauser, const FString& Cause) override;

	UFUNCTION()
	void HandleClipFinished(FName ClipName);

private:
	int32 PhaseNumber = 0;
	float PhaseStartHealth = 0.0f;
	FVector ArenaCenter = FVector::ZeroVector;
	FVector ArenaEntry = FVector::ZeroVector;
	int32 KnownAurenDeaths = 0;

	bool bAttacking = false;
	bool bDrainHinted = false;       // the pillar hints in phase 3, said once each
	bool bPillarHinted = false;
	float StrikeCooldownLeft = 0.0f;
	float WrathCooldownLeft = 0.0f;
	float LurkerCallLeft = 0.0f;
	float ExtinguishLeft = 0.0f;

	FTimerHandle AttackHitTimer;
	FTimerHandle AttackEndTimer;
	FTimerHandle BreakTimer;

	UPROPERTY(Transient)
	TObjectPtr<ADBDWrathRing> WrathRing;

	UPROPERTY(Transient)
	TArray<TObjectPtr<ADBDArenaPillar>> Pillars;

	TArray<TWeakObjectPtr<ALurkerCharacter>> CalledLurkers;

	UPROPERTY(Transient)
	TObjectPtr<UMaterialInstanceDynamic> GlowMID;

	bool bGlowOverride = false;
	FLinearColor GlowOverrideColor = FLinearColor::White;
	float GlowOverrideStrength = 0.0f;

	void EnsureGlow();

	const FSorenPhaseTuning& Tuning() const;
	AAurenCharacter* FindAuren() const;
	float GroundZ(float X, float Y, float Fallback) const;

	void EnterPhase(int32 Number);
	void BreakPhase();
	void Defeat();
	void RestartPhase();
	void SayHint(const TCHAR* LineId);
	void CancelAttack();

	void StartStrike();
	void LandStrike();
	void StartWrath();
	void LandWrath();
	void EndAttack();

	void CallLurkers();
	void DismissLurkers();
	void SpawnPillars();
	void ExtinguishOnePillar(const FVector& NearTo);

	void UpdateGlow(float Time);
};
