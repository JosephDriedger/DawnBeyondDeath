#include "Components/DBDLightBeamComponent.h"

#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Game/DBDAssets.h"
#include "Materials/MaterialInstanceDynamic.h"

UDBDLightBeamComponent::UDBDLightBeamComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UDBDLightBeamComponent::Build()
{
	if (Shaft) return;
	AActor* Owner = GetOwner();
	if (!Owner) return;

	auto MakePart = [this, Owner](const TCHAR* Shape)
	{
		UStaticMeshComponent* M = NewObject<UStaticMeshComponent>(Owner);
		M->SetMobility(EComponentMobility::Movable);
		M->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, Shape));
		M->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		M->SetCastShadow(false);
		M->SetupAttachment(this);
		M->RegisterComponent();
		M->SetUsingAbsoluteLocation(true);
		M->SetUsingAbsoluteRotation(true);
		M->SetUsingAbsoluteScale(true);
		return M;
	};
	Shaft = MakePart(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	Core = MakePart(TEXT("/Engine/BasicShapes/Sphere.Sphere"));

	EndLight = NewObject<UPointLightComponent>(Owner);
	EndLight->SetupAttachment(this);
	EndLight->RegisterComponent();
	EndLight->SetUsingAbsoluteLocation(true);
	EndLight->SetIntensityUnits(ELightUnits::Lumens);
	EndLight->SetAttenuationRadius(900.0f);
	EndLight->SetCastShadows(false);
}

void UDBDLightBeamComponent::Show(const FLinearColor& Color, float InStrength)
{
	Build();
	if (!Shaft) return;
	Strength = InStrength;
	Glow = DBDAssets::MakeGlow(this, Color, Strength);
	if (Glow)
	{
		Shaft->SetMaterial(0, Glow);
		Core->SetMaterial(0, Glow);
	}
	EndLight->SetLightColor(Color);
	EndLight->SetIntensity(EndLightLumens * Strength);
	Shaft->SetVisibility(true);
	Core->SetVisibility(true);
	EndLight->SetVisibility(true);
	bShown = true;
}

void UDBDLightBeamComponent::Hide()
{
	if (Shaft) Shaft->SetVisibility(false);
	if (Core) Core->SetVisibility(false);
	if (EndLight) EndLight->SetVisibility(false);
	bShown = false;
}

void UDBDLightBeamComponent::SetEnds(const FVector& From, const FVector& To)
{
	if (!bShown || !Shaft) return;
	const FVector D = To - From;
	const float Len = D.Size();
	if (Len < 1.0f) return;
	const FVector Dir = D / Len;
	// The engine cylinder is 100 cm tall and 100 across, centred on its origin.
	Shaft->SetWorldLocationAndRotation((From + To) * 0.5f, FRotationMatrix::MakeFromZ(Dir).Rotator());
	Shaft->SetWorldScale3D(FVector(Radius / 50.0f, Radius / 50.0f, Len / 100.0f));
	Core->SetWorldLocation(To);
	Core->SetWorldScale3D(FVector(Radius * 4.0f / 50.0f));
	EndLight->SetWorldLocation(To - Dir * 40.0f);
}
