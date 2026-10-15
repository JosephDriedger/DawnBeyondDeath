#pragma once

#include "CoreMinimal.h"
#include "Abilities/DBDAbilityTypes.h"
#include "Engine/GameInstance.h"
#include "DBDGameInstance.generated.h"

DECLARE_MULTICAST_DELEGATE_OneParam(FDBDOnAbilityUnlocked, EDBDAbility /*Ability*/);
DECLARE_MULTICAST_DELEGATE_OneParam(FDBDOnStoryBeatFired, FName /*BeatId*/);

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

	/** Broadcast the first time each beat fires (a gate that waits on one opens). */
	FDBDOnStoryBeatFired OnStoryBeatFired;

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

	// ── Disk save/load (UDBDSaveGame) ────────────────────────────────────────
	/**
	 * Writes the current run to disk (one slot - this is a single-playthrough game, not multiple
	 * save files). Reads live Repentance/Grace/DeathCount from the current player pawn if one
	 * exists, so it's safe to call mid-region, not just at a level transition.
	 * Call at natural checkpoints: a shrine touch (see AShrineActor), or leaving via the pause menu.
	 */
	UFUNCTION(BlueprintCallable, Category="Dawn|Persistence")
	void WriteSaveGame();

	/** True if a save file exists on disk. */
	UFUNCTION(BlueprintPure, Category="Dawn|Persistence")
	bool HasSaveGame() const;

	/**
	 * Loads the save file's state into this GameInstance and opens its level. Sets
	 * bShouldResumeAtLastShrine so ADBDRegionActor::StartRegion can spawn Auren at the saved
	 * shrine instead of the region's usual entrance. Returns false if there is no save.
	 */
	UFUNCTION(BlueprintCallable, Category="Dawn|Persistence")
	bool LoadSaveGameAndTravel();

	/** The last shrine touched this playthrough (NAME_None if none yet). Written by RegisterShrineTouched. */
	UPROPERTY(BlueprintReadOnly, Category="Dawn|Persistence")
	FName LastShrineId = NAME_None;

	/**
	 * True for exactly one region load right after LoadSaveGameAndTravel - consumed by
	 * ADBDRegionActor::StartRegion, which clears it whether or not a matching shrine was found.
	 * Left false for ordinary in-session region-to-region travel through a gate, so that never
	 * gets redirected to an old shrine.
	 */
	UPROPERTY(BlueprintReadWrite, Category="Dawn|Persistence")
	bool bShouldResumeAtLastShrine = false;

	/**
	 * Auren's Light as he went through a gate (normalised), for the next region to start from - walking through a door
	 * used to put him back to 40 % whatever he had. Consumed (reset to -1) by UDawnLightComponent::BeginPlay.
	 */
	float LightThroughGate = -1.0f;

	// ── Abilities (FINALE.md §2) ─────────────────────────────────────────────
	UFUNCTION(BlueprintPure, Category="Dawn|Abilities")
	bool HasAbility(EDBDAbility Ability) const;

	/**
	 * Unlocks an ability for the rest of the run. bAnnounce broadcasts OnAbilityUnlocked so the
	 * HUD names it and its controls; the region safety net (ADBDRegionActor) unlocks silently and announces
	 * a few seconds later, once the HUD is listening.
	 */
	UFUNCTION(BlueprintCallable, Category="Dawn|Abilities")
	void UnlockAbility(EDBDAbility Ability, bool bAnnounce = true);

	/** Names an ability Auren already has, with its controls (the chime and OnAbilityUnlocked). */
	void AnnounceAbility(EDBDAbility Ability);

	FDBDOnAbilityUnlocked OnAbilityUnlocked;

	// ── Mercy (FINALE.md §5) - decides the ending and strengthens Auren ─────────
	UFUNCTION(BlueprintCallable, Category="Dawn|Mercy")
	void RegisterCorruptPurified() { ++PurifiedCount; }

	UFUNCTION(BlueprintCallable, Category="Dawn|Mercy")
	void RegisterCorruptDestroyed() { ++DestroyedCount; }

	UFUNCTION(BlueprintPure, Category="Dawn|Mercy")
	int32 GetPurifiedCount() const { return PurifiedCount; }

	UFUNCTION(BlueprintPure, Category="Dawn|Mercy")
	int32 GetDestroyedCount() const { return DestroyedCount; }
	int32 GetTouchedShrineCount() const { return TouchedShrineIds.Num(); }

	/**
	 * True if this run ends in Purification: more Corrupts purified than destroyed - or none destroyed at all, so a
	 * player who never met a Corrupt, or never harmed one, is not punished with the loss ending.
	 */
	UFUNCTION(BlueprintPure, Category="Dawn|Mercy")
	bool IsMercifulRun() const { return PurifiedCount > DestroyedCount || DestroyedCount == 0; }

	/** Damage multiplier for Pulse and Beam: +5% per purified Corrupt, up to +50%. */
	UFUNCTION(BlueprintPure, Category="Dawn|Mercy")
	float GetMercyMultiplier() const { return 1.0f + 0.05f * FMath::Min(PurifiedCount, 10); }

protected:
	virtual void Init() override;

private:
	TSet<FName> TouchedShrineIds;
	TSet<FName> FiredStoryBeats;
	bool bHasSnapshot = false;

	/** Bit per EDBDAbility. A new run starts with Pulse only. */
	int32 UnlockedAbilityMask = 1 << int32(EDBDAbility::Pulse);
	int32 PurifiedCount = 0;
	int32 DestroyedCount = 0;
};
