#include "Characters/SorenCharacter.h"
#include "Game/DBDDialogueSubsystem.h"
#include "Game/DBDAssets.h"
#include "Game/DBDAudio.h"

#include "Anim/DBDAnimInstance.h"
#include "Characters/AurenCharacter.h"
#include "Characters/LurkerCharacter.h"
#include "Components/CapsuleComponent.h"
#include "Components/DawnLightComponent.h"
#include "Components/DeathSystemComponent.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"
#include "TimerManager.h"
#include "World/DBDArenaPillar.h"
#include "World/DBDRegionActor.h"
#include "World/DBDWrathRing.h"

namespace
{
	// Clip timings from Tools/anim/clips_soren.py - hits are timed from these rather than from
	// anim notifies, so the fight doesn't depend on the clips' events arriving.
	constexpr float StrikeHitTime = 0.36f;
	constexpr float StrikeClipLength = 0.90f;
	constexpr float WrathReleaseTime = 1.42f;
	constexpr float WrathClipLength = 2.40f;
}

static TAutoConsoleVariable<int32> CVarDBDSorenOldRules(
	TEXT("dbd.SorenOldRules"), 0, TEXT("1 puts out the pillar nearest Auren wherever he is, and gives no Light at the phase breaks (the fight as it was); for comparing the two in tests."), ECVF_Default);

ASorenCharacter::ASorenCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	// A third of this is one phase (900): half a minute of the Beam on him, which Light does not allow in one go - Auren
	// has to fall back to a pillar and come again. Beam does 30/s, Pulse up to 20 a hit (more with mercy). It was 900 in all and
	// the whole fight lasted two minutes.
	MaxHealth = 2700.0f;
	CurrentHealth = 2700.0f;

	GetCharacterMovement()->MaxWalkSpeed = 350.0f;

	// The rigs are all exported the same way: feet at the mesh origin, facing +Y. BP_Auren, BP_Corrupt
	// and BP_Lurker set this offset; BP_Soren never did, so he floated a capsule-half above the ground
	// and showed his side to whatever he faced.
	GetMesh()->SetRelativeLocationAndRotation(FVector(0.0f, 0.0f, -GetCapsuleComponent()->GetUnscaledCapsuleHalfHeight()), FRotator(0.0f, -90.0f, 0.0f));

	// Spawned at runtime by ADBDSorenAppearScene: needs a controller to walk (see AEnemyCharacterBase).
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

	// Phase 1 learns him; phase 2 adds Wrath and Lurkers; phase 3 takes the light away.
	FSorenPhaseTuning P1;
	P1.WalkSpeed = 260.0f;
	P1.StrikeCooldown = 2.4f;

	FSorenPhaseTuning P2;
	P2.WalkSpeed = 340.0f;
	P2.StrikeCooldown = 2.0f;
	P2.WrathCooldown = 9.0f;
	P2.LurkerPack = 3;

	FSorenPhaseTuning P3;
	P3.WalkSpeed = 400.0f;
	P3.StrikeCooldown = 1.8f;
	P3.WrathCooldown = 7.0f;
	P3.LightDrainPerSecond = 0.02f;
	P3.ExtinguishInterval = 14.0f;

	PhaseTuning = {P1, P2, P3};
}

void ASorenCharacter::BeginPlay()
{
	Super::BeginPlay();
	Phase = ESorenPhase::Cinematic;

	if (bUseNativeAnimation)
	{
		NativeAnim = UDBDAnimLibrary::InstallNativeAnimation(this, EDBDAnimCharacter::Soren);
		if (NativeAnim)
		{
			NativeAnim->OnClipFinished.AddDynamic(this, &ASorenCharacter::HandleClipFinished);
			NativeAnim->SetIdleClip(TEXT("Watch"));     // regional encounters: he watches
		}
	}
}

