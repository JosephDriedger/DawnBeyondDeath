#include "Characters/CorruptCharacter.h"
#include "Game/DBDAudio.h"
#include "Characters/AurenCharacter.h"
#include "Components/DawnLightComponent.h"
#include "Components/RepentanceComponent.h"
#include "Components/GraceComponent.h"
#include "Components/DeathSystemComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Anim/DBDAnimInstance.h"
#include "Game/DBDDialogueSubsystem.h"
#include "Game/DBDGameInstance.h"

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

	if (NativeAnim && bStartKneeling)
	{
		GetCharacterMovement()->DisableMovement();
		NativeAnim->PlayClip(TEXT("KneelLoop"));
	}

	if (NativeAnim)
	{
		NativeAnim->OnClipEvent.AddDynamic(this, &ACorruptCharacter::HandleClipEvent);
	}
}

void ACorruptCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Kneeling Corrupts (Veilwood set-pieces) stay put until purified or destroyed - see bStartKneeling.
	if (!IsAlive() || bStartKneeling || bFrozen) return;

	AActor* Player = UpdatePlayerDetection();
	if (!Player) return;

	const FVector ToPlayer = (Player->GetActorLocation() - GetActorLocation()).GetSafeNormal();
	const float Dist = FVector::Dist(GetActorLocation(), Player->GetActorLocation());

	if (Dist <= MeleeRange)
	{
		SetActorRotation(ToPlayer.Rotation());
		if (!bAttackOnCooldown && !(NativeAnim && NativeAnim->IsPlaying(TEXT("Attack"))))
		{
			StartAttack(Player);
		}
	}
	else
	{
		AddMovementInput(ToPlayer);
	}
}

float ACorruptCharacter::PlayAttackAnimation()
{
	return NativeAnim ? NativeAnim->PlayClip(TEXT("Attack")) : 0.0f;
}

void ACorruptCharacter::StartAttack(AActor* Player)
{
	AttackTarget = Player;
	bAttackOnCooldown = true;
	DBDAudio::PlayAt(this, TEXT("Corrupt_Moan"), GetActorLocation(), 0.7f);

	const float AnimDuration = PlayAttackAnimation();
	GetWorld()->GetTimerManager().SetTimer(
		AttackCooldownTimer, this, &ACorruptCharacter::ResetAttackCooldown,
		FMath::Max(AttackCooldownSeconds, AnimDuration), false);
}

void ACorruptCharacter::ResetAttackCooldown()
{
	bAttackOnCooldown = false;
}

void ACorruptCharacter::HandleClipEvent(FName ClipName, FName EventName)
{
	if (ClipName != TEXT("Attack") || EventName != TEXT("Strike")) return;

	AActor* Target = AttackTarget.Get();
	AttackTarget.Reset();
	if (!Target) return;

	if (FVector::Dist(GetActorLocation(), Target->GetActorLocation()) > MeleeRange * 1.3f) return;

	if (ADBDCharacterBase* PlayerChar = Cast<ADBDCharacterBase>(Target))
	{
		PlayerChar->ApplyDamage(AttackDamage, this, TEXT("CorruptClaw"));
	}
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
	DBDAudio::PlayAt(this, TEXT("Beam_Purify"), GetActorLocation());

	// The light takes hold: it rises from its knees, the armour turning to gold (material driven by the purification event)
	float PurifyLength = 3.0f;
	if (NativeAnim)
	{
		NativeAnim->ClearLatch();
		PurifyLength = NativeAnim->PlayClip(TEXT("Purify"));
	}

	// The armour turns gold from the feet up while it rises (the Purify clip: light rises at 1.6 s, standing at 3.4 s)
	BeginRestoration(FMath::Max(1.5f, PurifyLength - 1.8f), 0.9f);

	if (UDBDGameInstance* GI = Cast<UDBDGameInstance>(GetGameInstance()))
	{
		GI->RegisterCorruptPurified();
		GI->RegisterStoryBeatFired(StoryId);      // a placed Corrupt is freed once (StoryId)
	}

	// Restore light to Auren
	if (AAurenCharacter* Auren = Cast<AAurenCharacter>(DamageCauser))
	{
		if (UDawnLightComponent* Light = Auren->DawnLight)
		{
			Light->RestoreLight(PurificationLightRestore);
		}

		// Increase Repentance — mercy carries weight (GDD §9.3)
		if (URepentanceComponent* Rep = Auren->GetRepentanceSystem())
		{
			Rep->AddRepentance(PurificationRepentanceGain);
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

	// DIALOGUE.md 2.2/2.3 - the wind-through-wings caption and Soren's line, first purification only. Soren's line waits
	// until he has spoken at the Kneeling Grove (his first words, STORY.md Scene 9): a Corrupt freed off the road before
	// it must not put words in his mouth first.
	if (UGameInstance* GI = GetGameInstance())
	{
		if (UDBDDialogueSubsystem* Dialogue = GI->GetSubsystem<UDBDDialogueSubsystem>())
		{
			Dialogue->TriggerLine(TEXT("Veil.Restore.01"), -1.0f, this);
			const UDBDGameInstance* DBDGI = Cast<UDBDGameInstance>(GI);
			if (DBDGI && DBDGI->HasStoryBeatFired(TEXT("Veil.SorenIntervenes")))
			{
				Dialogue->TriggerLine(TEXT("Veil.Soren.02"));
			}
		}
	}

	UE_LOG(LogTemp, Log, TEXT("ACorruptCharacter: Purification fired."));

	// Stays until the rising animation has played out
	SetLifeSpan(FMath::Max(3.0f, PurifyLength + 1.5f));
}

void ACorruptCharacter::ExecuteDestruction(AActor* DamageCauser)
{
	OnCorruptDestroyed.Broadcast();
	DBDAudio::PlayAt(this, TEXT("Corrupt_Destroy"), GetActorLocation());

	if (UDBDGameInstance* GI = Cast<UDBDGameInstance>(GetGameInstance()))
	{
		GI->RegisterCorruptDestroyed();
		GI->RegisterStoryBeatFired(StoryId);      // ...or ended once
	}

	// Decrease Repentance — threat removed
	if (AAurenCharacter* Auren = Cast<AAurenCharacter>(DamageCauser))
	{
		if (URepentanceComponent* Rep = Auren->GetRepentanceSystem())
		{
			Rep->ResolveRepentance(DestructionRepentanceLoss);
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
	float Life = 3.0f;
	if (NativeAnim)
	{
		Life = FMath::Max(Life, NativeAnim->PlayClip(TEXT("Death")) + 0.6f);
	}
	SetLifeSpan(Life);
}
