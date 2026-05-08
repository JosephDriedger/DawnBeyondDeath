#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/EchoComponent.h"
#include "EchoActor.generated.h"

class USkeletalMeshComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPlayerNearEcho, float, Distance);

/**
 * AEchoActor
 * A ghostly apparition of Auren at the moment of a past death.
 * Memory made visible. Cannot be destroyed — only redirected or left behind.
 *
 * Set the translucent desaturated material on the GhostMesh in a Blueprint subclass.
 * Bind OnPlayerApproached in Blueprint for story hooks and path-blocking logic.
 */
UCLASS()
class DAWNBEYONDDEATH_API AEchoActor : public AActor
{
	GENERATED_BODY()

public:
	AEchoActor();

	// ── Echo Data ─────────────────────────────────────────────────────────────
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dawn|Echo")
	FEchoRecord SourceRecord;

	// ── Events ────────────────────────────────────────────────────────────────
	/** Fires once when Auren enters the proximity radius. Use for story hooks. */
	UPROPERTY(BlueprintAssignable, Category="Dawn|Echo")
	FOnPlayerNearEcho OnPlayerApproached;

	/** Fires once when Auren leaves the proximity radius after having been inside. */
	UPROPERTY(BlueprintAssignable, Category="Dawn|Echo")
	FOnPlayerNearEcho OnPlayerLeft;

	// ── Config ────────────────────────────────────────────────────────────────
	/** Distance at which proximity events fire. 0 disables detection. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dawn|Echo")
	float ProximityRadius = 300.0f;

	/** How long before this Echo dissolves. 0 = persistent for the session. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dawn|Echo")
	float LifespanSeconds = 0.0f;

	// ── Components ────────────────────────────────────────────────────────────
	/** Assign the Auren skeletal mesh and translucent ghost material in Blueprint. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dawn|Echo")
	TObjectPtr<USkeletalMeshComponent> GhostMesh;

	// ── Playback ──────────────────────────────────────────────────────────────
	/** Movement frames from the ring buffer, normalized to start at t=0. Loops on playback. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dawn|Echo")
	TArray<FEchoFrame> PlaybackFrames;

	/** Playback speed multiplier. 1.0 = real time. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dawn|Echo")
	float PlaybackSpeed = 1.0f;

	// ── API ───────────────────────────────────────────────────────────────────
	/**
	 * Called by EchoComponent immediately after spawn.
	 * Positions the actor, stores the record, and loads movement frames.
	 * Frames are normalized to start at t=0 and will loop on playback.
	 */
	UFUNCTION(BlueprintCallable, Category="Dawn|Echo")
	void Initialize(const FEchoRecord& Record, const TArray<FEchoFrame>& Frames);

	/** Echoes absorb all damage — they are memory, not matter. */
	virtual float TakeDamage(float DamageAmount, const FDamageEvent& DamageEvent,
		AController* EventInstigator, AActor* DamageCauser) override;

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

private:
	float ElapsedSeconds = 0.0f;
	bool bPlayerInProximity = false;

	void CheckPlayerProximity();
};