void ASorenCharacter::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	DismissLurkers();
	for (ADBDArenaPillar* P : Pillars)
	{
		if (P) P->Destroy();
	}
	Pillars.Empty();
	if (WrathRing) WrathRing->Destroy();
	Super::EndPlay(EndPlayReason);
}

// ── Animation ────────────────────────────────────────────────────────────────

float ASorenCharacter::PlayStrikeAnimation()
{
	return NativeAnim ? NativeAnim->PlayClip(TEXT("Strike")) : 0.0f;
}

float ASorenCharacter::PlayWrathAnimation()
{
	return NativeAnim ? NativeAnim->PlayClip(TEXT("Wrath")) : 0.0f;
}

float ASorenCharacter::PlayKneelAnimation()
{
	return NativeAnim ? NativeAnim->PlayClip(TEXT("Kneel")) : 0.0f;
}

void ASorenCharacter::SetWatching(bool bWatching)
{
	if (NativeAnim)
	{
		NativeAnim->SetIdleClip(bWatching ? TEXT("Watch") : TEXT("Idle"));
	}
}

void ASorenCharacter::HandleClipFinished(FName ClipName)
{
	// Stay down until told to rise.
	if (ClipName == TEXT("Kneel") && NativeAnim && (Phase == ESorenPhase::Broken || Phase == ESorenPhase::Defeated))
	{
		NativeAnim->PlayClip(TEXT("KneelLoop"));
	}
}

// ── The fight ────────────────────────────────────────────────────────────────

const FSorenPhaseTuning& ASorenCharacter::Tuning() const
{
	static const FSorenPhaseTuning Default;
	const int32 Index = PhaseNumber - 1;
	return PhaseTuning.IsValidIndex(Index) ? PhaseTuning[Index] : Default;
}

AAurenCharacter* ASorenCharacter::FindAuren() const
{
	return Cast<AAurenCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));
}

float ASorenCharacter::GroundZ(float X, float Y, float Fallback) const
{
	for (TActorIterator<ADBDRegionActor> It(GetWorld()); It; ++It)
	{
		return It->GetGroundHeight(X, Y);
	}
	return Fallback;
}

void ASorenCharacter::BeginBossFight()
{
	if (Phase != ESorenPhase::Cinematic) return;

	ArenaCenter = GetActorLocation();
	CurrentHealth = MaxHealth;
	SetWatching(false);
	DBDAudio::PlayAt(this, TEXT("Soren_Appear"), GetActorLocation(), 0.9f);
	if (UDBDAudioDirector* Audio = UDBDAudioDirector::Get(this)) Audio->SetFightMusic(true);

	// The Breaking Dawn's beacon stands on the Dawn Terrace: Auren has arrived, and fighting
	// inside a column of light would wash the camera out.
	for (TActorIterator<ADBDRegionActor> It(GetWorld()); It; ++It)
	{
		It->SetBeaconVisible(false);
	}

	if (AAurenCharacter* Auren = FindAuren())
	{
		// Dying in the fight brings Auren back at the arena's edge, not at the last shrine.
		ArenaEntry = Auren->GetActorLocation();
		if (UDeathSystemComponent* Death = Auren->GetDeathSystem())
		{
			Death->SetShrineLocation(ArenaEntry);
			KnownAurenDeaths = Death->DeathCount;
		}
	}

	EnsureGlow();

	UE_LOG(LogTemp, Display, TEXT("Soren: the fight begins."));
	EnterPhase(1);
}

