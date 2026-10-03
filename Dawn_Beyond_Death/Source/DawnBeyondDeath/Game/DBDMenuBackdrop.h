#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DBDMenuBackdrop.generated.h"

class ACameraActor;
class ADBDRegionActor;

/**
 * ADBDMenuBackdrop
 * The world behind the title (PRESENTATION.md §3): Ashen Rise's burning city streamed around a vantage point - no
 * enemies, no player - and a camera drifting slowly over it. Spawned by the main menu.
 */
UCLASS(NotPlaceable)
class DAWNBEYONDDEATH_API ADBDMenuBackdrop : public AActor
{
	GENERATED_BODY()

public:
	ADBDMenuBackdrop();

	/** Where the camera starts (metres, region coordinates), how high above the ground, and where it looks. */
	UPROPERTY(EditAnywhere, Category="Dawn|Menu")
	FVector2D VantageMetres = FVector2D(-430.0f, -840.0f);

	UPROPERTY(EditAnywhere, Category="Dawn|Menu")
	float HeightMetres = 46.0f;

	UPROPERTY(EditAnywhere, Category="Dawn|Menu")
	float Yaw = 42.0f;

	UPROPERTY(EditAnywhere, Category="Dawn|Menu")
	float Pitch = -8.0f;

	/** How fast it drifts forward (cm/s); the view sways a few degrees over a minute. */
	UPROPERTY(EditAnywhere, Category="Dawn|Menu")
	float DriftSpeed = 140.0f;

	/** How far either way of the vantage it glides (cm). */
	UPROPERTY(EditAnywhere, Category="Dawn|Menu")
	float DriftReach = 6000.0f;

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

private:
	UPROPERTY(Transient)
	TObjectPtr<ACameraActor> Camera;

	UPROPERTY(Transient)
	TObjectPtr<ADBDRegionActor> Region;

	float Time = 0.0f;
	FVector Start = FVector::ZeroVector;
};
