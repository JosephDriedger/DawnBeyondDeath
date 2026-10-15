#include "Characters/EnemyCharacterBase.h"
#include "Characters/DBDCharacterBase.h"
#include "Components/GraceComponent.h"
#include "Components/DeathSystemComponent.h"
#include "Components/DawnLightComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"
#include "Anim/DBDAnimInstance.h"

AEnemyCharacterBase::AEnemyCharacterBase()
{
	// Enemies have lower health than the player by default
	MaxHealth = 50.0f;

	// Every enemy is spawned at runtime (region streaming, nests, Soren's calls). The engine
	// default only possesses pawns placed in the level, and without a controller the movement
	// component ignores AddMovementInput - they would stand still forever.
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
}

void AEnemyCharacterBase::BeginPlay()
{
	Super::BeginPlay();
	OnDamageReceived.AddDynamic(this, &AEnemyCharacterBase::OnHit);

	if (bUseNativeAnimation)
	{
		NativeAnim = UDBDAnimLibrary::InstallNativeAnimation(this, GetAnimKind());
	}

	// Staggered, so a chunk's worth of enemies spawned together don't all check in the same frame.
	GetWorldTimerManager().SetTimer(RestTimer, this, &AEnemyCharacterBase::UpdateRest, 0.5f, true, FMath::FRandRange(0.1f, 0.6f));
}

void AEnemyCharacterBase::UpdateRest()
{
	const APawn* Auren = UGameplayStatics::GetPlayerPawn(this, 0);
	if (!Auren || !IsAlive())
	{
		if (bResting) SetResting(false);
		return;
	}
	const float DistSq = FVector::DistSquared(GetActorLocation(), Auren->GetActorLocation());
	if (!bResting && DistSq > FMath::Square(RestDistance) && !GetCharacterMovement()->IsFalling())
	{
		SetResting(true);
	}
	else if (bResting && DistSq < FMath::Square(RestDistance * 0.9f))
	{
		SetResting(false);
	}
}

void AEnemyCharacterBase::SetResting(bool bRest)
{
	bResting = bRest;
	USkeletalMeshComponent* SkelMesh = GetMesh();
	if (bRest)
	{
		GetCharacterMovement()->StopMovementImmediately();     // standing, so the pose it keeps is idle, not mid-stride
		RestedComponents.Reset();
		for (UActorComponent* C : GetComponents())
		{
			if (C && C != SkelMesh && C->IsComponentTickEnabled())
			{
				C->SetComponentTickEnabled(false);
				RestedComponents.Add(C);
			}
		}
		SetActorTickEnabled(false);
		if (AController* C = GetController(); C && C->IsActorTickEnabled())
		{
			C->SetActorTickEnabled(false);
			RestedController = C;
		}
		if (SkelMesh)
		{
			AwakeAnimTickOption = static_cast<uint8>(SkelMesh->VisibilityBasedAnimTickOption);
			SkelMesh->VisibilityBasedAnimTickOption = EVisibilityBasedAnimTickOption::OnlyTickPoseWhenRendered;
		}
	}
	else
	{
		for (const TWeakObjectPtr<UActorComponent>& C : RestedComponents)
		{
			if (C.IsValid()) C->SetComponentTickEnabled(true);
		}
		RestedComponents.Reset();
		SetActorTickEnabled(true);
		if (RestedController.IsValid()) RestedController->SetActorTickEnabled(true);
		RestedController.Reset();
		if (SkelMesh) SkelMesh->VisibilityBasedAnimTickOption = static_cast<EVisibilityBasedAnimTickOption>(AwakeAnimTickOption);
	}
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
	// A sustained beam hurts every frame: each tick of it used to flinch the target and shove it 4 m/s back, so at 280 frames
	// a second the Corrupt was thrown clear of the Beam within a moment, the lock was lost and the Light burned on nothing.
	// Only a blow (a Pulse, a strike) staggers.
	if (Amount < 3.0f) return;

	// A flinch, unless it is mid-attack (the strike is not interrupted)
	if (NativeAnim && !NativeAnim->IsPlaying(TEXT("Attack")))
	{
		NativeAnim->PlayClip(TEXT("Hit"));
	}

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

	float Life = 3.0f;
	if (NativeAnim)
	{
		Life = FMath::Max(Life, NativeAnim->PlayClip(TEXT("Death")) + 0.6f);
	}
	SetLifeSpan(Life);
}
