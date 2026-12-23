#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Async/Future.h"
#include "Abilities/DBDAbilityTypes.h"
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

	/**
	 * Only chunks within this many chunks of the player cast shadows. The chunk meshes are
	 * non-Nanite, and every loaded chunk casting into the sun's virtual shadow map overflows its
	 * non-Nanite marking queue. Overridable at runtime with the dbd.ShadowRadiusChunks cvar.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dawn|Region", meta=(ClampMin=1, ClampMax=12))
	int32 ShadowRadiusChunks = 4;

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

	/** Hide the always-visible beacon - e.g. once Auren has reached it and stands inside it. */
	UFUNCTION(BlueprintCallable, Category="Dawn|Region")
	void SetBeaconVisible(bool bVisible);

	/** A cutscene's sky - a memory happens at another time of day. GlowScale/SunScale multiply the region's own. */
	void SetSkyOverride(const FLinearColor& Zenith, const FLinearColor& Horizon, float GlowScale, float SunScale);
	void ClearSkyOverride();

	/** Scales the sky's glow (1 = the region's own): a distant collapse makes the burning horizon flare. */
	void SetSkyGlowScale(float Scale);

	/** Horizontal direction of the sky's glow (the Breaking Dawn: where the sun comes up). */
	FVector GetSunriseDirection() const;

	float GetExposureBias() const;

	/**
	 * Makes sure there is ground under Pos before something is moved there: the chunk under Pos and its neighbours are
	 * finished (or built) on the spot, with their collision. A long teleport (respawning at a far shrine) otherwise
	 * drops the player into chunks that are not there yet, and he falls through the world.
	 */
	void EnsureGroundAt(const FVector& Pos);

	/** EnsureGroundAt, and keeps that ground for Seconds however far off Auren is: a figure on a far ridge stands on it. */
	void HoldGroundAt(const FVector& Pos, float Seconds);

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

	/** What this region's encounters spawn (enemy classes, their clips), loaded on arrival and kept loaded. */
	UPROPERTY(Transient)
	TArray<TObjectPtr<UObject>> Preloaded;
	void PreloadEncounterAssets();

	UPROPERTY(Transient)
	TObjectPtr<USceneComponent> Root;

	UPROPERTY(Transient)
	TObjectPtr<UProceduralMeshComponent> FarTerrain;

	UPROPERTY(Transient)
	TObjectPtr<UProceduralMeshComponent> Beacon;

	/** WORLDS.md 0.4: a pale pillar of light over each gate (same order as Def->Gates), lit while the gate is open. */
	UPROPERTY(Transient)
	TArray<TObjectPtr<UProceduralMeshComponent>> WayOnPillars;

	/** How bright the wayfinding lamps burn (DBDSection::Lamp). */
	static constexpr float LampGlowStrength = 8.0f;
	/** How thick the smoke over a burning region is (DBDSection::Smoke). */
	static constexpr float SmokeDensity = 1.6f;

	/** The pillar of light over each gate (cm). */
	static constexpr float WayOnBaseRadius = 700.0f;
	static constexpr float WayOnTopRadius = 2200.0f;
	static constexpr float WayOnHeight = 50000.0f;

	/** Abilities the safety net gave on arrival, still to be named on the HUD. */
	TArray<EDBDAbility> UnannouncedAbilities;
	FTimerHandle AnnounceTimer;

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
	void BuildWayOn();
	/** Room for an enemy to stand at P (ground + 130 cm): no wall, ruin or landmark in the way. */
	bool HasRoomToStand(const FVector& P) const;
	bool IsGateOpen(const FDBDGateSpawn& Gate) const;
	void HandleStoryBeat(FName BeatId);
	void AnnounceNextAbility();
	void ShowTitle();
	FTimerHandle TitleTimer;
	/** The save written a moment after arriving (not after a Continue, which has just loaded it). */
	FTimerHandle SaveTimer;
	bool bResumedFromSave = false;
	/** Seconds after arriving before the region's name is shown. */
	static constexpr float TitleDelay = 2.5f;
	void PlacePlayer();
	void ConfigureLight();

	static FIntPoint ChunkOf(const FVector& P);
	static FBox2D ChunkBounds(const FIntPoint& C);
	bool ChunkInRegion(const FIntPoint& C) const;

	/** Re-evaluates which loaded chunks cast shadows when the player's chunk or the radius changes. */
	void UpdateShadowCasters(const FIntPoint& Mid);
	bool ChunkCastsShadow(const FIntPoint& C) const;
	int32 EffectiveShadowRadius() const;
	FIntPoint ShadowCentre = FIntPoint(MAX_int32, MAX_int32);
	int32 ShadowRadiusApplied = -1;

	/** Starts builds for the chunks around Centre that are missing, or (bBlocking) builds the ring of BlockingRadius on the spot. */
	void StreamChunks(const FVector& Centre, bool bBlocking, int32 BlockingRadius = 2);
	/** The ring EnsureGroundAt builds on the spot (the rest streams in as usual), and how many chunks' encounters
	 *  may spawn in one frame. */
	static constexpr int32 EnsureGroundRadius = 1;
	FIntPoint HeldChunk = FIntPoint::ZeroValue;
	float HeldUntil = -1.0f;   // region time
	static constexpr int32 EncounterChunksPerFrame = 1;
	void StartChunkBuild(const FIntPoint& Coord);
	static TSharedPtr<FChunkResult> BuildChunkData(TSharedPtr<FDBDRegionDef> Definition, FIntPoint Coord);
	void CommitChunk(TSharedPtr<FChunkResult> Result, bool bSyncCollision);
	void UnloadChunk(const FIntPoint& Coord);
	void ApplyBuilder(UProceduralMeshComponent* Mesh, FDBDMeshBuilder& Builder, bool bCollision, bool bSyncCollision);
	void SpawnEncounters(const FIntPoint& Coord, FLoadedChunk& Chunk);
	void UpdateMaterialParameters(const FVector& PlayerPos, float DeltaSeconds);
};
