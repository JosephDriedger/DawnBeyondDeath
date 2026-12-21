#include "World/DBDArenaPillar.h"
#include "Game/DBDAssets.h"

#include "Characters/AurenCharacter.h"
#include "Components/CapsuleComponent.h"
#include "Components/DawnLightComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
	const FLinearColor PillarGold(1.0f, 0.82f, 0.48f);
	const FLinearColor PillarDark(0.35f, 0.22f, 0.55f);
}

ADBDArenaPillar::ADBDArenaPillar()
{
	PrimaryActorTick.bCanEverTick = false;

	Area = CreateDefaultSubobject<USphereComponent>(TEXT("Area"));
	SetRootComponent(Area);
	Area->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	Area->SetGenerateOverlapEvents(true);

	BeamTarget = CreateDefaultSubobject<UCapsuleComponent>(TEXT("BeamTarget"));
	BeamTarget->SetupAttachment(Area);
	BeamTarget->InitCapsuleSize(120.0f, 400.0f);
	BeamTarget->SetRelativeLocation(FVector(0.0f, 0.0f, 400.0f));
	BeamTarget->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	BeamTarget->SetCollisionResponseToAllChannels(ECR_Ignore);
	BeamTarget->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> Cylinder(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> BeamMat(DBDAssets::GlowMaterialPath);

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
	// Engine cylinder: 100 cm across and tall, centred on its origin.
	Column->SetRelativeScale3D(FVector(0.5f, 0.5f, 40.0f));
	Column->SetRelativeLocation(FVector(0.0f, 0.0f, 2000.0f));

	Glow = CreateDefaultSubobject<UPointLightComponent>(TEXT("Glow"));
	Glow->SetupAttachment(Area);
	Glow->SetRelativeLocation(FVector(0.0f, 0.0f, 200.0f));
	Glow->SetLightColor(PillarGold);
	Glow->SetCastShadows(false);
}

void ADBDArenaPillar::BeginPlay()
{
	Super::BeginPlay();

	Area->SetSphereRadius(Radius);
	Ground->SetRelativeScale3D(FVector(Radius / 50.0f, Radius / 50.0f, 0.02f));
	Ground->SetRelativeLocation(FVector(0.0f, 0.0f, 2.0f));
	Glow->SetAttenuationRadius(Radius * 2.0f);
	ColumnMID = Column->CreateDynamicMaterialInstance(0);
	GroundMID = Ground->CreateDynamicMaterialInstance(0);

	Area->OnComponentBeginOverlap.AddDynamic(this, &ADBDArenaPillar::OnBegin);
	Area->OnComponentEndOverlap.AddDynamic(this, &ADBDArenaPillar::OnEnd);

	TArray<AActor*> Inside;
	Area->UpdateOverlaps();
	Area->GetOverlappingActors(Inside, AAurenCharacter::StaticClass());
	if (Inside.Num() > 0)
	{
		AurenInside = Cast<AAurenCharacter>(Inside[0]);
	}
	UpdateGrace();
	UpdateLook();
}

void ADBDArenaPillar::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	AurenInside.Reset();
	UpdateGrace();   // gives back the Sanctum count if it was holding one
	Super::EndPlay(EndPlayReason);
}

void ADBDArenaPillar::OnBegin(UPrimitiveComponent* Comp, AActor* Other, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& Sweep)
{
	if (AAurenCharacter* Auren = Cast<AAurenCharacter>(Other))
	{
		AurenInside = Auren;
		UpdateGrace();
	}
}

void ADBDArenaPillar::OnEnd(UPrimitiveComponent* Comp, AActor* Other, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (Other && Other == AurenInside.Get())
	{
		AurenInside.Reset();
		UpdateGrace();
	}
}

void ADBDArenaPillar::UpdateGrace()
{
	AAurenCharacter* Auren = AurenInside.Get();
	const bool bWant = bLit && Auren != nullptr;
	if (bWant == bGivingGrace) return;

	// Releasing goes to whoever holds the count, even once AurenInside is cleared.
	AAurenCharacter* Target = bWant ? Auren : GraceHolder.Get();
	if (Target && Target->DawnLight)
	{
		Target->DawnLight->SetInSanctum(bWant);
	}
	GraceHolder = bWant ? Auren : nullptr;
	bGivingGrace = bWant;
}

void ADBDArenaPillar::Extinguish()
{
	if (!bLit) return;
	bLit = false;
	RelightProgress = 0.0f;
	UpdateGrace();
	UpdateLook();
}

void ADBDArenaPillar::Relight()
{
	if (bLit) return;
	bLit = true;
	RelightProgress = 0.0f;
	UpdateGrace();
	UpdateLook();
}

void ADBDArenaPillar::ReceiveBeam(float DeltaSeconds)
{
	if (bLit) return;
	RelightProgress += DeltaSeconds / FMath::Max(RelightSeconds, 0.01f);
	if (RelightProgress >= 1.0f)
	{
		Relight();
		UE_LOG(LogTemp, Display, TEXT("DBDPillar: %s lit again by the Beam"), *GetName());
		return;
	}
	UpdateLook();
}

void ADBDArenaPillar::UpdateLook()
{
	// Lit: shrine gold. Dark: a faint violet ember that warms toward gold as Beam relights it.
	const float T = bLit ? 1.0f : RelightProgress;
	const FLinearColor Color = FMath::Lerp(PillarDark, PillarGold, T);
	if (ColumnMID)
	{
		ColumnMID->SetVectorParameterValue(TEXT("Color"), Color);
		ColumnMID->SetScalarParameterValue(TEXT("Strength"), FMath::Lerp(0.12f, 1.0f, T));
	}
	if (GroundMID)
	{
		GroundMID->SetVectorParameterValue(TEXT("Color"), Color);
		GroundMID->SetScalarParameterValue(TEXT("Strength"), bLit ? 0.15f : 0.0f);
	}
	Glow->SetIntensity(bLit ? 9000.0f : 600.0f * (1.0f + 8.0f * RelightProgress));
	Glow->SetLightColor(Color);
}
