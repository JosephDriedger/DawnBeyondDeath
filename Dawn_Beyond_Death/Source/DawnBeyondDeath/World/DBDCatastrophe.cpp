#include "World/DBDCatastrophe.h"

#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Game/DBDAssets.h"
#include "Game/DBDAudio.h"
#include "GameFramework/PlayerController.h"
#include "Camera/PlayerCameraManager.h"
#include "Materials/MaterialInterface.h"
#include "World/DBDImpactShake.h"
#include "World/DBDRegionActor.h"

namespace
{
	constexpr float CatFallSpeed = 4200.0f;       // cm/s along the streak
	constexpr float CatFlashLumens = 160000.0f;
	constexpr float CatBurnLumens = 12000.0f;
	constexpr float CatFlashSeconds = 1.2f;
	constexpr float CatFlareSeconds = 3.5f;
	constexpr float CatViewCone = 70.0f;          // degrees either side of where he looks
	constexpr float CatTailLength = 1800.0f;
	constexpr float CatShakeRange = 9500.0f;      // closer than this, the ground jolts (harder the closer)
}

ADBDCatastrophe::ADBDCatastrophe()
{
	PrimaryActorTick.bCanEverTick = true;
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Root")));
}

void ADBDCatastrophe::BeginPlay()
{
	Super::BeginPlay();
	StoneMaterial = LoadObject<UMaterialInterface>(nullptr, DBDAssets::DarkStoneMaterialPath);
	for (TActorIterator<ADBDRegionActor> It(GetWorld()); It; ++It) { Region = *It; break; }
	UntilDebris = FMath::FRandRange(3.0f, 6.0f);
	UntilCollapse = FMath::FRandRange(CollapseInterval.X, CollapseInterval.Y) * 0.5f;
}

bool ADBDCatastrophe::IsPlayerViewing() const
{
	// In play: while the camera is Auren's (no scene has it). With no Auren at all (the main menu's backdrop): always.
	const APlayerController* PC = GetWorld()->GetFirstPlayerController();
	if (!PC || !PC->PlayerCameraManager) return false;
	const APawn* Pawn = PC->GetPawn();
	return !Pawn || (PC->GetViewTarget() == Pawn && Pawn->InputEnabled());
}

UStaticMeshComponent* ADBDCatastrophe::MakeMesh(const TCHAR* Shape, UMaterialInterface* Material, const FVector& Location, const FVector& Scale)
{
	UStaticMeshComponent* M = NewObject<UStaticMeshComponent>(this);
	M->SetMobility(EComponentMobility::Movable);
	M->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, Shape));
	M->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	M->SetupAttachment(GetRootComponent());
	M->RegisterComponent();
	M->SetUsingAbsoluteLocation(true);
	M->SetUsingAbsoluteRotation(true);
	M->SetUsingAbsoluteScale(true);
	if (Material) M->SetMaterial(0, Material);
	M->SetWorldLocation(Location);
	M->SetWorldScale3D(Scale);
	return M;
}

