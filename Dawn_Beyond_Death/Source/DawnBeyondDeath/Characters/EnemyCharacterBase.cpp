#include "Characters/EnemyCharacterBase.h"
#include "Characters/DBDCharacterBase.h"
#include "Components/GraceComponent.h"
#include "Components/DeathSystemComponent.h"

AEnemyCharacterBase::AEnemyCharacterBase()
{
	// Enemies have lower health than the player by default
	MaxHealth = 50.0f;
}

void AEnemyCharacterBase::BeginPlay()
{
	Super::BeginPlay();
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
