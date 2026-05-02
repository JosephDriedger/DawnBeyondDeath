#include "Characters/DBDCharacterBase.h"
#include "Components/DeathSystemComponent.h"
#include "Components/GraceComponent.h"
#include "Components/EchoComponent.h"
#include "Components/RepentanceComponent.h"

ADBDCharacterBase::ADBDCharacterBase()
{
	PrimaryActorTick.bCanEverTick = true;

	DeathSystem     = CreateDefaultSubobject<UDeathSystemComponent>(TEXT("DeathSystem"));
	GraceSystem     = CreateDefaultSubobject<UGraceComponent>(TEXT("GraceSystem"));
	EchoSystem      = CreateDefaultSubobject<UEchoComponent>(TEXT("EchoSystem"));
	RepentanceSystem = CreateDefaultSubobject<URepentanceComponent>(TEXT("RepentanceSystem"));
}

void ADBDCharacterBase::BeginPlay()
{
	Super::BeginPlay();
	CurrentHealth = MaxHealth;
}

void ADBDCharacterBase::ApplyDamage(float Amount, AActor* DamageCauser, const FString& DamageCause)
{
	if (!DeathSystem->IsAlive()) return;

	CurrentHealth = FMath::Max(0.0f, CurrentHealth - Amount);

	if (CurrentHealth <= 0.0f)
	{
		OnDeath(DamageCauser, DamageCause);
	}
}

void ADBDCharacterBase::Heal(float Amount)
{
	CurrentHealth = FMath::Min(MaxHealth, CurrentHealth + Amount);
}

void ADBDCharacterBase::OnDeath_Implementation(AActor* DamageCauser, const FString& Cause)
{
	// Record echo at death location
	EchoSystem->RecordDeathEcho(
		GetActorLocation(),
		GetActorRotation(),
		DeathSystem->DeathCount,
		Cause
	);

	// Enter liminal death state
	DeathSystem->TriggerDeath(GetActorLocation());

	// Add repentance weight
	RepentanceSystem->AddRepentance(RepentanceSystem->RepentancePerDeath);
}
