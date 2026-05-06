#include "Components/EchoComponent.h"
#include "Characters/EchoActor.h"
#include "UObject/ConstructorHelpers.h"

UEchoComponent::UEchoComponent()
{
	PrimaryComponentTick.bCanEverTick = false;

	static ConstructorHelpers::FClassFinder<AActor> EchoActorBP(TEXT("/Game/Characters/Echo/BP_EchoActor"));
	if (EchoActorBP.Succeeded())
	{
		EchoActorClass = EchoActorBP.Class;
	}
}

void UEchoComponent::BeginPlay()
{
	Super::BeginPlay();
}

void UEchoComponent::RecordDeathEcho(FVector Location, FRotator Rotation, int32 DeathIndex, const FString& Cause)
{
	FEchoRecord Record;
	Record.WorldLocation = Location;
	Record.WorldRotation = Rotation;
	Record.Timestamp     = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.0f;
	Record.DeathIndex    = DeathIndex;
	Record.Cause         = Cause;

	Echoes.Add(Record);

	while (Echoes.Num() > MaxEchoes)
	{
		Echoes.RemoveAt(0);
	}

	SpawnEchoForRecord(Record);
	OnEchoRecorded.Broadcast(Record);
}

bool UEchoComponent::GetLatestEcho(FEchoRecord& OutEcho) const
{
	if (Echoes.IsEmpty()) return false;
	OutEcho = Echoes.Last();
	return true;
}

void UEchoComponent::ClearEchoes()
{
	for (AEchoActor* Echo : SpawnedEchoes)
	{
		if (IsValid(Echo))
		{
			Echo->Destroy();
		}
	}
	SpawnedEchoes.Empty();
	Echoes.Empty();
}

AEchoActor* UEchoComponent::SpawnEchoForRecord(const FEchoRecord& Record)
{
	if (!EchoActorClass || !GetWorld()) return nullptr;

	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	AActor* SpawnedActor = GetWorld()->SpawnActor<AActor>(
		EchoActorClass, Record.WorldLocation, Record.WorldRotation, Params);
	AEchoActor* Echo = Cast<AEchoActor>(SpawnedActor);

	if (IsValid(Echo))
	{
		Echo->Initialize(Record);
		SpawnedEchoes.Add(Echo);
	}

	return Echo;
}
