#include "Characters/LurkerCharacter.h"
#include "Components/DeathSystemComponent.h"
#include "Components/GraceComponent.h"
#include "Characters/DBDCharacterBase.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

ALurkerCharacter::ALurkerCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	// Fast, fragile
	MaxHealth           = 30.0f;
	AttackDamage        = 10.0f;
	LightFleeThreshold  = 0.70f; // Flees when Auren's light > 70%
	GraceOnDefeat       = 5.0f;

	GetCharacterMovement()->MaxWalkSpeed = 450.0f;
}

void ALurkerCharacter::BeginPlay()
{
	Super::BeginPlay();
	PickNewPatrolTarget();
}

void ALurkerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!IsAlive()) return;

	AActor* Player = FindPlayer();

	if (!Player)
	{
		State = ELurkerState::Patrol;
		TickPatrol(DeltaTime);
		return;
	}

	float DistToPlayer = FVector::Dist(GetActorLocation(), Player->GetActorLocation());

	if (bIsFleeing)
	{
		// Flee — move away from player
		FVector AwayDir = (GetActorLocation() - Player->GetActorLocation()).GetSafeNormal();
		AddMovementInput(AwayDir);
		State = ELurkerState::Patrol;
		return;
	}

	// Not fleeing — either standoff or lunge
	if (DistToPlayer < LungeDistance && !bLungeOnCooldown)
	{
		DoLunge(Player);
	}
	else if (DistToPlayer > StandoffDistance)
	{
		// Move toward player until at standoff distance
		State = ELurkerState::Standoff;
		TickStandoff(DeltaTime, Player);
	}
	else
	{
		// Within standoff zone — hold position, face player
		FVector ToPlayer = (Player->GetActorLocation() - GetActorLocation()).GetSafeNormal();
		SetActorRotation(ToPlayer.Rotation());
	}
}

void ALurkerCharacter::TickPatrol(float DeltaTime)
{
	float DistToTarget = FVector::Dist(GetActorLocation(), PatrolTarget);
	if (DistToTarget < 100.0f)
	{
		PickNewPatrolTarget();
	}

	FVector Dir = (PatrolTarget - GetActorLocation()).GetSafeNormal();
	AddMovementInput(Dir * 0.5f); // Patrol at half speed
}

void ALurkerCharacter::TickStandoff(float DeltaTime, AActor* Player)
{
	FVector ToPlayer = (Player->GetActorLocation() - GetActorLocation()).GetSafeNormal();
	AddMovementInput(ToPlayer);
	SetActorRotation(ToPlayer.Rotation());
}

void ALurkerCharacter::DoLunge(AActor* Player)
{
	if (bLungeOnCooldown) return;

	State = ELurkerState::Lunge;
	LungeTarget = Player;

	FVector LungeDir = (Player->GetActorLocation() - GetActorLocation()).GetSafeNormal();
	LaunchCharacter(LungeDir * LungeImpulse, true, true);

	bIsLunging = true;
	bLungeOnCooldown = true;

	// Check for contact after brief travel time
	GetWorld()->GetTimerManager().SetTimer(
		LungeHitTimer, this, &ALurkerCharacter::CheckLungeHit, 0.25f, false);
	GetWorld()->GetTimerManager().SetTimer(
		LungeCooldownTimer, this, &ALurkerCharacter::ResetLungeCooldown, LungeCooldown, false);
}

void ALurkerCharacter::CheckLungeHit()
{
	if (!LungeTarget.IsValid()) return;

	AActor* Player = LungeTarget.Get();
	if (FVector::Dist(GetActorLocation(), Player->GetActorLocation()) < LungeDistance)
	{
		if (ADBDCharacterBase* PlayerChar = Cast<ADBDCharacterBase>(Player))
		{
			PlayerChar->ApplyDamage(AttackDamage, this, TEXT("LurkerLunge"));
		}
	}
	LungeTarget.Reset();
}

void ALurkerCharacter::ResetLungeCooldown()
{
	bIsLunging = false;
	bLungeOnCooldown = false;
}

void ALurkerCharacter::PickNewPatrolTarget()
{
	FVector Origin = GetActorLocation();
	float Angle    = FMath::RandRange(0.0f, 360.0f);
	float Dist     = FMath::RandRange(200.0f, PatrolRadius);
	PatrolTarget   = Origin + FVector(
		FMath::Cos(FMath::DegreesToRadians(Angle)) * Dist,
		FMath::Sin(FMath::DegreesToRadians(Angle)) * Dist,
		0.0f);
}

void ALurkerCharacter::OnStartFleeing_Implementation()
{
	State = ELurkerState::Patrol;
	GetCharacterMovement()->MaxWalkSpeed = 600.0f; // Sprint away
}

void ALurkerCharacter::OnStopFleeing_Implementation()
{
	GetCharacterMovement()->MaxWalkSpeed = 450.0f;
}

void ALurkerCharacter::OnDeath_Implementation(AActor* DamageCauser, const FString& Cause)
{
	// Give Grace to Auren
	if (ADBDCharacterBase* Killer = Cast<ADBDCharacterBase>(DamageCauser))
	{
		if (UGraceComponent* Grace = Killer->GetGraceSystem())
		{
			Grace->AddGrace(GraceOnDefeat);
		}
	}

	// Lurkers dissolve — no Liminal window, no purification
	if (DeathSystem)
	{
		DeathSystem->TriggerDeath(GetActorLocation());
	}

	SetLifeSpan(2.0f);
}

AActor* ALurkerCharacter::FindPlayer() const
{
	APlayerController* PC = GetWorld()->GetFirstPlayerController();
	if (!PC) return nullptr;

	APawn* Pawn = PC->GetPawn();
	if (!Pawn) return nullptr;

	// Only detect within detection radius
	if (FVector::Dist(GetActorLocation(), Pawn->GetActorLocation()) > DetectionRadius)
		return nullptr;

	return Pawn;
}
