#include "World/DBDWrathRing.h"
#include "Game/DBDAssets.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"

ADBDWrathRing::ADBDWrathRing()
{
	PrimaryActorTick.bCanEverTick = true;

	Disc = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Disc"));
	SetRootComponent(Disc);
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Cylinder(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> BeamMat(DBDAssets::GlowMaterialPath);
	if (Cylinder.Succeeded()) Disc->SetStaticMesh(Cylinder.Object);
	if (BeamMat.Succeeded()) Disc->SetMaterial(0, BeamMat.Object);
	Disc->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Disc->SetCastShadow(false);
}

void ADBDWrathRing::BeginPlay()
{
	Super::BeginPlay();
	DiscMID = Disc->CreateDynamicMaterialInstance(0);
	if (DiscMID)
	{
		DiscMID->SetVectorParameterValue(TEXT("Color"), FLinearColor(0.55f, 0.18f, 0.9f));
	}
	SetLifeSpan(GrowSeconds + 1.5f);
	Tick(0.0f);
}

void ADBDWrathRing::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	Elapsed += DeltaSeconds;

	// Grows to full size, then holds and brightens: the blast is about to land.
	const float T = FMath::Clamp(Elapsed / FMath::Max(GrowSeconds, 0.01f), 0.0f, 1.0f);
	const float Scale = FMath::Lerp(0.15f, 1.0f, T) * Radius / 50.0f;   // engine cylinder is 100 cm across
	Disc->SetRelativeScale3D(FVector(Scale, Scale, 0.02f));
	if (DiscMID)
	{
		DiscMID->SetScalarParameterValue(TEXT("Strength"), FMath::Lerp(0.15f, 0.6f, T));
	}
}
