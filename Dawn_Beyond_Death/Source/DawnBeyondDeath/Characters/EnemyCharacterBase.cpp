#include "Characters/EnemyCharacterBase.h"
#include "Characters/DBDCharacterBase.h"
#include "Components/GraceComponent.h"
#include "Components/DeathSystemComponent.h"
#include "Components/DawnLightComponent.h"

AEnemyCharacterBase::AEnemyCharacterBase()
{
	// Enemies have lower health than the player by default
	MaxHealth = 50.0f;
}

void AEnemyCharacterBase::BeginPlay()
{
	Super::BeginPlay();
}

void AEnemyCharacterBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!IsAlive()) return;

	APlayerController* PC = GetWorld()->GetFirstPlayerController();
	if (!PC) return;
	APawn* Pawn = PC->GetPawn();
	if (!Pawn) return;

	UDawnLightComponent* Light = Pawn->FindComponentByClass<UDawnLightComponent>();
	if (!Light) return;

	// Keep flee state in sync with Auren's current light
	ReactToLight(Light->CurrentLight);

	// Drain Auren's light when close enough
	float Dist = FVector::Dist(GetActorLocation(), Pawn->GetActorLocation());
	if (Dist <= ProximityDrainRadius)
	{
		Light->ConsumeLight(ProximityLightDrainRate * DeltaTime);
	}
}

void AEnemyCharacterBase::ReactToLight(float LightLevel)
{
	bool bShouldFlee = LightLevel >= LightFleeThreshold;
	if (bShouldFlee != bIsFleeing)
	{
		bIsFleeing = bShouldFlee;
		if (bIsFleeing) OnStartFleeing();
		else             OnStopFleeing();
	}
}

void AEnemyCharacterBase::OnDeath_Implementation(AActor* DamageCauser, const FString& Cause)
{
	// Give Grace to the player who defeated this enemy
	if (ADBDCharacterBase* Killer = Cast<ADBDCharacterBase>(DamageCauser))
	{
		if (UGraceComponent* KillerGrace = Killer->GetGraceSystem())
		{
			KillerGrace->AddGrace(GraceOnDefeat);
		}
	}

	// Enemies die without a Liminal window
	if (DeathSystem)
	{
		DeathSystem->TriggerDeath(GetActorLocation());
	}

	SetLifeSpan(3.0f);
}
