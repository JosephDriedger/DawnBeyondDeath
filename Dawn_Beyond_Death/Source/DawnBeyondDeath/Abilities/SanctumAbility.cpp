#include "Abilities/SanctumAbility.h"
#include "Game/DBDAssets.h"
#include "Game/DBDAudio.h"

#include "Characters/AurenCharacter.h"
#include "Components/CapsuleComponent.h"
#include "Components/DawnLightComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"
#include "TimerManager.h"
#include "UObject/ConstructorHelpers.h"

// ─────────────────────────────────────────────────────────────────────────────
// ADBDSanctumPillar
// ─────────────────────────────────────────────────────────────────────────────
ADBDSanctumPillar::ADBDSanctumPillar()
{
	PrimaryActorTick.bCanEverTick = false;

	Area = CreateDefaultSubobject<USphereComponent>(TEXT("Area"));
	SetRootComponent(Area);
	Area->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	Area->SetGenerateOverlapEvents(true);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> Cylinder(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> BeamMat(DBDAssets::GlowMaterialPath);

	// A thin column of light rising from the spot, and a faint disc marking the holy ground.
	Column = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Column"));
	Column->SetupAttachment(Area);
	Ground = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Ground"));
	Ground->SetupAttachment(Area);
	for (UStaticMeshComponent* Mesh : {Column.Get(), Ground.Get()})
	{
		if (Cylinder.Succeeded()) Mesh->SetStaticMesh(Cylinder.Object);
		if (BeamMat.Succeeded()) Mesh->SetMaterial(0, BeamMat.Object);
		Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Mesh->SetCastShadow(false);
	}

	Glow = CreateDefaultSubobject<UPointLightComponent>(TEXT("Glow"));
	Glow->SetupAttachment(Area);
	Glow->SetRelativeLocation(FVector(0.0f, 0.0f, 150.0f));
	Glow->SetLightColor(FLinearColor(1.0f, 0.88f, 0.55f));   // shrine gold (AShrineActor)
	Glow->SetIntensity(9000.0f);
	Glow->SetCastShadows(false);
}

void ADBDSanctumPillar::BeginPlay()
{
	Super::BeginPlay();

	Area->SetSphereRadius(Radius);

	// M_DBD_Beam is additive at Strength 2 - right for a thin beam, blinding as a 10 m disc.
	// Shrine gold, and dim enough that Auren stays readable standing inside it.
	auto Tint = [](UStaticMeshComponent* Mesh, float Strength)
	{
		if (UMaterialInstanceDynamic* MID = Mesh->CreateDynamicMaterialInstance(0))
		{
			MID->SetVectorParameterValue(TEXT("Color"), FLinearColor(1.0f, 0.82f, 0.48f));
			MID->SetScalarParameterValue(TEXT("Strength"), Strength);
		}
	};
	Tint(Column, 1.0f);
	Tint(Ground, 0.15f);

	// Engine cylinder: 100 cm across, 100 cm tall, centred on its origin.
	Column->SetRelativeScale3D(FVector(0.3f, 0.3f, 30.0f));
	Column->SetRelativeLocation(FVector(0.0f, 0.0f, 1500.0f));
	Ground->SetRelativeScale3D(FVector(Radius / 50.0f, Radius / 50.0f, 0.02f));
	Ground->SetRelativeLocation(FVector(0.0f, 0.0f, 2.0f));
	Glow->SetAttenuationRadius(Radius * 2.0f);
	SetLifeSpan(LifeSeconds);

	Area->OnComponentBeginOverlap.AddDynamic(this, &ADBDSanctumPillar::OnBegin);
	Area->OnComponentEndOverlap.AddDynamic(this, &ADBDSanctumPillar::OnEnd);

	// Planted at Auren's feet, so he starts inside - overlap-begin doesn't fire for that.
	TArray<AActor*> Inside;
	Area->UpdateOverlaps();
	Area->GetOverlappingActors(Inside, AAurenCharacter::StaticClass());
	for (AActor* A : Inside)
	{
		SetAurenInside(A, true);
	}
}

void ADBDSanctumPillar::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	TArray<AActor*> Inside;
	Area->GetOverlappingActors(Inside, AAurenCharacter::StaticClass());
	for (AActor* A : Inside)
	{
		SetAurenInside(A, false);
	}
	Super::EndPlay(EndPlayReason);
}

void ADBDSanctumPillar::OnBegin(UPrimitiveComponent* Comp, AActor* Other, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& Sweep)
{
	SetAurenInside(Other, true);
}

void ADBDSanctumPillar::OnEnd(UPrimitiveComponent* Comp, AActor* Other, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	SetAurenInside(Other, false);
}

void ADBDSanctumPillar::SetAurenInside(AActor* Other, bool bInside)
{
	if (AAurenCharacter* Auren = Cast<AAurenCharacter>(Other))
	{
		if (Auren->DawnLight)
		{
			Auren->DawnLight->SetInSanctum(bInside);
		}
	}
}

// ─────────────────────────────────────────────────────────────────────────────
// USanctumAbility
// ─────────────────────────────────────────────────────────────────────────────
bool USanctumAbility::TryPlant()
{
	AAurenCharacter* Auren = Cast<AAurenCharacter>(GetOwner());
	if (!Auren || bOnCooldown) return false;

	if (UDawnLightComponent* Light = Auren->DawnLight)
	{
		if (Light->CurrentLight <= LightCost * Light->MaxLight + KINDA_SMALL_NUMBER) return false;
		Light->ConsumeLight(LightCost * Light->MaxLight);
	}

	if (Active)
	{
		Active->Destroy();
		Active = nullptr;
	}

	const float HalfHeight = Auren->GetCapsuleComponent() ? Auren->GetCapsuleComponent()->GetScaledCapsuleHalfHeight() : 90.0f;
	const FTransform Xf(FRotator::ZeroRotator, Auren->GetActorLocation() - FVector(0.0f, 0.0f, HalfHeight));
	ADBDSanctumPillar* Pillar = GetWorld()->SpawnActorDeferred<ADBDSanctumPillar>(ADBDSanctumPillar::StaticClass(), Xf, Auren);
	if (!Pillar) return false;
	Pillar->Radius = Radius;
	Pillar->LifeSeconds = LifeSeconds;
	Pillar->FinishSpawning(Xf);
	Active = Pillar;
	DBDAudio::Play(Auren, TEXT("Sanctum"));

	bOnCooldown = true;
	GetWorld()->GetTimerManager().SetTimer(CooldownTimer, FTimerDelegate::CreateWeakLambda(this, [this]() { bOnCooldown = false; }), CooldownSeconds, false);
	return true;
}

float USanctumAbility::GetCooldownFraction() const
{
	const UWorld* World = GetWorld();
	if (!bOnCooldown || !World || CooldownSeconds <= 0.0f) return 0.0f;
	return FMath::Clamp(World->GetTimerManager().GetTimerRemaining(CooldownTimer) / CooldownSeconds, 0.0f, 1.0f);
}
