#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "DBDStoryDirector.generated.h"

class ACameraActor;
class APlayerController;

/**
 * UDBDStoryDirector
 * The shared plumbing every STORY.md cutscene beat needs: cut the camera to a focus
 * actor, take input from the player, hold, then hand both back. Scene actors (e.g.
 * ADBDSorenWatchScene) call into this instead of each re-implementing camera/input
 * handling. Fired-once bookkeeping lives on UDBDGameInstance (UDBDStoryDirector::TryFireBeat)
 * so a beat never replays within a playthrough, including across a level transition.
 */
UCLASS()
class DAWNBEYONDDEATH_API UDBDStoryDirector : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	/** True once, and only once, for a given BeatId within this playthrough. Call before starting a scene. */
	UFUNCTION(BlueprintCallable, Category = "Dawn|Story")
	bool TryFireBeat(FName BeatId);

	/**
	 * Cuts away from the player to Focus, holds for HoldSeconds, then calls ReturnToPlayer
	 * automatically. Disables the player's input for the duration. Framing is a fixed
	 * establishing-shot offset from the player toward Focus - good enough for "a figure in
	 * the distance", not a general-purpose cinematic camera.
	 */
	UFUNCTION(BlueprintCallable, Category = "Dawn|Story")
	void CutTo(AActor* Focus, float HoldSeconds, float BlendSeconds = 0.5f);

	/** Restore the player's camera and input early. CutTo also calls this itself once HoldSeconds elapses. */
	UFUNCTION(BlueprintCallable, Category = "Dawn|Story")
	void ReturnToPlayer();

	UFUNCTION(BlueprintPure, Category = "Dawn|Story")
	bool IsInCutscene() const { return CutsceneCam != nullptr; }

	/** Freezes/unfreezes every AEnemyCharacterBase currently loaded - WORLDS.md: "Lurkers freeze while Soren is visible." */
	UFUNCTION(BlueprintCallable, Category = "Dawn|Story")
	void SetEnemiesFrozen(bool bFrozen);

private:
	UPROPERTY(Transient)
	TObjectPtr<ACameraActor> CutsceneCam;

	TWeakObjectPtr<APlayerController> LockedController;
	FTimerHandle ReturnTimer;
};
