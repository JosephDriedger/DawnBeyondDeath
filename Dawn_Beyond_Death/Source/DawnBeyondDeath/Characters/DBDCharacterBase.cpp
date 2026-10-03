#include "Characters/DBDCharacterBase.h"
#include "Game/DBDAssets.h"
#include "Components/DeathSystemComponent.h"
#include "Components/GraceComponent.h"
#include "Components/EchoComponent.h"
#include "Components/RepentanceComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"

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

void ADBDCharacterBase::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (RestoreDelayLeft < 0.0f) return;
	if (RestoreDelayLeft > 0.0f)
	{
		RestoreDelayLeft -= DeltaSeconds;
		return;
	}
	RestoreAlpha = FMath::Min(1.0f, RestoreAlpha + DeltaSeconds / FMath::Max(RestoreSeconds, 0.05f));
	if (RestoreMID)
	{
		RestoreMID->SetScalarParameterValue(TEXT("Restoration"), RestoreAlpha);
	}
	if (RestoreAlpha >= 1.0f)
	{
		RestoreDelayLeft = -1.0f;
	}
}

void ADBDCharacterBase::BeginRestoration(float Seconds, float Delay)
{
	if (!RestoreMID)
	{
		UMaterialInterface* Base = LoadObject<UMaterialInterface>(nullptr, DBDAssets::RestoreMaterialPath);
		if (!Base || !GetMesh()) return;
		RestoreMID = UMaterialInstanceDynamic::Create(Base, this);
		RestoreMID->SetScalarParameterValue(TEXT("Restoration"), 0.0f);
		// Overlay: drawn over whatever material each part has, so every character can use it.
		GetMesh()->SetOverlayMaterial(RestoreMID);
	}
	RestoreSeconds = Seconds;
	RestoreDelayLeft = FMath::Max(Delay, 0.0f);
}

bool ADBDCharacterBase::IsAlive() const
{
	return CurrentHealth > 0.0f && (!DeathSystem || DeathSystem->IsAlive());
}

void ADBDCharacterBase::ApplyDamage(float Amount, AActor* DamageCauser, const FString& DamageCause)
{
	if (!DeathSystem->IsAlive()) return;

	CurrentHealth = FMath::Max(0.0f, CurrentHealth - Amount);

	if (CurrentHealth <= 0.0f)
	{
		OnDeath(DamageCauser, DamageCause);
	}
	else
	{
		OnDamageReceived.Broadcast(Amount, DamageCauser);
	}
}

void ADBDCharacterBase::Heal(float Amount)
{
	CurrentHealth = FMath::Min(MaxHealth, CurrentHealth + Amount);
}

void ADBDCharacterBase::OnDeath_Implementation(AActor* DamageCauser, const FString& Cause)
{
	if (EchoSystem && DeathSystem)
	{
		EchoSystem->RecordDeathEcho(
			GetActorLocation(),
			GetActorRotation(),
			DeathSystem->DeathCount,
			Cause
		);
	}

	if (DeathSystem)
	{
		DeathSystem->TriggerDeath(GetActorLocation());
	}

	if (RepentanceSystem)
	{
		RepentanceSystem->AddRepentance(RepentanceSystem->RepentancePerDeath);
	}
}
