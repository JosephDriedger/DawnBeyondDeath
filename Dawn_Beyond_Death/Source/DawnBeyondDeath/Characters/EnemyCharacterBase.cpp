#include "Characters/EnemyCharacterBase.h"
#include "Characters/DBDCharacterBase.h"
#include "Components/GraceComponent.h"
#include "Components/DeathSystemComponent.h"
#include "Components/DawnLightComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

AEnemyCharacterBase::AEnemyCharacterBase()
{
	// Enemies have lower health than the player by default
	MaxHealth = 50.0f;
}

void AEnemyCharacterBase::BeginPlay()
{
	Super::BeginPlay();
	OnDamageReceived.AddDynamic(this, &AEnemyCharacterBase::OnHit);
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

	// Sanctuary and shrines are absolute — darkness cannot enter where grace is present
	const bool bAurenInSanctuary = Light->bIsAtShrine;
	CachedPlayerLightNormalized = bAurenInSanctuary ? 1.0f : Light->GetLightNormalized();

	ReactToLight(bAurenInSanctuary ? Light->MaxLight : Light->CurrentLight);

	// No proximity drain inside a sanctuary
	float Dist = FVector::Dist(GetActorLocation(), Pawn->GetActorLocation());
	if (!bAurenInSanctuary && Dist <= ProximityDrainRadius)
	{
		Light->ConsumeLight(ProximityLightDrainRate * DeltaTime);
	}
}

void AEnemyCharacterBase::OnHit(float Amount, AActor* DamageCauser)
{
	if (!DamageCauser) return;

	// Stagger toward the hit source so the player can see damage land
	FVector KnockDir = (GetActorLocation() - DamageCauser->GetActorLocation()).GetSafeNormal();
	KnockDir.Z = 0.2f; // slight upward component
	GetCharacterMovement()->AddImpulse(KnockDir * 400.f, /*bVelocityChange=*/true);
}

AActor* AEnemyCharacterBase::UpdatePlayerDetection()
{
	APlayerController* PC = GetWorld()->GetFirstPlayerController();
	if (!PC) { bPlayerDetected = false; return nullptr; }
	APawn* Pawn = PC->GetPawn();
	if (!Pawn) { bPlayerDetected = false; return nullptr; }

	float Dist = FVector::Dist(GetActorLocation(), Pawn->GetActorLocation());

	// Acquire range scales with Auren's light: bright = visible farther, dim = only sensed up close
	float AcquireRange = FMath::Lerp(MinDetectionRange, DetectionRadius, CachedPlayerLightNormalized);
	// Lose range is fixed so detected targets aren't instantly forgotten when they step just past the threshold
	float LoseRange = DetectionRadius * 1.5f;

	if (!bPlayerDetected)
	{
		if (Dist <= AcquireRange)
			bPlayerDetected = true;
	}
	else
	{
		if (Dist > LoseRange)
			bPlayerDetected = false;
	}

	return bPlayerDetected ? Pawn : nullptr;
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
