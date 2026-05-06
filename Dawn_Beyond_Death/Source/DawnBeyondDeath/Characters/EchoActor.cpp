#include "Characters/EchoActor.h"
#include "Components/SkeletalMeshComponent.h"
#include "Kismet/GameplayStatics.h"

AEchoActor::AEchoActor()
{
	PrimaryActorTick.bCanEverTick = true;

	GhostMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("GhostMesh"));
	SetRootComponent(GhostMesh);
}

void AEchoActor::BeginPlay()
{
	Super::BeginPlay();
}

void AEchoActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (LifespanSeconds > 0.0f)
	{
		ElapsedSeconds += DeltaTime;
		if (ElapsedSeconds >= LifespanSeconds)
		{
			Destroy();
			return;
		}
	}

	if (ProximityRadius > 0.0f)
	{
		CheckPlayerProximity();
	}
}

void AEchoActor::Initialize(const FEchoRecord& Record)
{
	SourceRecord = Record;
	SetActorLocation(Record.WorldLocation);
	SetActorRotation(Record.WorldRotation);
}

float AEchoActor::TakeDamage(float DamageAmount, const FDamageEvent& DamageEvent,
	AController* EventInstigator, AActor* DamageCauser)
{
	return 0.0f;
}

void AEchoActor::CheckPlayerProximity()
{
	APawn* Player = UGameplayStatics::GetPlayerPawn(this, 0);
	if (!Player) return;

	float Distance = FVector::Dist(GetActorLocation(), Player->GetActorLocation());
	bool bNearNow = Distance <= ProximityRadius;

	if (bNearNow && !bPlayerInProximity)
	{
		bPlayerInProximity = true;
		OnPlayerApproached.Broadcast(Distance);
	}
	else if (!bNearNow && bPlayerInProximity)
	{
		bPlayerInProximity = false;
		OnPlayerLeft.Broadcast(Distance);
	}
}
