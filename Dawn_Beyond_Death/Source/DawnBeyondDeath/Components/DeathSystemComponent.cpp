#include "Components/DeathSystemComponent.h"

UDeathSystemComponent::UDeathSystemComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UDeathSystemComponent::BeginPlay()
{
	Super::BeginPlay();
}

void UDeathSystemComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (DeathState == EDeathState::Liminal)
	{
		LiminalTimeRemaining -= DeltaTime;
		if (LiminalTimeRemaining <= 0.0f)
		{
			// Liminal window closed — true departure
			SetDeathState(EDeathState::Departed);
		}
	}
}

void UDeathSystemComponent::TriggerDeath(FVector DeathLocation)
{
	if (DeathState != EDeathState::Alive) return;

	DeathCount++;
	OnDeathCountChanged.Broadcast(DeathCount);
	LiminalTimeRemaining = LiminalWindowSeconds;
	SetDeathState(EDeathState::Liminal);
}

bool UDeathSystemComponent::AcceptGrace()
{
	if (DeathState != EDeathState::Liminal) return false;

	SetDeathState(EDeathState::Returning);

	// Teleport to last shrine
	if (AActor* Owner = GetOwner())
	{
		Owner->SetActorLocation(LastShrineLocation);
	}

	SetDeathState(EDeathState::Alive);
	return true;
}

void UDeathSystemComponent::SetShrineLocation(FVector Location)
{
	LastShrineLocation = Location;
}

void UDeathSystemComponent::SetDeathState(EDeathState NewState)
{
	if (DeathState == NewState) return;
	DeathState = NewState;
	OnDeathStateChanged.Broadcast(NewState);
}
