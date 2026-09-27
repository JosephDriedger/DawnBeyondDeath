#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DBDSorenWatchScene.generated.h"

class USphereComponent;
class ASorenCharacter;

/**
 * ADBDSorenWatchScene
 * STORY.md Scene 3 / DIALOGUE.md §1 - "Soren Watches". Spawns Soren standing still at a
 * ridge landmark (idling in his "Watch" pose by default - see ASorenCharacter::BeginPlay).
 * When Auren first crosses the trigger radius: freezes nearby enemies, cuts the camera to
 * Soren, holds, then has him turn and walk off into the dark before vanishing. He says
 * nothing here - the absence is the point (DIALOGUE.md §1).
 */
UCLASS()
class DAWNBEYONDDEATH_API ADBDSorenWatchScene : public AActor
{
	GENERATED_BODY()

public:
	ADBDSorenWatchScene();

	/** Passed to UDBDStoryDirector::TryFireBeat - fires once per playthrough. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dawn|Story")
	FName BeatId = TEXT("Ash.SorenWatches");

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dawn|Story")
	float TriggerRadius = 1500.0f;

	/** How long Soren just stands there, watched, before he turns to leave. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dawn|Story")
	float StandSeconds = 1.5f;

	/** Total camera-cut duration - must be long enough to also see him start walking away. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dawn|Story")
	float HoldSeconds = 4.0f;

	/** Distance Soren walks (along his own forward vector at spawn) before vanishing. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dawn|Story")
	float WalkAwayDistance = 1200.0f;

	/**
	 * Where Soren actually stands - the ridge, not the trigger volume (Auren sights him from
	 * a distance, per STORY.md Scene 3 / WORLDS.md). Zero vector = spawn at this actor's own
	 * location, for a hand-placed, co-located fallback.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dawn|Story")
	FVector SorenSpawnLocation = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dawn|Story")
	FRotator SorenSpawnRotation = FRotator::ZeroRotator;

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

	FTimerHandle WalkTimer;
	FTimerHandle VanishTimer;

	void CheckInside();

	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* Comp, AActor* Other, UPrimitiveComponent* OtherComp,
	                     int32 OtherBodyIndex, bool bFromSweep, const FHitResult& Sweep);

	void BeginWalkAway();
	void VanishSoren();
};