void ADBDCatastrophe::DropNow()
{
	const APlayerController* PC = GetWorld()->GetFirstPlayerController();
	if (!PC || !PC->PlayerCameraManager) return;
	const APawn* Pawn = PC->GetPawn();

	// Somewhere it will be seen: within the cone the view looks along, never closer to Auren (or the camera) than the minimum.
	const FVector Viewer = Pawn ? Pawn->GetActorLocation() : PC->PlayerCameraManager->GetCameraLocation();
	const float Yaw = PC->PlayerCameraManager->GetCameraRotation().Yaw + FMath::FRandRange(-CatViewCone, CatViewCone);
	const float Dist = FMath::FRandRange(DebrisDistance.X, DebrisDistance.Y);
	FVector To = Viewer + FRotator(0.0f, Yaw, 0.0f).Vector() * Dist;
	// Land on whatever is there - a roof, a heap, the ground.
	FHitResult Hit;
	FCollisionQueryParams Params(SCENE_QUERY_STAT(DBDCatastrophe), false, Pawn);
	if (GetWorld()->LineTraceSingleByObjectType(Hit, To + FVector(0, 0, 12000.0f), To - FVector(0, 0, 12000.0f), FCollisionObjectQueryParams(ECC_WorldStatic), Params))
	{
		To = Hit.ImpactPoint;
	}
	else if (Region.IsValid())
	{
		To.Z = Region->GetGroundHeight(To.X, To.Y);
	}

	FFalling F;
	F.To = To;
	// It comes from behind where it lands, seen from the viewer: from the viewer's side its burning streak passed right
	// across the lens (the menu's camera is up in the air, where it showed as a giant orange column filling the screen).
	const float FromYaw = Pawn ? FMath::FRandRange(0.0f, 360.0f) : Yaw + FMath::FRandRange(-50.0f, 50.0f);
	F.From = To + FRotator(0.0f, FromYaw, 0.0f).Vector() * FMath::FRandRange(2500.0f, 4500.0f) + FVector(0, 0, FMath::FRandRange(6500.0f, 9500.0f));
	F.Duration = FVector::Dist(F.From, F.To) / CatFallSpeed;
	F.Spin = FRotator(FMath::FRandRange(-200.0f, 200.0f), FMath::FRandRange(-200.0f, 200.0f), FMath::FRandRange(-200.0f, 200.0f));
	const float Size = FMath::FRandRange(2.0f, 4.5f);
	F.Rock = MakeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"), StoneMaterial, F.From, FVector(Size, Size * FMath::FRandRange(0.6f, 1.0f), Size * FMath::FRandRange(0.5f, 0.9f)));
	F.FireSize = Size * 1.25f;
	F.Fire = MakeMesh(TEXT("/Engine/BasicShapes/Sphere.Sphere"), DBDAssets::MakeGlow(this, DBDPalette::Ember, 6.0f), F.From, FVector(F.FireSize));
	// the burning streak it leaves behind, along its path
	{
		const FVector Dir = (F.To - F.From).GetSafeNormal();
		UStaticMeshComponent* Tail = MakeMesh(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"), DBDAssets::MakeGlow(this, DBDPalette::Ember, 3.0f), F.From, FVector(Size * 0.5f, Size * 0.5f, CatTailLength / 100.0f));
		Tail->SetWorldRotation(FRotationMatrix::MakeFromZ(-Dir).Rotator());
		F.Tail = Tail;
	}
	UPointLightComponent* L = NewObject<UPointLightComponent>(this);
	L->SetupAttachment(GetRootComponent());
	L->RegisterComponent();
	L->SetUsingAbsoluteLocation(true);
	L->SetIntensityUnits(ELightUnits::Lumens);
	L->SetIntensity(CatBurnLumens);
	L->SetLightColor(DBDPalette::Ember);
	L->SetAttenuationRadius(2500.0f);
	L->SetCastShadows(false);
	L->SetWorldLocation(F.From);
	F.Light = L;
	Falling.Add(F);
}

void ADBDCatastrophe::Impact(FFalling& F)
{
	F.bLanded = true;
	if (UStaticMeshComponent* Tail = F.Tail.Get()) Tail->DestroyComponent();
	F.SinceImpact = 0.0f;
	DBDAudio::PlayAt(this, TEXT("Impact"), F.To, 1.0f, FMath::FRandRange(0.85f, 1.1f));
	// felt as well as heard when it lands close
	if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
	{
		const APawn* Pawn = PC->GetPawn();
		const float Dist = Pawn ? FVector::Dist(Pawn->GetActorLocation(), F.To) : TNumericLimits<float>::Max();   // the menu does not shake
		if (Dist < CatShakeRange)
		{
			if (UDBDImpactShake* Shake = UDBDImpactShake::Get(PC)) Shake->Kick(1.0f - Dist / CatShakeRange);
		}
	}
	if (UStaticMeshComponent* Rock = F.Rock.Get())
	{
		Rock->SetWorldLocation(F.To + FVector(0, 0, 40.0f));      // half-buried where it struck
		Resting.Add({F.Rock, 0.0f});
		F.Rock = nullptr;
	}
	// stone chips thrown out of the strike
	for (int32 i = 0; i < 10; ++i)
	{
		const FVector Dir = FRotator(FMath::FRandRange(20.0f, 70.0f), FMath::FRandRange(0.0f, 360.0f), 0.0f).Vector();
		FChip C;
		const float S = FMath::FRandRange(0.15f, 0.4f);
		C.Mesh = MakeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"), StoneMaterial, F.To + FVector(0, 0, 60.0f), FVector(S));
		C.Velocity = Dir * FMath::FRandRange(600.0f, 1500.0f);
		C.Life = FMath::FRandRange(1.0f, 1.8f);
		Chips.Add(C);
	}
	// trim the oldest smouldering blocks
	while (Resting.Num() > MaxResting)
	{
		if (UStaticMeshComponent* Old = Resting[0].Rock.Get()) Old->DestroyComponent();
		Resting.RemoveAt(0);
	}
}

void ADBDCatastrophe::CollapseNow()
{
	DBDAudio::Play(this, TEXT("Rumble"), 0.8f, FMath::FRandRange(0.8f, 1.05f));
	FlareTime = 0.0f;
}

void ADBDCatastrophe::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	// New events only while the player has the camera; what is already falling finishes.
	if (IsPlayerViewing())
	{
		UntilDebris -= DeltaSeconds;
		if (UntilDebris <= 0.0f)
		{
			DropNow();
			UntilDebris = FMath::FRandRange(DebrisInterval.X, DebrisInterval.Y);
		}
		UntilCollapse -= DeltaSeconds;
		if (UntilCollapse <= 0.0f)
		{
			CollapseNow();
			UntilCollapse = FMath::FRandRange(CollapseInterval.X, CollapseInterval.Y);
		}
	}

	for (int32 i = Falling.Num() - 1; i >= 0; --i)
	{
		FFalling& F = Falling[i];
		if (!F.bLanded)
		{
			F.Time += DeltaSeconds;
			const float A = FMath::Clamp(F.Time / F.Duration, 0.0f, 1.0f);
			const FVector P = FMath::Lerp(F.From, F.To, A * A * 0.4f + A * 0.6f);   // gathering speed
			if (UStaticMeshComponent* Rock = F.Rock.Get())
			{
				Rock->SetWorldLocation(P);
				Rock->AddWorldRotation(F.Spin * DeltaSeconds);
			}
			if (UStaticMeshComponent* Fire = F.Fire.Get()) Fire->SetWorldLocation(P);
			if (UStaticMeshComponent* Tail = F.Tail.Get()) Tail->SetWorldLocation(P - (F.To - F.From).GetSafeNormal() * CatTailLength * 0.5f);
			if (UPointLightComponent* L = F.Light.Get()) L->SetWorldLocation(P + FVector(0, 0, 150.0f));
			if (A >= 1.0f) Impact(F);
			continue;
		}
		// the flash, then the fire sinks into a glow and goes out
		F.SinceImpact += DeltaSeconds;
		const float K = FMath::Clamp(F.SinceImpact / CatFlashSeconds, 0.0f, 1.0f);
		if (UPointLightComponent* L = F.Light.Get()) L->SetIntensity(FMath::Lerp(CatFlashLumens, 0.0f, K));
		if (UStaticMeshComponent* Fire = F.Fire.Get()) Fire->SetWorldScale3D(FVector(F.FireSize * (1.0f + 2.5f * K) * (1.0f - K)));   // a burst, then gone
		if (K >= 1.0f)
		{
			if (UPointLightComponent* L = F.Light.Get()) L->DestroyComponent();
			if (UStaticMeshComponent* Fire = F.Fire.Get()) Fire->DestroyComponent();
			Falling.RemoveAtSwap(i);
		}
	}

	for (int32 i = Chips.Num() - 1; i >= 0; --i)
	{
		FChip& C = Chips[i];
		C.Life -= DeltaSeconds;
		UStaticMeshComponent* M = C.Mesh.Get();
		if (!M || C.Life <= 0.0f)
		{
			if (M) M->DestroyComponent();
			Chips.RemoveAtSwap(i);
			continue;
		}
		C.Velocity.Z -= 980.0f * DeltaSeconds;
		M->SetWorldLocation(M->GetComponentLocation() + C.Velocity * DeltaSeconds);
		M->AddWorldRotation(FRotator(300.0f, 200.0f, 0.0f) * DeltaSeconds);
	}

	for (int32 i = Resting.Num() - 1; i >= 0; --i)
	{
		Resting[i].Age += DeltaSeconds;
		if (Resting[i].Age >= RestingSeconds)
		{
			if (UStaticMeshComponent* Old = Resting[i].Rock.Get()) Old->DestroyComponent();
			Resting.RemoveAt(i);
		}
	}

	// the far-off collapse: the burning horizon flares and settles
	if (FlareTime >= 0.0f && Region.IsValid())
	{
		FlareTime += DeltaSeconds;
		const float T = FlareTime / CatFlareSeconds;
		Region->SetSkyGlowScale(1.0f + 2.5f * FMath::Sin(FMath::Clamp(T, 0.0f, 1.0f) * PI) * (1.0f - T * 0.3f));
		if (T >= 1.0f)
		{
			Region->SetSkyGlowScale(1.0f);
			FlareTime = -1.0f;
		}
	}
}
