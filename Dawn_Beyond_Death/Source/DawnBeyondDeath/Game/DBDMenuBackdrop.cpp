#include "Game/DBDMenuBackdrop.h"

#include "Camera/CameraActor.h"
#include "Camera/CameraComponent.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "World/DBDRegionActor.h"

ADBDMenuBackdrop::ADBDMenuBackdrop()
{
	PrimaryActorTick.bCanEverTick = true;
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Root")));
}

void ADBDMenuBackdrop::BeginPlay()
{
	Super::BeginPlay();

	const FVector2D At = VantageMetres * 100.0f;
	Region = GetWorld()->SpawnActorDeferred<ADBDRegionActor>(ADBDRegionActor::StaticClass(), FTransform::Identity);
	if (Region)
	{
		Region->Region = EDBDRegion::AshenRise;
		Region->bMovePlayerToStart = false;
		Region->bSpawnEncounters = false;
		Region->StartOverride = At;
		Region->FinishSpawning(FTransform::Identity);
	}

	Start = FVector(At.X, At.Y, (Region ? Region->GetGroundHeight(At.X, At.Y) : 0.0f) + HeightMetres * 100.0f);
	Camera = GetWorld()->SpawnActor<ACameraActor>(Start, FRotator(Pitch, Yaw, 0.0f));
	if (Camera)
	{
		Camera->GetCameraComponent()->SetFieldOfView(62.0f);
		Camera->GetCameraComponent()->SetConstraintAspectRatio(false);
		if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
		{
			PC->SetViewTarget(Camera);
		}
	}
}

void ADBDMenuBackdrop::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (!Camera) return;

	// A slow glide out over the city and back (it stays over the same streets however long the menu is open), with a
	// gentle sway that never quite repeats.
	Time += DeltaSeconds;
	const FVector Forward = FRotator(0.0f, Yaw, 0.0f).Vector();
	const float Glide = DriftReach * FMath::Sin(Time * DriftSpeed / DriftReach);   // top speed = DriftSpeed
	const FVector P = Start + Forward * Glide + FVector(0.0f, 0.0f, 120.0f * FMath::Sin(Time * 0.09f));
	const FRotator R(Pitch + 1.5f * FMath::Sin(Time * 0.07f), Yaw + 6.0f * FMath::Sin(Time * 0.045f), 0.0f);
	Camera->SetActorLocationAndRotation(P, R);
}
