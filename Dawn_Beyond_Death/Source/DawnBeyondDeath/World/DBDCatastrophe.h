#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DBDCatastrophe.generated.h"

class UPointLightComponent;
class UStaticMeshComponent;
class UMaterialInterface;
class ADBDRegionActor;

/**
 * ADBDCatastrophe
 * The world still coming down around Auren (WASTELAND.md §4). Spawned by the region actor where the region asks for it
 * (Ashen Rise):
 *   - every few seconds a burning block falls out of the sky and strikes the ground 25-90 m away, mostly where he is
 *     looking - a streak, a flash, a thud, chips thrown out - and lies there smouldering for a while;
 *   - now and then something far off comes down: a long rumble, and the burning horizon flares.
 * It never strikes Auren, and it holds still while a scene has the camera.
 */
UCLASS(NotPlaceable)
class DAWNBEYONDDEATH_API ADBDCatastrophe : public AActor
{
	GENERATED_BODY()

public:
	ADBDCatastrophe();

	/** Seconds between falling blocks (random within). */
	UPROPERTY(EditAnywhere, Category="Dawn|Catastrophe")
	FVector2D DebrisInterval = FVector2D(6.0f, 14.0f);

	/** How far from Auren they strike (cm). */
	UPROPERTY(EditAnywhere, Category="Dawn|Catastrophe")
	FVector2D DebrisDistance = FVector2D(2500.0f, 9000.0f);

	/** Seconds a fallen block lies smouldering before it is cleared; at most this many at once. */
	UPROPERTY(EditAnywhere, Category="Dawn|Catastrophe")
	float RestingSeconds = 30.0f;

	UPROPERTY(EditAnywhere, Category="Dawn|Catastrophe")
	int32 MaxResting = 8;

	/** Seconds between distant collapses (random within). */
	UPROPERTY(EditAnywhere, Category="Dawn|Catastrophe")
	FVector2D CollapseInterval = FVector2D(25.0f, 55.0f);

	/** Drop one now (tests). */
	void DropNow();

	/** A distant collapse now (tests). */
	void CollapseNow();

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

private:
	struct FFalling
	{
		TWeakObjectPtr<UStaticMeshComponent> Rock;
		TWeakObjectPtr<UStaticMeshComponent> Fire;
		TWeakObjectPtr<UStaticMeshComponent> Tail;
		TWeakObjectPtr<UPointLightComponent> Light;
		FVector From = FVector::ZeroVector;
		FVector To = FVector::ZeroVector;
		FRotator Spin = FRotator::ZeroRotator;
		float Time = 0.0f;
		float Duration = 2.0f;
		bool bLanded = false;
		float SinceImpact = 0.0f;
		float FireSize = 1.0f;
	};
	struct FChip
	{
		TWeakObjectPtr<UStaticMeshComponent> Mesh;
		FVector Velocity = FVector::ZeroVector;
		float Life = 1.5f;
	};
	struct FResting
	{
		TWeakObjectPtr<UStaticMeshComponent> Rock;
		float Age = 0.0f;
	};

	TArray<FFalling> Falling;
	TArray<FChip> Chips;
	TArray<FResting> Resting;
	float UntilDebris = 4.0f;
	float UntilCollapse = 20.0f;
	float FlareTime = -1.0f;

	UPROPERTY(Transient)
	TObjectPtr<UMaterialInterface> StoneMaterial;

	TWeakObjectPtr<ADBDRegionActor> Region;

	/** The camera is Auren's (no scene, memory or cutscene has it). */
	bool IsPlayerViewing() const;
	void Impact(FFalling& F);
	UStaticMeshComponent* MakeMesh(const TCHAR* Shape, UMaterialInterface* Material, const FVector& Location, const FVector& Scale);
};