void ASorenCharacter::EnterPhase(int32 Number)
{
	PhaseNumber = Number;
	Phase = Number == 1 ? ESorenPhase::Phase1 : Number == 2 ? ESorenPhase::Phase2 : ESorenPhase::Phase3;
	PhaseStartHealth = CurrentHealth;

	GetCharacterMovement()->MaxWalkSpeed = Tuning().WalkSpeed;
	if (NativeAnim)
	{
		NativeAnim->StopClip();   // rise from the kneel
		NativeAnim->SetIdleClip(TEXT("Idle"));
	}

	StrikeCooldownLeft = 1.0f;
	WrathCooldownLeft = Tuning().WrathCooldown * 0.5f;
	LurkerCallLeft = 0.0f;
	ExtinguishLeft = Tuning().ExtinguishInterval;

	// Auren rises into the next phase with Light to spend (the break between them gave none back: one went into phase 3 at 46 %).
	if (Number > 1 && CVarDBDSorenOldRules.GetValueOnGameThread() == 0)
	{
		AAurenCharacter* Auren = FindAuren();
		if (Auren && Auren->GetDeathSystem() && Auren->GetDeathSystem()->IsAlive())
		{
			if (UDawnLightComponent* Light = Auren->DawnLight)
			{
				Light->RestoreLight(FMath::Max(0.0f, PhaseBreakLight - Light->CurrentLight));
			}
		}
	}

	// The ring of pillar-lights stands from the first phase: lit ground to fall back to and recharge on. Only in
	// phase 3 does he start putting them out.
	if (Pillars.Num() == 0)
	{
		SpawnPillars();
	}

	UE_LOG(LogTemp, Display, TEXT("Soren: phase %d (%.0f / %.0f)."), PhaseNumber, CurrentHealth, MaxHealth);
}

void ASorenCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (Phase == ESorenPhase::Cinematic) return;
	UpdateGlow(GetWorld()->GetTimeSeconds());
	if (!IsFighting()) return;

	AAurenCharacter* Auren = FindAuren();
	UDeathSystemComponent* AurenDeath = Auren ? Auren->GetDeathSystem() : nullptr;
	if (!Auren || !AurenDeath) return;

	// Auren fell: when he returns at the arena's edge, this phase starts over.
	if (AurenDeath->DeathCount != KnownAurenDeaths)
	{
		KnownAurenDeaths = AurenDeath->DeathCount;
		RestartPhase();
		return;
	}
	if (!AurenDeath->IsAlive()) return;

	const FSorenPhaseTuning& T = Tuning();
	StrikeCooldownLeft -= DeltaSeconds;
	WrathCooldownLeft -= DeltaSeconds;
	LurkerCallLeft -= DeltaSeconds;
	ExtinguishLeft -= DeltaSeconds;

	const FVector ToAuren = Auren->GetActorLocation() - GetActorLocation();
	const float Dist = ToAuren.Size2D();

	if (!bAttacking)
	{
		SetActorRotation(FRotator(0.0f, ToAuren.Rotation().Yaw, 0.0f));

		if (T.WrathCooldown > 0.0f && WrathCooldownLeft <= 0.0f && Dist < WrathRadius * 1.5f)
		{
			StartWrath();
		}
		else if (Dist <= StrikeRange)
		{
			if (StrikeCooldownLeft <= 0.0f) StartStrike();
		}
		else
		{
			AddMovementInput(FVector(ToAuren.X, ToAuren.Y, 0.0f).GetSafeNormal());
		}
	}

	if (T.LurkerPack > 0 && LurkerCallLeft <= 0.0f)
	{
		CallLurkers();
		LurkerCallLeft = LurkerCallInterval;
	}

	if (T.LightDrainPerSecond > 0.0f && Dist < DrainRadius && Auren->DawnLight && !Auren->DawnLight->bIsAtShrine)
	{
		Auren->DawnLight->ConsumeLight(T.LightDrainPerSecond * DeltaSeconds);
		if (!bDrainHinted) { bDrainHinted = true; SayHint(TEXT("Hint.SorenDrain")); }
	}

	if (T.ExtinguishInterval > 0.0f && ExtinguishLeft <= 0.0f)
	{
		ExtinguishOnePillar(Auren->GetActorLocation());
		ExtinguishLeft = T.ExtinguishInterval;
	}
}

// ── Attacks ──────────────────────────────────────────────────────────────────

