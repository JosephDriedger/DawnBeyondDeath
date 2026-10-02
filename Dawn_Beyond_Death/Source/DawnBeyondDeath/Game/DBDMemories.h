#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Game/DBDCutscene.h"
#include "Game/DBDKeepsakeTypes.h"
#include "Interfaces/Interactable.h"
#include "DBDMemories.generated.h"

class USphereComponent;
class UStaticMeshComponent;
class UPointLightComponent;
class USphereComponent;
class AAurenCharacter;
class ADBDCutscenePlayer;
class UMaterialInterface;

/**
 * Soren's past through the whole game (SOREN.md): short silent memories the player walks into, and the
 * world traces that lead up to them. Authored in C++ as FDBDCutsceneDef vignettes (bLockPlayer = false):
 * translucent figures appear where the player stands, play out, and are gone - the player never loses control.
 */
namespace DBDMemories
{
	/** Fills Out for the memory called Id, staged at Origin facing Yaw. False if there is no such memory. */
	bool Build(FName Id, const FVector& Origin, float Yaw, FDBDCutsceneDef& Out);
}

/**
 * ADBDMemoryVignette
 * A trigger the region spawns (FDBDMemoryVignetteSpawn). Auren walks in, the memory plays once per playthrough
 * (UDBDStoryDirector::TryFireBeat), nothing is taken from the player.
 */
UCLASS(NotPlaceable)
class DAWNBEYONDDEATH_API ADBDMemoryVignette : public AActor
{
	GENERATED_BODY()

public:
	ADBDMemoryVignette();

	UPROPERTY() FName BeatId;
	/** Which script in DBDMemories::Build. */
	UPROPERTY() FName MemoryId;
	UPROPERTY() float TriggerRadius = 1200.0f;
	UPROPERTY() float StageYaw = 0.0f;
	/** Where the figures stand, relative to the trigger centre (cm), so they are seen rather than stood in. */
	UPROPERTY() FVector StageOffset = FVector::ZeroVector;
	/** Skip the search for flat ground and stage exactly at the trigger + StageOffset (test harness). */
	UPROPERTY() bool bFixedStage = false;

	/** Re-checks overlap (a region streams this in while Auren already stands inside - see the trigger pattern). */
	void CheckInside();

	/** Test harness: play it now. */
	void PlayNow();

protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USphereComponent> Trigger;

	bool bFired = false;

	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* Comp, AActor* Other, UPrimitiveComponent* OtherComp,
	                    int32 OtherBodyIndex, bool bFromSweep, const FHitResult& Sweep);

	void Start();
};

/**
 * ADBDKeepsakeLantern
 * The vigil-lantern, as a thing in the world (SOREN.md §1): cold and dark where Auren wakes in Ashen Rise,
 * lit where it belongs later. The cold one at the crater can be taken: it lights in Auren's hand and he
 * carries it for the rest of the game (the story beat kCarryBeat records it, so it survives saves and regions).
 */
UCLASS(NotPlaceable)
class DAWNBEYONDDEATH_API ADBDKeepsakeLantern : public AActor, public IInteractable
{
	GENERATED_BODY()

public:
	ADBDKeepsakeLantern();

	UPROPERTY() bool bLit = false;
	UPROPERTY() float Yaw = 0.0f;
	UPROPERTY() EDBDKeepsake Kind = EDBDKeepsake::Lantern;
	/** The lantern as Auren holds it, hanging from his hand. */
	UPROPERTY() bool bCarried = false;

	static const FName CarryBeat;

	/** Gives Auren the lantern if he has already taken it (called from his BeginPlay, so it follows him between regions). */
	static void RestoreCarried(AAurenCharacter* Auren);
	/** Hides or shows the carried lantern - a cutscene has its own lantern prop. */
	static void SetCarriedHidden(UWorld* World, bool bHidden);

	virtual void OnInteract_Implementation(AActor* Interactor) override;
	virtual bool CanInteract_Implementation(AActor* Interactor) const override;
	virtual FText GetInteractPromptText_Implementation() const override;

protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> Stone;
	UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> Body;
	UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> Flame;
	/** Posts, roof and handle - iron, unlit. */
	UPROPERTY(VisibleAnywhere) TArray<TObjectPtr<UStaticMeshComponent>> Frame;
	UPROPERTY(VisibleAnywhere) TObjectPtr<UPointLightComponent> Light;
	/** Invisible, blocks Visibility so the interact trace (a thin line at chest height) can find a lantern on the ground. */
	UPROPERTY(VisibleAnywhere) TObjectPtr<USphereComponent> Pick;

	/** Components made at BeginPlay for the non-lantern kinds. */
	UPROPERTY(Transient) TArray<TObjectPtr<UStaticMeshComponent>> Extra;

	void BuildPost();
	void BuildPlinths();
	void BuildFootprints();
	void BuildWingRelief();
	/** Stone for the region this map belongs to (Ash, Veil, Cath, Dawn). */
	UMaterialInterface* RegionMaterial(const TCHAR* Stuff) const;
	/** Z of the ground under a world point, searching near it. */
	float GroundZ(const FVector& At) const;
	UStaticMeshComponent* AddBlock(const FVector& Loc, const FRotator& Rot, const FVector& Scale, UMaterialInterface* Mat);
};
