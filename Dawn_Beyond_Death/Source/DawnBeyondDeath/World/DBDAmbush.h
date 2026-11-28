#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "World/DBDRegionDef.h"
#include "DBDAmbush.generated.h"

class UInstancedStaticMeshComponent;
class UProceduralMeshComponent;
class UPointLightComponent;
class AEnemyCharacterBase;
class AAurenCharacter;

/**
 * ADBDAmbush
 * Where the dark rises on the road (AMBUSHES.md). Auren walks into the place; a ring of black thorns veined with violet
 * crack-light bursts up round him, and the waves claw up out of the ground one after another (the next when the last is
 * down to one). When the last enemy is gone the thorns sink, a breath of Light comes back and the road goes on; the
 * ambush is a saved story beat (Amb.<Id>) and never comes back.
 *
 * If he falls inside, it lets go (the risen sink, the ring falls) and waits for him to come back. After two falls at the
 * same one, a Grace comes on it the next time: light falls through the ring, some Light returns and the last wave never
 * rises. The falls are beats too, so they survive the chunk unloading and a Continue.
 *
 * Spawned by ADBDRegionActor from FDBDRegionDef::Ambushes; the harness's ambush verb starts one anywhere.
 */
UCLASS(NotPlaceable)
class DAWNBEYONDDEATH_API ADBDAmbush : public AActor
{
	GENERATED_BODY()

public:
	ADBDAmbush();

	void Configure(const FDBDAmbushSpawn& InSpawn);

	/** The region's own dark stone for the thorns (before FinishSpawning). */
	void SetStoneMaterial(UMaterialInterface* Material) { StoneMaterial = Material; }

	/** Start it now, whatever the distance (the harness). */
	void Trigger();

	virtual void Tick(float DeltaSeconds) override;

	/** The ambush holding Auren, if any (the HUD's objective line, the test walker). */
	static ADBDAmbush* GetActive(const UWorld* World);

	bool IsActive() const { return State == EState::Rising || State == EState::Fighting; }
	const FText& GetDisplayName() const { return Spawn.Name; }
	/** Enemies standing plus those still to rise. */
	int32 GetRemaining() const;

	/** Beats it records (Amb.<Id>, and .Fell / .Fell2 for the Grace after two falls). */
	FName ClearedBeat() const;

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	enum class EState : uint8 { Waiting, Rising, Fighting, Clearing, Done };

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USceneComponent> Root;
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USceneComponent> RingRoot;
	/** The thorns you see (no collision). */
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UProceduralMeshComponent> Thorns;
	/** The wall you cannot pass (unseen). */
	/** Violet crack-light over the thorns (the same thorns, a touch larger, additive). */
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UProceduralMeshComponent> Veins;
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UInstancedStaticMeshComponent> Wall;
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UPointLightComponent> Glow;

	UPROPERTY(Transient)
	TObjectPtr<UMaterialInterface> StoneMaterial;

	FDBDAmbushSpawn Spawn;
	EState State = EState::Waiting;
	float StateTime = 0.0f;
	int32 NextWave = 0;
	int32 LastWave = 0;               // the last wave that will rise (one fewer under the Grace)
	bool bGraced = false;             // fallen here twice: fewer rise, and they are no stronger than any other
	float NextWaveAt = -1.0f;
	float StartedAt = 0.0f;
	float LightAtStart = 0.0f;
	int32 DeathsAtStart = 0;
	bool bBuilt = false;
	/** After it lets go (a fall): wait for him again, rather than go. */
	bool bReturnToWaiting = false;
	float ThornHeight = 520.0f;

	TArray<TWeakObjectPtr<AEnemyCharacterBase>> Risen;
	/** Still to claw up from the wave that has begun (0 Lurker, 1 Spitter, 2 Corrupt). */
	TArray<uint8> Queue;
	float NextRiseAt = 0.0f;
	int32 RiseCount = 0;

	static TWeakObjectPtr<ADBDAmbush> Active;

	void BuildRing();
	void SetRingRaise(float Alpha);
	void SetWallSolid(bool bSolid);
	void Begin();
	void SpawnWave(int32 Index);
	void SpawnOne(uint8 Kind);
	int32 CountStanding() const;
	void Release(bool bFell);
	void Clear();
	AAurenCharacter* GetAuren() const;
	FVector GroundAt(float X, float Y) const;
};
