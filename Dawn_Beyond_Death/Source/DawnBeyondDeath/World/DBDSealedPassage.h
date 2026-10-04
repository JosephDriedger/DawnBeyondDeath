#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DBDSealedPassage.generated.h"

class UStaticMeshComponent;

/**
 * ADBDSealedPassage
 * Stones sealing an arch on the way (the Colonnade's north wall in Ashen Rise, WORLDS.md 1.3 D). They open on their own -
 * "No mechanism. No reason. It simply opens." (STORY.md Scene 4) - when Auren first dies in the region, or when he walks
 * up to them, whichever comes first, so the road is never shut to a player who never dies. They grind down into the
 * ground with a rumble; the opening is a story beat, so they stay open after a Continue.
 * Spawned by ADBDRegionActor from FDBDRegionDef::Seals.
 */
UCLASS(NotPlaceable)
class DAWNBEYONDDEATH_API ADBDSealedPassage : public AActor
{
	GENERATED_BODY()

public:
	ADBDSealedPassage();

	/** Story beat recorded when it opens; Radius (cm) at which Auren's approach opens it; Extent = half size of the stones (cm). */
	void Configure(FName InOpenedBeat, float InOpenRadius, const FVector& InExtent);

	/** The region's dark stone, so the seal matches the wall it closes. */
	void SetStoneMaterial(UMaterialInterface* Material);

	virtual void Tick(float DeltaSeconds) override;

protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UStaticMeshComponent> Stones;

	FName OpenedBeat;
	float OpenRadius = 2500.0f;
	FVector Extent = FVector(760.0f, 180.0f, 560.0f);

	int32 DeathsAtStart = 0;
	float Sinking = -1.0f;        // seconds into the opening, or -1 while sealed
	FVector ClosedAt = FVector::ZeroVector;

	/** How long the stones take to grind down. */
	static constexpr float SinkSeconds = 3.5f;

	void Open(const TCHAR* Why);
};
