#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "DBDGameInstance.generated.h"

/**
 * UDBDGameInstance
 * World state that must survive level transitions.
 *
 * Set as the project Game Instance class in Project Settings → Maps & Modes.
 *
 * Usage pattern:
 *   Before transition: call SaveSnapshot(DeathCount, RepentanceNorm, GraceNorm).
 *   After load:        DBDGameMode (or Auren's BeginPlay) calls GetSnapshot()
 *                      and applies the values to RepentanceComponent / GraceComponent.
 *
 * Shrine tracking uses a unique FName set on each BP_Shrine's ShrineId property.
 * On first interaction the shrine calls RegisterShrineTouched — on the next level
 * load WasShrineAlreadyTouched returns true, so the shrine can start in the
 * activated (lit) state.
 */
UCLASS()
class DAWNBEYONDDEATH_API UDBDGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	UDBDGameInstance();

	// ── Persisted state ───────────────────────────────────────────────────────
	/** Cumulative deaths across the entire session */
	UPROPERTY(BlueprintReadWrite, Category="Dawn|Persistence")
	int32 TotalDeathCount = 0;

	/** Repentance (0–1) carried across level transitions */
	UPROPERTY(BlueprintReadWrite, Category="Dawn|Persistence")
	float RepentanceNormalized = 0.0f;

	/** Grace (0–1) carried across level transitions */
	UPROPERTY(BlueprintReadWrite, Category="Dawn|Persistence")
	float GraceNormalized = 0.0f;

	// ── Shrine tracking ───────────────────────────────────────────────────────
	/**
	 * Record that a shrine has been activated. Called by AShrineActor on first touch.
	 * ShrineId is the unique FName authored on BP_Shrine in the Details panel.
	 * No-ops on NAME_None so untagged shrines don't pollute the set.
	 */
	UFUNCTION(BlueprintCallable, Category="Dawn|Persistence")
	void RegisterShrineTouched(FName ShrineId);

	/** Returns true if this shrine was already activated in a previous level. */
	UFUNCTION(BlueprintPure, Category="Dawn|Persistence")
	bool WasShrineAlreadyTouched(FName ShrineId) const;

	/** Wipe shrine history — used when restarting from a new-game checkpoint. */
	UFUNCTION(BlueprintCallable, Category="Dawn|Persistence")
	void ClearShrineProgress();

	// ── Story beats ───────────────────────────────────────────────────────────
	/**
	 * Record that a one-shot story beat has played (e.g. "Ash.SorenWatches").
	 * Used by UDBDStoryDirector so a cutscene never replays within a playthrough,
	 * including after a level transition.
	 */
	UFUNCTION(BlueprintCallable, Category="Dawn|Persistence")
	void RegisterStoryBeatFired(FName BeatId);

	UFUNCTION(BlueprintPure, Category="Dawn|Persistence")
	bool HasStoryBeatFired(FName BeatId) const;

	// ── Snapshot API ──────────────────────────────────────────────────────────
	/**
	 * Snapshot Auren's state before a level transition.
	 * RepentanceNorm and GraceNorm should be normalised (0–1).
	 */
	UFUNCTION(BlueprintCallable, Category="Dawn|Persistence")
	void SaveSnapshot(int32 DeathCount, float InRepentanceNormalized, float InGraceNormalized);

	/**
	 * Read the last snapshot. Apply the out-values to the appropriate components
	 * after a level has finished loading.
	 */
	UFUNCTION(BlueprintPure, Category="Dawn|Persistence")
	void GetSnapshot(int32& OutDeathCount, float& OutRepentanceNormalized, float& OutGraceNormalized) const;

	/** True once SaveSnapshot has been called — prevents applying uninitialised state on first load. */
	UFUNCTION(BlueprintPure, Category="Dawn|Persistence")
	bool HasSnapshot() const { return bHasSnapshot; }

	// ── New game ──────────────────────────────────────────────────────────────
	/** Full reset — call when starting a new playthrough. */
	UFUNCTION(BlueprintCallable, Category="Dawn|Persistence")
	void ResetForNewGame();

protected:
	virtual void Init() override;

private:
	TSet<FName> TouchedShrineIds;
	TSet<FName> FiredStoryBeats;
	bool bHasSnapshot = false;
};
