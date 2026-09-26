#pragma once

#include "CoreMinimal.h"
#include "Characters/DBDCharacterBase.h"
#include "Anim/DBDAnimLibrary.h"
#include "SorenCharacter.generated.h"

class UDBDAnimInstance;

/**
 * Boss phase — drives animation state and combat logic.
 * Cinematic  : Regional encounters. Soren speaks 1-2 lines, no combat.
 * Engaged    : Final boss arena. Auren can damage Soren.
 * ScriptedLoss : Soren drops below ScriptedLossThreshold. Auren is downed.
 * FinishingMove: Soren's finishing animation + dialogue plays.
 * Resolved   : Dawn fires. Grace granted. Fight is permanently over.
 */
UENUM(BlueprintType)
enum class ESorenPhase : uint8
{
    Cinematic       UMETA(DisplayName = "Cinematic"),
    Engaged         UMETA(DisplayName = "Engaged"),
    ScriptedLoss    UMETA(DisplayName = "Scripted Loss"),
    FinishingMove   UMETA(DisplayName = "Finishing Move"),
    Resolved        UMETA(DisplayName = "Resolved"),
};

/**
 * ASorenCharacter
 * The antagonist. An Angel who refused to pass through death and now
 * enforces the darkness — believing suffering is the only true grace.
 *
 * Combat design (GDD §10.1):
 *   The final boss fight is scripted to be unwinnable.
 *   Auren damages Soren normally until ScriptedLossThreshold is reached.
 *   At that point the fight stops — Soren executes a finishing move,
 *   Auren falls, and the Dawn fires the ending Grace event.
 *
 * Blueprint handles: movement AI, attack anims, cinematic sequences.
 * C++ handles: HP tracking, threshold detection, phase transitions, death prevention.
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

    /** A melee cut. ApplyStrikeDamageToPlayer fires on the clip's Strike event. Returns the clip length. */
    UFUNCTION(BlueprintCallable, Category="Dawn|Animation")
    float PlayStrikeAnimation();

    /** The area burst. ApplyWrathDamageToPlayer fires on the WrathRelease event. */
    UFUNCTION(BlueprintCallable, Category="Dawn|Animation")
    float PlayWrathAnimation();

    /** The Passing ending: he kneels to the dawn and stays there. */
    UFUNCTION(BlueprintCallable, Category="Dawn|Animation")
    float PlayKneelAnimation();

    /** Stand with arms folded, watching (regional encounters) vs. hands-behind-back idle (default). */
    UFUNCTION(BlueprintCallable, Category="Dawn|Animation")
    void SetWatching(bool bWatching);

    // ── Boss Phase ────────────────────────────────────────────────────────────
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dawn|Soren")
    ESorenPhase Phase = ESorenPhase::Cinematic;

    /** Normalised HP at which the scripted loss sequence fires (GDD: 0.40) */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Soren")
    float ScriptedLossThreshold = 0.40f;

    /** How much Grace is granted to Auren when the dawn resolves the fight */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Soren")
    float GraceOnResolution = 50.0f;

    /** Damage Soren deals per melee strike */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Soren")
    float StrikeDamage = 25.0f;

    /** Damage Soren's area wrath attack deals */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Soren")
    float WrathDamage = 40.0f;

    // ── Phase Control ─────────────────────────────────────────────────────────

    /** Call this from the level Blueprint / cinematic trigger to begin the boss fight */
    UFUNCTION(BlueprintCallable, Category="Dawn|Soren")
    void BeginBossFight();

    /** Call from Blueprint after the finishing move animation completes */
    UFUNCTION(BlueprintCallable, Category="Dawn|Soren")
    void FinishingMoveComplete();

    // ── Delegates (wire up to Blueprint cinematic/VFX nodes) ──────────────────

    /** Fired when Soren HP crosses the scripted-loss threshold */
    DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnScriptedLossTriggered);
    UPROPERTY(BlueprintAssignable, Category="Dawn|Soren")
    FOnScriptedLossTriggered OnScriptedLossTriggered;

    /** Fired when the finishing move animation should play */
    DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnFinishingMoveStarted);
    UPROPERTY(BlueprintAssignable, Category="Dawn|Soren")
    FOnFinishingMoveStarted OnFinishingMoveStarted;

    /** Fired when the dawn resolves the fight — trigger Grace cutscene from here */
    DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnFightResolved);
    UPROPERTY(BlueprintAssignable, Category="Dawn|Soren")
    FOnFightResolved OnFightResolved;

    /** Fired when Soren begins a melee strike — play anim, apply damage at keyframe */
    DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnSorenStrike);
    UPROPERTY(BlueprintAssignable, Category="Dawn|Soren")
    FOnSorenStrike OnSorenStrike;

    /** Fired when Soren uses his Angel's Wrath area burst — play VFX, apply damage */
    DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnSorenWrath);
    UPROPERTY(BlueprintAssignable, Category="Dawn|Soren")
    FOnSorenWrath OnSorenWrath;

    // ── Attack helpers called from Blueprint at animation keyframes ───────────
    UFUNCTION(BlueprintCallable, Category="Dawn|Soren")
    void ApplyStrikeDamageToPlayer();

    UFUNCTION(BlueprintCallable, Category="Dawn|Soren")
    void ApplyWrathDamageToPlayer();

protected:
    virtual void BeginPlay() override;

    /**
     * Overrides damage intake:
     * - Ignores damage when Phase != Engaged (no damage during cinematics or after loss)
     * - Checks ScriptedLossThreshold and fires the loss sequence when crossed
     */
    virtual void ApplyDamage(float Amount, AActor* DamageCauser, const FString& DamageCause) override;

    /**
     * Soren never actually dies from HP loss — the scripted loss fires first.
     * This override is a safety net in case HP reaches zero without the threshold
     * triggering (shouldn't happen, but guards against edge cases).
     */
    virtual void OnDeath_Implementation(AActor* DamageCauser, const FString& Cause) override;

    UFUNCTION()
    void HandleClipEvent(FName ClipName, FName EventName);

    UFUNCTION()
    void HandleClipFinished(FName ClipName);

private:
    bool bLossTriggered = false;

    void TriggerScriptedLoss();
    void BeginFinishingMove();
    void ResolveWithDawn();

    AActor* FindPlayer() const;
};
