#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DBDMemoryEchoScene.generated.h"

class USphereComponent;
class ASorenCharacter;

/**
 * ADBDMemoryEchoScene
 * A pre-game memory made visible (STORY.md Scene 8 / Scene 13's three Cathedral Echoes): two
 * translucent ghost figures - Auren and Soren, as they were, together - walk a short authored
 * path and are gone. Silent: no subtitles (DIALOGUE.md 3.2), no camera cut, no input lock - it
 * plays out in the middle of ordinary play and Auren has no visible reaction (STORY.md Scene 8:
 * "he simply continues").
 *
 * The Auren ghost reuses /Game/Characters/Echo/BP_EchoActor, the same translucent-desaturated
 * figure every death Echo already uses (UEchoComponent spawns the same class) - its ghost mesh
 * and material are already configured there, and Initialize() is deliberately never called on it
 * so its own frame-playback Tick stays inert; this scene drives its position directly instead.
 * The Soren ghost reuses the real /Game/Characters/Soren/BP_Soren class (as ADBDSorenAppearScene
 * does elsewhere), left in ASorenCharacter's default Cinematic phase (so it never attacks - see
 * ASorenCharacter::ApplyStrikeDamageToPlayer/ApplyWrathDamageToPlayer), collision disabled, with
 * the same ghost material (/Game/Characters/Echo/MI_EchoGhost) applied over its mesh at runtime,
 * since there is no dedicated "ghost Soren" asset.
 */
UCLASS()
class DAWNBEYONDDEATH_API ADBDMemoryEchoScene : public AActor
{
	GENERATED_BODY()

public:
	ADBDMemoryEchoScene();

	/** Passed to UDBDStoryDirector::TryFireBeat - fires once per playthrough. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dawn|Story")
	FName BeatId;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dawn|Story")
	float TriggerRadius = 800.0f;

	/** Where both ghosts start. Auren walks this line; Soren walks alongside, offset to one side. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dawn|Story")
	FVector StartLocation = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dawn|Story")
	FVector EndLocation = FVector::ZeroVector;

	/** Sideways offset of the Soren ghost from Auren's line of travel - companions, side by side. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dawn|Story")
	float SorenSideOffset = 120.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dawn|Story")
	float WalkSeconds = 6.0f;

	/** How long the pair linger, still, at EndLocation before the memory ends and they're gone. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dawn|Story")
	float LingerSeconds = 1.5f;

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

private:
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USphereComponent> Trigger;

	UPROPERTY(Transient)
	TObjectPtr<AActor> AurenGhost;

	UPROPERTY(Transient)
	TObjectPtr<ASorenCharacter> SorenGhost;

	bool bFired = false;
	bool bPlaying = false;
	float PlaybackSeconds = 0.0f;

	FTimerHandle EndTimer;

	void CheckInside();

	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* Comp, AActor* Other, UPrimitiveComponent* OtherComp,
	                     int32 OtherBodyIndex, bool bFromSweep, const FHitResult& Sweep);

	void EndScene();
};
