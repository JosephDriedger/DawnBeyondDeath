#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Game/DBDCutscene.h"
#include "DBDFinale.generated.h"

class ASorenCharacter;
class ADBDCutscenePlayer;

/**
 * ADBDFinaleDirector
 * Everything that happens around the Soren fight that isn't fighting (FINALE.md §1, §4-6):
 *
 *   Soren breaks after phase 1  ->  his line, then MEMORY 1  The Vigil Before   ->  phase 2
 *   Soren breaks after phase 2  ->  his line, then MEMORY 2  The Shield         ->  phase 3
 *   Soren is defeated           ->  his line, then MEMORY 3  The Refusal
 *                                ->  the last exchange, then the ending:
 *                                    Purification if Auren purified more Corrupts than he destroyed,
 *                                    otherwise Elimination (UDBDGameInstance::IsMercifulRun)
 *                                ->  the end card, then the Main Menu.
 *
 * The memories are played on a stage built high above the Dawn Terrace, out of sight of the fight,
 * with translucent figures like the Echoes. All of it is authored here in C++ (FDBDCutsceneDef).
 * Spawned by ADBDSorenAppearScene when the fight begins.
 */
UCLASS(NotPlaceable)
class DAWNBEYONDDEATH_API ADBDFinaleDirector : public AActor
{
	GENERATED_BODY()

public:
	ADBDFinaleDirector();

	void Begin(ASorenCharacter* InSoren);

	/** Test harness: "memory1".."memory3" play that memory on its own; "pure" / "elim" play that ending now. */
	void PlayForTest(const FString& Which);

	/** The act on screen (None when no cutscene is playing). */
	FName GetCurrentAct() const;

protected:
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	UFUNCTION()
	void HandlePhaseBroken(int32 NextPhase);

	UFUNCTION()
	void HandleDefeated();

	void Play(const FDBDCutsceneDef& Def, TFunction<void()> OnDone);
	void ShowEndCard(bool bPurification);
	void ReturnToMenu();

	// ── Authoring ────────────────────────────────────────────────────────────
	FVector SorenFeet() const;
	FVector MemoryOrigin() const;
	/** The stage yaw for Soren and Auren: toward Auren, turned until Auren's mark MarkDistance ahead is on Soren's level
	 *  (the arena has a raised floor; shots are authored for level ground). */
	float StageYawTowardAuren(float MarkDistance) const;

	FDBDCutActDef BreakAct(int32 Number) const;
	FDBDCutActDef VigilAct() const;
	FDBDCutActDef ShieldAct() const;
	FDBDCutActDef RefusalAct() const;
	FDBDCutActDef LastExchangeAct(bool bPurification) const;
	FDBDCutActDef DawnAct(bool bPurification) const;
	FDBDCutsceneDef EndingDef(bool bPurification, bool bWithRefusal) const;

	TWeakObjectPtr<ASorenCharacter> Soren;
	TWeakObjectPtr<ADBDCutscenePlayer> Player;
	TFunction<void()> PendingDone;
	FVector ArenaCenter = FVector::ZeroVector;
	bool bEndingStarted = false;
	FTimerHandle MenuTimer;
};
