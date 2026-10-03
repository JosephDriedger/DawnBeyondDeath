#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DBDSorenAppearScene.generated.h"

class USphereComponent;
class ASorenCharacter;

/**
 * ADBDSorenAppearScene
 * STORY.md's "Soren appears once per region" pattern (WORLDS.md): spawns Soren standing
 * still at a landmark (idling in his "Watch" pose by default - see ASorenCharacter::BeginPlay).
 * When Auren first crosses the trigger radius: freezes nearby enemies, cuts the camera to
 * Soren, optionally speaks a line (LineId, e.g. Veil.Soren.01 - canon), holds, then has him
 * turn and step/walk off before vanishing.
 *
 * Silent for Ashen Rise's Scene 3 (LineId = NAME_None - the absence is the point,
 * DIALOGUE.md §1); speaks for Veilwood's Scene 9 and beyond.
 */
UCLASS()
class DAWNBEYONDDEATH_API ADBDSorenAppearScene : public AActor
{
	GENERATED_BODY()

public:
	ADBDSorenAppearScene();

	/** Passed to UDBDStoryDirector::TryFireBeat - fires once per playthrough. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dawn|Story")
	FName BeatId = TEXT("Ash.SorenWatches");

	/** If set, Soren speaks this UDBDDialogueSubsystem line partway through the hold. NAME_None = silent. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dawn|Story")
	FName LineId = NAME_None;

	/** Further lines spoken one after another (LineId, then each of these) - STORY.md Scene 14's four-line revelation. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dawn|Story")
	TArray<FName> ExtraLineIds;

	/** Seconds between each line in LineId + ExtraLineIds. HoldSeconds must cover the full sequence. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dawn|Story")
	float LineIntervalSeconds = 4.5f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dawn|Story")
	float TriggerRadius = 1500.0f;

	/** How long Soren just stands there, watched, before he turns to leave. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dawn|Story")
	float StandSeconds = 1.5f;

	/** Total camera-cut duration - must be long enough to also see him start walking away. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dawn|Story")
	float HoldSeconds = 4.0f;

	/** Distance Soren walks before vanishing: away from Auren, along the clearest way (never into a wall). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dawn|Story")
	float WalkAwayDistance = 1200.0f;

	/**
	 * Where Soren actually stands - not necessarily the trigger volume (Auren sights him from
	 * a distance in Ashen Rise, per STORY.md Scene 3 / WORLDS.md). Zero vector = spawn at this
	 * actor's own location, for a hand-placed, co-located fallback.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dawn|Story")
	FVector SorenSpawnLocation = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dawn|Story")
	FRotator SorenSpawnRotation = FRotator::ZeroRotator;

	/**
	 * STORY.md Scene 18: instead of turning and walking off after the line sequence, Soren stays
	 * and ASorenCharacter::BeginBossFight() is called - the camera and input return to the player
	 * with Soren standing there, Engaged. Soren is never destroyed in this mode.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dawn|Story")
	bool bBeginBossFightAfterLines = false;

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

private:
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USphereComponent> Trigger;

	UPROPERTY(Transient)
	TObjectPtr<ASorenCharacter> Soren;

	bool bFired = false;
	bool bWalking = false;
	FVector WalkTarget = FVector::ZeroVector;
	/** Seconds he has been walking without getting anywhere; past a moment he simply fades. */
	float StuckSeconds = 0.0f;

	FTimerHandle WalkTimer;
	FTimerHandle SpeakTimer;
	FTimerHandle VanishTimer;

	TArray<FName> LineSequence;
	int32 LineSeqIndex = 0;

	void CheckInside();

	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* Comp, AActor* Other, UPrimitiveComponent* OtherComp,
	                     int32 OtherBodyIndex, bool bFromSweep, const FHitResult& Sweep);

	void SpeakNextLine();
	void BeginWalkAway();
	/** Away from Auren, turned as little as needed to find open ground for the whole walk. */
	FVector ChooseWalkAwayDirection() const;
	void VanishSoren();
	void BeginCombat();
};
