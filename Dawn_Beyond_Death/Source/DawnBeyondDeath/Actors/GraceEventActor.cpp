#include "Actors/GraceEventActor.h"
#include "Characters/DBDCharacterBase.h"
#include "Components/DeathSystemComponent.h"
#include "Kismet/GameplayStatics.h"

AGraceEventActor::AGraceEventActor()
{
	PrimaryActorTick.bCanEverTick = true;
	// Without a root component the actor has no transform: GetActorLocation() stays at the origin
	// wherever it is spawned, so PlayerProximity could never fire.
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Root")));
}

void AGraceEventActor::BeginPlay()
{
	Super::BeginPlay();
}

void AGraceEventActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (bHasFired) return;

	ElapsedSeconds += DeltaTime;
	CheckCondition();
}

void AGraceEventActor::Fire()
{
	if (bHasFired) return;
	bHasFired = true;
	SetActorTickEnabled(false);
	OnGraceEventFired.Broadcast();
	OnGraceFired();
}

void AGraceEventActor::CheckCondition()
{
	switch (TriggerCondition)
	{
	case EGraceTriggerCondition::PlayerProximity:
	{
		AActor* Player = FindPlayer();
		if (!Player) break;
		if (FVector::Dist(GetActorLocation(), Player->GetActorLocation()) <= TriggerThreshold)
		{
			Fire();
		}
		break;
	}

	case EGraceTriggerCondition::DeathCountThreshold:
	{
		AActor* Player = FindPlayer();
		if (!Player) break;
		if (ADBDCharacterBase* Char = Cast<ADBDCharacterBase>(Player))
		{
			UDeathSystemComponent* DS = Char->GetDeathSystem();
			if (DS && DS->DeathCount >= FMath::RoundToInt(TriggerThreshold))
			{
				Fire();
			}
		}
		break;
	}

	case EGraceTriggerCondition::TimeSinceBeginPlay:
		if (ElapsedSeconds >= TriggerThreshold)
		{
			Fire();
		}
		break;
	}
}

AActor* AGraceEventActor::FindPlayer() const
{
	APlayerController* PC = GetWorld() ? GetWorld()->GetFirstPlayerController() : nullptr;
	return PC ? PC->GetPawn() : nullptr;
}
