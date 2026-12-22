#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DBDEchoShore.generated.h"

class UAnimSequence;
class UMaterialInstanceDynamic;
class UMaterialInterface;
class USkeletalMesh;
class USkeletalMeshComponent;

/**
 * ADBDEchoShore
 * The far shore of Memory Lake (WORLDS.md 4.3): Auren's Echoes, one for each time he has fallen in this journey, walking
 * the way he is walking. Nothing is asked of him and nothing is said; the deaths a player remembers are simply there,
 * across the water, still going on.
 *
 * They set out when Auren comes near and go round without end: each reaches the end of Path, fades, and begins again.
 * A fall in this very region joins them. They are figures only - no pawn, no collision - so many cost little, and Auren
 * can wade across and walk among them.
 */
UCLASS()
class DAWNBEYONDDEATH_API ADBDEchoShore : public AActor
{
	GENERATED_BODY()

public:
	ADBDEchoShore();

	/** The line they walk, start to end: points on the ground (cm). Set by the region before BeginPlay. */
	TArray<FVector> Path;

	/** The most that walk at once; a run with more falls than this still shows a full shore. */
	static constexpr int32 MaxEchoes = 40;

	/** How many are on the shore now. */
	int32 NumEchoes() const { return Figures.Num(); }

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

private:
	UPROPERTY(Transient)
	TArray<TObjectPtr<USkeletalMeshComponent>> Figures;

	/** Each figure's own light, so it can fade in and out at the ends of the shore. */
	UPROPERTY(Transient)
	TArray<TObjectPtr<UMaterialInstanceDynamic>> Glows;

	UPROPERTY(Transient)
	TObjectPtr<USkeletalMesh> AurenMesh;
	UPROPERTY(Transient)
	TObjectPtr<UAnimSequence> WalkClip;
	UPROPERTY(Transient)
	TObjectPtr<UMaterialInterface> GhostMaterial;

	/** The mesh's place under the character's feet, from BP_Auren. */
	FTransform MeshOffset = FTransform::Identity;
	/** Distance along Path of each point (cm). */
	TArray<float> Along;
	float Length = 0.0f;

	/** How far the first of them has walked (cm); the rest follow, Spacing apart. */
	float Lead = 0.0f;
	float Spacing = 0.0f;
	float Presence = 0.0f;
	float CountIn = 0.0f;
	bool bWalking = false;

	/** Falls so far, as the run counts them. */
	int32 FallsNow() const;
	void AddFigure();
	/** Enough figures for Falls; the line is centred on the shore the first time. */
	void MatchFalls(int32 Falls);
	void PlaceFigures();
};
