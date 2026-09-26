#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Async/Future.h"
#include "World/DBDRegionDef.h"
#include "DBDRegionActor.generated.h"

class UProceduralMeshComponent;
class UExponentialHeightFogComponent;
class UDirectionalLightComponent;
class USkyLightComponent;
class UStaticMeshComponent;
class UInstancedStaticMeshComponent;
class UPostProcessComponent;
class UMaterialInterface;
class UMaterialParameterCollection;
class UMaterialInstanceDynamic;

/**
 * ADBDRegionActor
 * Builds and streams one region of the game world (WORLDS.md).  Drop it in an otherwise empty level; it
 *   - generates the terrain and every landmark in 128 m chunks around the player (on worker threads),
 *   - keeps a low-detail horizon mesh and the always-visible beacon,
 *   - dresses the sky, fog, light and drifting ash/spore particles for the region,
 *   - spawns shrines, Lurker nests, Corrupt scenes and the exit gate as chunks stream in,
 *   - moves Auren to the region's start and sets the region's Light pacing.
 * Same seed, same world.
 */
UCLASS()
class DAWNBEYONDDEATH_API ADBDRegionActor : public AActor
{
	GENERATED_BODY()

public:
	ADBDRegionActor();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dawn|Region")
	EDBDRegion Region = EDBDRegion::AshenRise;

	/** Chunks (128 m) loaded around the player in every direction */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dawn|Region", meta=(ClampMin=2, ClampMax=12))
	int32 LoadRadiusChunks = 6;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dawn|Region")
	bool bMovePlayerToStart = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dawn|Region")
	bool bSpawnEncounters = true;

	/** Override the start (cm, XY); zero uses the region's own start */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dawn|Region")
	FVector2D StartOverride = FVector2D::ZeroVector;

	/** Chunk builds allowed to run at the same time on worker threads */
	UPROPERTY(EditAnywhere, Category="Dawn|Region")
	int32 MaxChunksInFlight = 6;

	virtual void Tick(float DeltaSeconds) override;

	/** Ground height at a world XY (cm) */
	UFUNCTION(BlueprintPure, Category="Dawn|Region")
	float GetGroundHeight(float X, float Y) const;

	UFUNCTION(BlueprintPure, Category="Dawn|Region")
	int32 GetLoadedChunkCount() const { return Loaded.Num(); }

	const FDBDRegionDef* GetDefinition() const { return Def.Get(); }

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	struct FChunkResult
	{
		FIntPoint Coord;
		FDBDMeshBuilder Builder;
	};

	struct FLoadedChunk
	{
		TObjectPtr<UProceduralMeshComponent> Mesh = nullptr;
		TArray<TWeakObjectPtr<AActor>> Spawned;
		float PendingSpawnTimer = -1.0f;
	};

	struct FPendingChunk
	{
		FIntPoint Coord;
		TFuture<TSharedPtr<FChunkResult>> Future;
	};

	TSharedPtr<FDBDRegionDef> Def;
	TMap<FIntPoint, FLoadedChunk> Loaded;
	TArray<FPendingChunk> Pending;
	TSet<FIntPoint> Queued;

	UPROPERTY(Transient)
	TArray<TObjectPtr<UMaterialInterface>> Materials;

	UPROPERTY(Transient)
	TObjectPtr<USceneComponent> Root;

	UPROPERTY(Transient)
	TObjectPtr<UProceduralMeshComponent> FarTerrain;

	UPROPERTY(Transient)
	TObjectPtr<UProceduralMeshComponent> Beacon;

	UPROPERTY(Transient)
	TObjectPtr<UExponentialHeightFogComponent> Fog;

	UPROPERTY(Transient)
	TObjectPtr<UDirectionalLightComponent> Sun;

	UPROPERTY(Transient)
	TObjectPtr<UDirectionalLightComponent> Fill;

	UPROPERTY(Transient)
	TObjectPtr<USkyLightComponent> SkyLight;

	UPROPERTY(Transient)
	TObjectPtr<UStaticMeshComponent> SkyDome;

	UPROPERTY(Transient)
	TObjectPtr<UInstancedStaticMeshComponent> Particles;

	UPROPERTY(Transient)
	TObjectPtr<UPostProcessComponent> PostProcess;

	UPROPERTY(Transient)
	TObjectPtr<UMaterialInstanceDynamic> SkyMID;

	UPROPERTY(Transient)
	TObjectPtr<UMaterialParameterCollection> WorldMPC;

	bool bStarted = false;
	bool bPlayerPlaced = false;
	float RegionTime = 0.0f;
	FVector LastStreamCentre = FVector(1e9f);

	void StartRegion();
	void BuildMaterials();
	void BuildAtmosphere();
	void BuildFarTerrain();
	void BuildBeacon();
	void PlacePlayer();
	void ConfigureLight();

	static FIntPoint ChunkOf(const FVector& P);
	static FBox2D ChunkBounds(const FIntPoint& C);
	bool ChunkInRegion(const FIntPoint& C) const;

	void StreamChunks(const FVector& Centre, bool bBlocking);
	void StartChunkBuild(const FIntPoint& Coord);
	static TSharedPtr<FChunkResult> BuildChunkData(TSharedPtr<FDBDRegionDef> Definition, FIntPoint Coord);
	void CommitChunk(TSharedPtr<FChunkResult> Result, bool bSyncCollision);
	void UnloadChunk(const FIntPoint& Coord);
	void ApplyBuilder(UProceduralMeshComponent* Mesh, FDBDMeshBuilder& Builder, bool bCollision, bool bSyncCollision);
	void SpawnEncounters(const FIntPoint& Coord, FLoadedChunk& Chunk);
	void UpdateMaterialParameters(const FVector& PlayerPos, float DeltaSeconds);
};
