#include "Characters/LurkerCharacter.h"
#include "Game/DBDAudio.h"
#include "Components/DeathSystemComponent.h"
#include "Components/GraceComponent.h"
#include "Characters/DBDCharacterBase.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"
#include "Anim/DBDAnimInstance.h"

ALurkerCharacter::ALurkerCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	// Fast, fragile
	MaxHealth           = 30.0f;
	AttackDamage        = 5.0f;
	LightFleeThreshold  = 0.60f; // GDD §8.2: repelled when Light > 60%
	GraceOnDefeat       = 5.0f;

	GetCharacterMovement()->MaxWalkSpeed = 400.0f;
}

void ALurkerCharacter::BeginPlay()
{
	Super::BeginPlay();
	PickNewPatrolTarget();
}

void ALurkerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!IsAlive() || bFrozen) return;

	AActor* Player = UpdatePlayerDetection();

	if (!Player)
	{
		LurkerState = ELurkerState::Patrol;
		TickPatrol(DeltaTime);
		return;
	}

	float DistToPlayer = FVector::Dist(GetActorLocation(), Player->GetActorLocation());

	if (bIsFleeing)
	{
		// Repelled by light — back off to StandoffDistance
		LurkerState = ELurkerState::Patrol;
		if (DistToPlayer < StandoffDistance)
		{
			FVector AwayDir = (GetActorLocation() - Player->GetActorLocation()).GetSafeNormal();
			AddMovementInput(AwayDir);
		}
		return;
	}

	// Not fleeing — hunt and lunge
	if (DistToPlayer < LungeDistance)
	{
		if (!bLungeOnCooldown)
		{
			DoLunge(Player);
		}
		else
		{
			// On cooldown — hold close, face player
			FVector ToPlayer = (Player->GetActorLocation() - GetActorLocation()).GetSafeNormal();
			SetActorRotation(ToPlayer.Rotation());
		}
	}
	else
	{
		// Close the gap to lunge range
		LurkerState = ELurkerState::Standoff;
		TickStandoff(DeltaTime, Player);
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
	float Dist = FVector::Dist(GetActorLocation(), Player->GetActorLocation());
	FVector ToPlayer = (Player->GetActorLocation() - GetActorLocation()).GetSafeNormal();
	SetActorRotation(ToPlayer.Rotation());

	// Creep inward from standoff ring toward lunge range — don't sprint straight in
	float CloseThreshold = LungeDistance + 120.0f; // start slowing near lunge range
	if (Dist > CloseThreshold)
	{
		AddMovementInput(ToPlayer * 0.65f);
	}
	else
	{
		// Slow stalk inside the close zone
		AddMovementInput(ToPlayer * 0.3f);
	}
}

void ALurkerCharacter::DoLunge(AActor* Player)
{
	if (bLungeOnCooldown) return;

	LurkerState = ELurkerState::Lunge;
	DBDAudio::PlayAt(this, TEXT("Lurker_Lunge"), GetActorLocation(), 0.8f, FMath::RandRange(0.9f, 1.1f));
	LungeTarget = Player;

	FVector LungeDir = (Player->GetActorLocation() - GetActorLocation()).GetSafeNormal();
	LaunchCharacter(LungeDir * LungeImpulse, true, true);

	bIsLunging = true;
	bLungeOnCooldown = true;

	// Play attack montage directly — don't rely on ABP polling bIsLunging
	float AnimDuration = 0.55f;
	if (NativeAnim)
	{
		const float Length = NativeAnim->PlayClip(TEXT("Attack"));
		if (Length > 0.0f) AnimDuration = Length;
	}
	else if (AttackMontage)
	{
		float Played = PlayAnimMontage(AttackMontage);
		if (Played > 0.0f) AnimDuration = Played;
	}

	GetWorld()->GetTimerManager().SetTimer(
		LungeHitTimer, this, &ALurkerCharacter::CheckLungeHit, 0.25f, false);
	GetWorld()->GetTimerManager().SetTimer(
		LungeAnimTimer, this, &ALurkerCharacter::ClearLungeAnim, AnimDuration, false);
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

void ALurkerCharacter::ClearLungeAnim()
{
	bIsLunging = false;
}

void ALurkerCharacter::ResetLungeCooldown()
{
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
	LurkerState = ELurkerState::Patrol;
	GetCharacterMovement()->MaxWalkSpeed = 600.0f; // Sprint away
}

void ALurkerCharacter::OnStopFleeing_Implementation()
{
	GetCharacterMovement()->MaxWalkSpeed = 450.0f;
}

void ALurkerCharacter::OnDeath_Implementation(AActor* DamageCauser, const FString& Cause)
{
	DBDAudio::PlayAt(this, TEXT("Lurker_Die"), GetActorLocation(), 0.8f, FMath::RandRange(0.9f, 1.1f));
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

	float Life = 2.0f;
	if (NativeAnim)
	{
		Life = FMath::Max(Life, NativeAnim->PlayClip(TEXT("Death")) + 0.5f);
	}
	SetLifeSpan(Life);
}

