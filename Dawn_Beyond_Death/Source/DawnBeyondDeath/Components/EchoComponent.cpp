#include "Components/EchoComponent.h"

UEchoComponent::UEchoComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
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

	// Drop oldest if over limit
	while (Echoes.Num() > MaxEchoes)
	{
		Echoes.RemoveAt(0);
	}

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
	Echoes.Empty();
}