void ASorenCharacter::StartStrike()
{
	bAttacking = true;
	DBDAudio::PlayAt(this, TEXT("Soren_Strike"), GetActorLocation(), 0.9f);
	PlayStrikeAnimation();
	GetWorldTimerManager().SetTimer(AttackHitTimer, this, &ASorenCharacter::LandStrike, StrikeHitTime, false);
	GetWorldTimerManager().SetTimer(AttackEndTimer, this, &ASorenCharacter::EndAttack, StrikeClipLength, false);
	StrikeCooldownLeft = Tuning().StrikeCooldown;
}

void ASorenCharacter::LandStrike()
{
	AAurenCharacter* Auren = FindAuren();
	if (Auren && FVector::Dist2D(Auren->GetActorLocation(), GetActorLocation()) <= StrikeRange * 1.3f)
	{
		Auren->ApplyDamage(StrikeDamage, this, TEXT("SorenStrike"));
	}
}

void ASorenCharacter::StartWrath()
{
	bAttacking = true;
	DBDAudio::PlayAt(this, TEXT("Soren_Wrath"), GetActorLocation(), 1.0f);
	PlayWrathAnimation();

	// At his feet, not the terrain height - the Dawn Terrace's dais stands above the terrain.
	const FVector Feet = GetActorLocation() - FVector(0.0f, 0.0f, GetCapsuleComponent()->GetScaledCapsuleHalfHeight() - 4.0f);
	const FTransform Xf(FRotator::ZeroRotator, Feet);
	WrathRing = GetWorld()->SpawnActorDeferred<ADBDWrathRing>(ADBDWrathRing::StaticClass(), Xf, this);
	if (WrathRing)
	{
		WrathRing->Radius = WrathRadius;
		WrathRing->GrowSeconds = WrathReleaseTime;
		WrathRing->FinishSpawning(Xf);
	}

	GetWorldTimerManager().SetTimer(AttackHitTimer, this, &ASorenCharacter::LandWrath, WrathReleaseTime, false);
	GetWorldTimerManager().SetTimer(AttackEndTimer, this, &ASorenCharacter::EndAttack, WrathClipLength, false);
	WrathCooldownLeft = Tuning().WrathCooldown;
}

void ASorenCharacter::LandWrath()
{
	if (WrathRing)
	{
		WrathRing->Destroy();
		WrathRing = nullptr;
	}
	AAurenCharacter* Auren = FindAuren();
	if (Auren && FVector::Dist2D(Auren->GetActorLocation(), GetActorLocation()) <= WrathRadius)
	{
		Auren->ApplyDamage(WrathDamage, this, TEXT("SorenWrath"));
	}
}

void ASorenCharacter::SayHint(const TCHAR* LineId)
{
	if (UGameInstance* GI = GetGameInstance())
	{
		if (UDBDDialogueSubsystem* Dialogue = GI->GetSubsystem<UDBDDialogueSubsystem>())
		{
			Dialogue->TriggerLine(FName(LineId), -1.0f, nullptr, /*bIgnoreCombatState=*/true);
		}
	}
}

void ASorenCharacter::EndAttack()
{
	bAttacking = false;
}

void ASorenCharacter::CancelAttack()
{
	GetWorldTimerManager().ClearTimer(AttackHitTimer);
	GetWorldTimerManager().ClearTimer(AttackEndTimer);
	bAttacking = false;
	if (WrathRing)
	{
		WrathRing->Destroy();
		WrathRing = nullptr;
	}
}

// ── Damage and phases ────────────────────────────────────────────────────────

void ASorenCharacter::ApplyDamage(float Amount, AActor* DamageCauser, const FString& DamageCause)
{
	if (!IsFighting() || Amount <= 0.0f) return;

	// Each phase is a third of his health; he can't be pushed past its end.
	const float Floor = MaxHealth * (1.0f - PhaseNumber / 3.0f);
	CurrentHealth = FMath::Max(Floor, CurrentHealth - Amount);
	OnDamageReceived.Broadcast(Amount, DamageCauser);

	if (CurrentHealth <= Floor + KINDA_SMALL_NUMBER)
	{
		if (PhaseNumber < 3) BreakPhase();
		else Defeat();
	}
}

