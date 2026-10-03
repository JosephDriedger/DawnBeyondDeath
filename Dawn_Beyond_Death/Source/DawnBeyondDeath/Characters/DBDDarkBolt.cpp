#include "Characters/DBDDarkBolt.h"

#include "Characters/AurenCharacter.h"
#include "Components/PointLightComponent.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "EngineUtils.h"
#include "Game/DBDAudio.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"

ADBDDarkBolt::ADBDDarkBolt()
{
	PrimaryActorTick.bCanEverTick = true;

	Hit = CreateDefaultSubobject<USphereComponent>(TEXT("Hit"));
	SetRootComponent(Hit);
	Hit->SetSphereRadius(32.0f);
	Hit->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	Hit->SetGenerateOverlapEvents(true);

	Orb = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Orb"));
	Orb->SetupAttachment(Hit);
	Orb->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Orb->SetCastShadow(false);
	Orb->SetRelativeScale3D(FVector(0.5f));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Sphere(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	if (Sphere.Succeeded()) Orb->SetStaticMesh(Sphere.Object);

	Glow = CreateDefaultSubobject<UPointLightComponent>(TEXT("Glow"));
	Glow->SetupAttachment(Hit);
	Glow->SetCastShadows(false);
	Glow->SetLightColor(FLinearColor(0.55f, 0.3f, 1.0f));
	Glow->SetIntensityUnits(ELightUnits::Lumens);
	Glow->SetIntensity(500.0f);
	Glow->SetAttenuationRadius(450.0f);
}

void ADBDDarkBolt::BeginPlay()
{
	Super::BeginPlay();
	if (UMaterialInterface* GlowBase = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/World/Materials/M_DBD_Beam.M_DBD_Beam")))
	{
		UMaterialInstanceDynamic* MID = UMaterialInstanceDynamic::Create(GlowBase, this);
		MID->SetVectorParameterValue(TEXT("Color"), FLinearColor(0.55f, 0.28f, 1.0f));
		MID->SetScalarParameterValue(TEXT("Strength"), 2.5f);
		Orb->SetMaterial(0, MID);
	}
	Hit->OnComponentBeginOverlap.AddDynamic(this, &ADBDDarkBolt::OnOverlapBegin);
	Direction = Direction.GetSafeNormal();
}

void ADBDDarkBolt::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	Age += DeltaTime;
	if (Age >= LifeSeconds)
	{
		Destroy();
		return;
	}

	const FVector From = GetActorLocation();
	const FVector To = From + Direction * Speed * DeltaTime;

	// The world stops it.
	FHitResult WorldHit;
	FCollisionQueryParams Params(SCENE_QUERY_STAT(DBDDarkBolt), false, this);
	if (GetWorld()->LineTraceSingleByObjectType(WorldHit, From, To, FCollisionObjectQueryParams(ECC_WorldStatic), Params))
	{
		Destroy();
		return;
	}
	SetActorLocation(To);
}

void ADBDDarkBolt::OnOverlapBegin(UPrimitiveComponent* Comp, AActor* Other, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& Sweep)
{
	if (AAurenCharacter* Auren = Cast<AAurenCharacter>(Other))
	{
		Auren->ApplyDamage(Damage, GetOwner() ? GetOwner() : this, TEXT("LurkerSpit"));
		Destroy();
	}
}

int32 ADBDDarkBolt::PopAround(UWorld* World, const FVector& Centre, float Radius)
{
	if (!World) return 0;
	int32 Count = 0;
	for (TActorIterator<ADBDDarkBolt> It(World); It; ++It)
	{
		if (FVector::Dist(It->GetActorLocation(), Centre) <= Radius)
		{
			DBDAudio::PlayAt(World, TEXT("Bolt_Break"), It->GetActorLocation(), 0.8f);
			It->Destroy();
			++Count;
		}
	}
	return Count;
}
