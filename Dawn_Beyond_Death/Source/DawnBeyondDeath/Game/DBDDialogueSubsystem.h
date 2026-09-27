#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Tickable.h"
#include "DBDDialogueSubsystem.generated.h"

/** One line from DIALOGUE.md. Compiled into UDBDDialogueSubsystem::PopulateLines - no DataTable asset needed. */
USTRUCT(BlueprintType)
struct FDBDDialogueLine
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly) FName Id;
	UPROPERTY(BlueprintReadOnly) FText Text;

	/** Higher fires over a lower-priority line still holding the subtitle band. */
	UPROPERTY(BlueprintReadOnly) int32 Priority = 0;

	/** Never plays a second time (per GameInstance / playthrough). */
	UPROPERTY(BlueprintReadOnly) bool bOnce = false;

	/** True = a fading world-space caption at an actor's location (DIALOGUE.md 2.3), not the Soren subtitle band. */
	UPROPERTY(BlueprintReadOnly) bool bCaption = false;

	/** Repentance gate, normalised 0-1. -1 = ungated. */
	UPROPERTY(BlueprintReadOnly) float MinRepentance = -1.0f;
	UPROPERTY(BlueprintReadOnly) float MaxRepentance = -1.0f;
};

DECLARE_MULTICAST_DELEGATE_OneParam(FDBDOnSubtitleChanged, const FText& /*Text*/);
DECLARE_MULTICAST_DELEGATE_TwoParams(FDBDOnCaptionChanged, const FText& /*Text*/, AActor* /*AtActor*/);
DECLARE_MULTICAST_DELEGATE_TwoParams(FDBDOnDeathLine, const FText& /*Line*/, bool /*bFullBeat*/);

/**
 * UDBDDialogueSubsystem
 * Owns every Soren subtitle, purification caption and death-cause line in DIALOGUE.md, and the pacing /
 * priority / once-only / repentance-gate rules that govern them. ADBDHUD listens to the delegates below
 * and does the actual presentation (lower-third band, floating caption, death screen).
 *
 * Auren never has a line (DIALOGUE.md 0.1) - there is no API here for him to speak.
 */
UCLASS()
class DAWNBEYONDDEATH_API UDBDDialogueSubsystem : public UGameInstanceSubsystem, public FTickableGameObject
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	// ── FTickableGameObject ──────────────────────────────────────────────────
	virtual void Tick(float DeltaTime) override;
	virtual bool IsTickable() const override;
	virtual bool IsTickableWhenPaused() const override { return true; }
	virtual TStatId GetStatId() const override;
	virtual UWorld* GetTickableGameObjectWorld() const override;

	/**
	 * Try to fire a line by Id (e.g. "Veil.Soren.04"). RepentanceNormalized (0-1) checks the line's
	 * gate; pass -1 if the caller doesn't have it to hand. AtActor is required for caption lines
	 * (the caption anchors to that actor's world location) and ignored otherwise. bIgnoreCombatState
	 * skips the "never during combat" check (DIALOGUE.md 0.2) - only for scripted cutscene lines
	 * (e.g. UDBDStoryDirector already has the camera and input locked), never ambient ones.
	 * Returns true if the line played.
	 */
	UFUNCTION(BlueprintCallable, Category = "Dawn|Dialogue")
	bool TriggerLine(FName Id, float RepentanceNormalized = -1.0f, AActor* AtActor = nullptr, bool bIgnoreCombatState = false);

	/** The death-screen line for a death-cause string (DIALOGUE.md 5.1) - loose substring match, see .cpp. */
	UFUNCTION(BlueprintPure, Category = "Dawn|Dialogue")
	FText GetDeathLine(const FString& Cause) const;

	/** Fires the death screen for Cause. bFullBeat (deaths 1-3, DIALOGUE.md 5.3) is DeathCount <= 3. */
	UFUNCTION(BlueprintCallable, Category = "Dawn|Dialogue")
	void PlayDeathScreen(const FString& Cause, int32 DeathCount);

	/**
	 * Call whenever Auren deals or takes a hit (Pulse/Beam fired, damage received ...).
	 * Ambient Soren lines are suppressed for HoldSeconds after the most recent call
	 * (DIALOGUE.md 0.2: "Lines never appear while Auren is in combat"). Death lines ignore this.
	 */
	UFUNCTION(BlueprintCallable, Category = "Dawn|Dialogue")
	void NotifyCombatEvent(float HoldSeconds = 4.0f) { CombatTimeRemaining = FMath::Max(CombatTimeRemaining, HoldSeconds); }

	FDBDOnSubtitleChanged OnSubtitleChanged;
	FDBDOnCaptionChanged OnCaptionChanged;
	FDBDOnDeathLine OnDeathLine;

private:
	void PopulateLines();
	static float HoldSeconds(const FText& Text);

	TMap<FName, FDBDDialogueLine> Lines;
	TSet<FName> FiredOnce;

	float SubtitleTimeRemaining = 0.0f;
	int32 CurrentSubtitlePriority = -1;

	float CaptionTimeRemaining = 0.0f;

	float CombatTimeRemaining = 0.0f;
};