void ASorenCharacter::OnDeath_Implementation(AActor* DamageCauser, const FString& Cause)
{
	// Never called by ApplyDamage above; a safety net if anything else reaches it.
	if (IsFighting()) Defeat();
}

void ASorenCharacter::BreakPhase()
{
	const int32 Next = PhaseNumber + 1;
	CancelAttack();
	DismissLurkers();
	Phase = ESorenPhase::Broken;
	PhaseNumber = Next;
	DBDAudio::PlayAt(this, TEXT("Soren_Break"), GetActorLocation(), 1.0f);
	PlayKneelAnimation();

	UE_LOG(LogTemp, Display, TEXT("Soren: breaks - phase %d next."), Next);

	// Rises on his own after BreakSeconds, unless a listener holds him down (the memory cutscenes,
	// FINALE.md §4) - so the timer is set before the broadcast.
	FTimerDelegate Rise = FTimerDelegate::CreateUObject(this, &ASorenCharacter::EnterPhase, Next);
	GetWorldTimerManager().SetTimer(BreakTimer, Rise, BreakSeconds, false);
	OnPhaseBroken.Broadcast(Next);
}

void ASorenCharacter::HoldBreak()
{
	GetWorldTimerManager().ClearTimer(BreakTimer);
}

void ASorenCharacter::EndBreak()
{
	if (Phase != ESorenPhase::Broken) return;
	GetWorldTimerManager().ClearTimer(BreakTimer);
	EnterPhase(PhaseNumber);
}

void ASorenCharacter::EnsureGlow()
{
	if (GlowMID) return;
	GlowMID = DBDAssets::MakeCracks(this, DBDPalette::Gold, 0.0f);
	if (GlowMID)
	{
		GetMesh()->SetOverlayMaterial(GlowMID);
	}
}

void ASorenCharacter::SetGlowOverride(bool bOn, const FLinearColor& Color, float Strength)
{
	EnsureGlow();
	bGlowOverride = bOn;
	GlowOverrideColor = FLinearColor(Color.R, Color.G, Color.B, 1.0f);
	GlowOverrideStrength = Strength;
	if (GlowMID)
	{
		GlowMID->SetVectorParameterValue(TEXT("Color"), bOn ? GlowOverrideColor : FLinearColor(1.0f, 0.82f, 0.48f));
		if (bOn) GlowMID->SetScalarParameterValue(TEXT("Strength"), Strength);
	}
}

void ASorenCharacter::Defeat()
{
	CancelAttack();
	DismissLurkers();
	GetWorldTimerManager().ClearTimer(BreakTimer);
	Phase = ESorenPhase::Defeated;
	CurrentHealth = 0.0f;
	if (UDBDAudioDirector* Audio = UDBDAudioDirector::Get(this)) Audio->SetFightMusic(false);
	PlayKneelAnimation();
	for (ADBDArenaPillar* P : Pillars)
	{
		if (P) P->Relight();
	}

	UE_LOG(LogTemp, Display, TEXT("Soren: defeated."));
	OnSorenDefeated.Broadcast();   // the ending is chosen from here (FINALE.md §5-6)
}

void ASorenCharacter::RestartPhase()
{
	CancelAttack();
	DismissLurkers();
	CurrentHealth = PhaseStartHealth;
	for (ADBDArenaPillar* P : Pillars)
	{
		if (P) P->Relight();
	}
	SetActorLocation(ArenaCenter, false, nullptr, ETeleportType::TeleportPhysics);

	StrikeCooldownLeft = 1.0f;
	WrathCooldownLeft = Tuning().WrathCooldown * 0.5f;
	LurkerCallLeft = 3.0f;
	ExtinguishLeft = Tuning().ExtinguishInterval;
	UE_LOG(LogTemp, Display, TEXT("Soren: Auren fell - phase %d starts over."), PhaseNumber);
}

