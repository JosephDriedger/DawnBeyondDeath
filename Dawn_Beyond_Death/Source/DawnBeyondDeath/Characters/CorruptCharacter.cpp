#include "Characters/CorruptCharacter.h"
#include "Characters/AurenCharacter.h"
#include "Components/DawnLightComponent.h"
#include "Components/RepentanceComponent.h"
#include "Components/GraceComponent.h"
#include "Components/DeathSystemComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

ACorruptCharacter::ACorruptCharacter()
{
	// Corrupts are slower and heavier than Lurkers
	MaxHealth = 100.0f;
	AttackDamage = 12.0f;
	LightFleeThreshold = 2.0f;          // > 1 = never flees; Corrupts engage regardless of Light level
	ProximityLightDrainRate = 0.01f;    // Half the Lurker rate (GDD §9.3)

	GetCharacterMovement()->MaxWalkSpeed = 300.0f;
}

void ACorruptCharacter::BeginPlay()
{
	Super::BeginPlay();
}

void ACorruptCharacter::SetBeingBeamed(bool bActive)
{
	bBeingBeamed = bActive;
}

void ACorruptCharacter::OnDeath_Implementation(AActor* DamageCauser, const FString& Cause)
{
	// Route to purification or destruction based on whether Beam killed this Corrupt
	if (bBeingBeamed && Cause == TEXT("Beam"))
	{
		ExecutePurification(DamageCauser);
	}
	else
	{
		ExecuteDestruction(DamageCauser);
	}
}

void ACorruptCharacter::ExecutePurification(AActor* DamageCauser)
{
	OnPurificationStarted.Broadcast();

	// Restore light to Auren
	if (AAurenCharacter* Auren = Cast<AAurenCharacter>(DamageCauser))
	{
		if (UDawnLightComponent* Light = Auren->DawnLight)
		{
			Light->RestoreLight(PurificationLightRestore);
		}

		// Increase Repentance
		if (URepentanceComponent* Rep = Auren->GetRepentanceSystem())
		{
			Rep->ResolveRepentance(PurificationRepentanceGain);
		}
	}

	// No Grace given for purification — Grace is unearned, not a reward system
	// Give Grace for defeat (purification counts as a defeat path)
	if (AAurenCharacter* Auren = Cast<AAurenCharacter>(DamageCauser))
	{
		if (UGraceComponent* Grace = Auren->GetGraceSystem())
		{
			Grace->AddGrace(GraceOnDefeat);
		}
	}

	UE_LOG(LogTemp, Log, TEXT("ACorruptCharacter: Purification fired."));

	// Brief delay before despawn to allow VFX to play
	SetLifeSpan(3.0f);
}

void ACorruptCharacter::ExecuteDestruction(AActor* DamageCauser)
{
	OnCorruptDestroyed.Broadcast();

	// Decrease Repentance
	if (AAurenCharacter* Auren = Cast<AAurenCharacter>(DamageCauser))
	{
		if (URepentanceComponent* Rep = Auren->GetRepentanceSystem())
		{
			Rep->AddRepentance(DestructionRepentanceLoss);
		}
	}

	// Grace still given — Corrupts were once Angels
	if (AAurenCharacter* Auren = Cast<AAurenCharacter>(DamageCauser))
	{
		if (UGraceComponent* Grace = Auren->GetGraceSystem())
		{
			Grace->AddGrace(GraceOnDefeat * 0.5f); // Half grace for destruction path
		}
	}

	// Trigger death system for world-state change dispatch
	if (DeathSystem)
	{
		DeathSystem->TriggerDeath(GetActorLocation());
	}

	UE_LOG(LogTemp, Log, TEXT("ACorruptCharacter: Destroyed (not purified)."));
	SetLifeSpan(3.0f);
}
