#include "Components/DeathSystemComponent.h"
#include "EngineUtils.h"
#include "World/DBDRegionActor.h"

UDeathSystemComponent::UDeathSystemComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UDeathSystemComponent::BeginPlay()
{
	Super::BeginPlay();
	if (AActor* Owner = GetOwner())
	{
		SpawnLocation = Owner->GetActorLocation();
	}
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

	// Teleport to last shrine, or back to spawn if no shrine touched yet
	FVector ReturnLocation = LastShrineLocation.IsZero() ? SpawnLocation : LastShrineLocation;
	if (ReturnLocation.IsZero())
	{
		UE_LOG(LogTemp, Warning, TEXT("DeathSystem: ReturnLocation is zero — check PlayerStart in level"));
	}
	if (AActor* Owner = GetOwner())
	{
		// The shrine may be far from where he fell, in chunks that have been unloaded: have the ground there first.
		for (TActorIterator<ADBDRegionActor> It(GetWorld()); It; ++It)
		{
			It->EnsureGroundAt(ReturnLocation);
		}
		Owner->SetActorLocation(ReturnLocation, false, nullptr, ETeleportType::TeleportPhysics);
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