// ── Lurkers and pillars ──────────────────────────────────────────────────────

void ASorenCharacter::CallLurkers()
{
	CalledLurkers.RemoveAll([](const TWeakObjectPtr<ALurkerCharacter>& L) { return !L.IsValid() || !L->IsAlive(); });
	const int32 Missing = Tuning().LurkerPack - CalledLurkers.Num();
	if (Missing <= 0) return;

	UClass* LurkerClass = LoadClass<ALurkerCharacter>(nullptr, TEXT("/Game/Characters/Lurker/BP_Lurker.BP_Lurker_C"));
	if (!LurkerClass) return;

	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
	const float Base = FMath::FRand() * 360.0f;
	for (int32 i = 0; i < Missing; ++i)
	{
		const float Angle = FMath::DegreesToRadians(Base + i * 360.0f / Missing);
		const float X = ArenaCenter.X + FMath::Cos(Angle) * LurkerSpawnRadius;
		const float Y = ArenaCenter.Y + FMath::Sin(Angle) * LurkerSpawnRadius;
		const FVector At(X, Y, GroundZ(X, Y, ArenaCenter.Z) + 150.0f);
		if (ALurkerCharacter* L = GetWorld()->SpawnActor<ALurkerCharacter>(LurkerClass, At, FRotator::ZeroRotator, Params))
		{
			CalledLurkers.Add(L);
		}
	}
}

void ASorenCharacter::DismissLurkers()
{
	for (const TWeakObjectPtr<ALurkerCharacter>& L : CalledLurkers)
	{
		if (L.IsValid()) L->Destroy();
	}
	CalledLurkers.Empty();
}

void ASorenCharacter::SpawnPillars()
{
	for (int32 i = 0; i < ArenaPillarCount; ++i)
	{
		const float Angle = 2.0f * PI * i / FMath::Max(ArenaPillarCount, 1);
		const float X = ArenaCenter.X + FMath::Cos(Angle) * ArenaPillarRingRadius;
		const float Y = ArenaCenter.Y + FMath::Sin(Angle) * ArenaPillarRingRadius;
		const FVector At(X, Y, GroundZ(X, Y, ArenaCenter.Z));
		if (ADBDArenaPillar* P = GetWorld()->SpawnActor<ADBDArenaPillar>(ADBDArenaPillar::StaticClass(), At, FRotator::ZeroRotator))
		{
			Pillars.Add(P);
		}
	}
}

void ASorenCharacter::ExtinguishOnePillar(const FVector& NearTo)
{
	// The lit pillar nearest Auren - the one he's most likely leaning on.
	ADBDArenaPillar* Best = nullptr;
	float BestDist = TNumericLimits<float>::Max();
	for (ADBDArenaPillar* P : Pillars)
	{
		if (!P || !P->IsLit()) continue;
		const float D = FVector::DistSquared2D(P->GetActorLocation(), NearTo);
		if (D < BestDist) { BestDist = D; Best = P; }
	}
	if (Best && (BestDist <= FMath::Square(PillarReach) || CVarDBDSorenOldRules.GetValueOnGameThread() != 0))
	{
		Best->Extinguish();
		if (!bPillarHinted) { bPillarHinted = true; SayHint(TEXT("Hint.SorenPillar")); }
	}
}

// ── Health shown on him ──────────────────────────────────────────────────────

void ASorenCharacter::UpdateGlow(float Time)
{
	if (!GlowMID || bGlowOverride) return;
	// Gold breaking through the dark as he weakens; it flares while he's on his knees.
	const float Wound = 1.0f - GetHealthNormalized();
	float Strength = 0.05f + 0.9f * Wound * (0.75f + 0.25f * FMath::Sin(Time * 2.5f));
	if (Phase == ESorenPhase::Broken) Strength *= 1.6f;
	if (Phase == ESorenPhase::Defeated) Strength = 1.4f;
	GlowMID->SetScalarParameterValue(TEXT("Strength"), Strength);
}
