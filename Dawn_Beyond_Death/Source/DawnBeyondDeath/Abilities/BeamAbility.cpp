#include "Abilities/BeamAbility.h"
#include "Components/AudioComponent.h"
#include "Game/DBDAudio.h"
#include "Characters/EnemyCharacterBase.h"
#include "Characters/CorruptCharacter.h"
#include "World/DBDArenaPillar.h"
#include "Components/DawnLightComponent.h"
#include "Game/DBDGameInstance.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/Character.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraComponent.h"
#include "Components/DBDLightBeamComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "EngineUtils.h"

UBeamAbility::UBeamAbility()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = false;
}

void UBeamAbility::BeginPlay()
{
	Super::BeginPlay();
}

void UBeamAbility::StartBeam()
{
	AActor* Owner = GetOwner();
	if (!Owner) return;
	// Already shining (two bindings of the action, or a caller pressing it every frame): starting again leaked the
	// running hum and impact sparks, one more of each per call, playing and drawing until the level ended.
	if (bBeamActive) return;

	// Refuse to fire if light is below lock threshold
	if (UDawnLightComponent* Light = Owner->FindComponentByClass<UDawnLightComponent>())
	{
		if (Light->CurrentLight < LightLockThreshold)
		{
			UE_LOG(LogTemp, Log, TEXT("UBeamAbility: Locked — Light too low (%.2f)"), Light->CurrentLight);
			return;
		}
	}

	bBeamActive = true;
	PrimaryComponentTick.SetTickFunctionEnable(true);
	BeamHum = DBDAudio::StartLoop(Owner, TEXT("Beam_Loop"), 0.5f);
	SpawnBeamVFX();
	OnBeamStateChanged.Broadcast(true);
}

void UBeamAbility::StopBeam()
{
	if (!bBeamActive) return;

	// Notify current Corrupt target that beam released (purification cancelled mid-cast)
	if (ACorruptCharacter* Corrupt = Cast<ACorruptCharacter>(CurrentTarget.Get()))
	{
		Corrupt->SetBeingBeamed(false);
	}

	bBeamActive = false;
	if (BeamHum) { BeamHum->FadeOut(0.25f, 0.0f); BeamHum = nullptr; }
	CurrentTarget.Reset();
	PrimaryComponentTick.SetTickFunctionEnable(false);
	StopBeamVFX();
	OnBeamStateChanged.Broadcast(false);
}

void UBeamAbility::TickComponent(float DeltaTime, ELevelTick TickType,
                                  FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (!bBeamActive) return;

	AActor* Owner = GetOwner();
	if (!Owner) return;

	// Drain light — auto-stop if it drops below lock threshold
	if (UDawnLightComponent* Light = Owner->FindComponentByClass<UDawnLightComponent>())
	{
		Light->ConsumeLight(LightDrainPerSecond * DeltaTime);
		if (Light->CurrentLight < LightLockThreshold)
		{
			StopBeam();
			return;
		}
	}

	// Update target
	FVector BeamEnd;
	ADBDCharacterBase* NewTarget = Aim(BeamEnd);

	// If target changed, clear bBeingBeamed on previous Corrupt
	if (CurrentTarget.Get() != NewTarget)
	{
		if (ACorruptCharacter* OldCorrupt = Cast<ACorruptCharacter>(CurrentTarget.Get()))
		{
			OldCorrupt->SetBeingBeamed(false);
		}
		CurrentTarget = NewTarget;
		if (ACorruptCharacter* NewCorrupt = Cast<ACorruptCharacter>(NewTarget))
		{
			NewCorrupt->SetBeingBeamed(true);
		}
	}

	// Apply damage to current target
	if (NewTarget && NewTarget->IsAlive())
	{
		const UDBDGameInstance* GI = Cast<UDBDGameInstance>(GetWorld()->GetGameInstance());
		NewTarget->ApplyDamage(DamagePerSecond * DeltaTime * (GI ? GI->GetMercyMultiplier() : 1.0f), Owner, TEXT("Beam"));
	}

	// (a line a second while it burns: what it is on, how hurt that is, and where it ends)
	DiagTimer -= DeltaTime;
	if (DiagTimer <= 0.0f)
	{
		DiagTimer = 1.0f;
		for (TActorIterator<ADBDCharacterBase> It(GetWorld()); It; ++It)
		{
			if (*It != Owner && FVector::Dist(It->GetActorLocation(), Owner->GetActorLocation()) < 2500.0f) UE_LOG(LogTemp, Verbose, TEXT("Beam: %s health %.0f alive %d at %s"), *It->GetName(), It->CurrentHealth, It->IsAlive() ? 1 : 0, *It->GetActorLocation().ToCompactString());
		}
		UE_LOG(LogTemp, Verbose, TEXT("Beam: on %s (health %.0f of %.0f), ends at %s, Light %.2f"), NewTarget ? *NewTarget->GetName() : TEXT("nothing"), NewTarget ? NewTarget->CurrentHealth : 0.0f, NewTarget ? NewTarget->MaxHealth : 0.0f, *BeamEnd.ToCompactString(), Owner->FindComponentByClass<UDawnLightComponent>() ? Owner->FindComponentByClass<UDawnLightComponent>()->CurrentLight : -1.0f);
	}
	UpdateBeamVFX(BeamEnd, NewTarget != nullptr);
}

// ── VFX helpers ──────────────────────────────────────────────────────────────

void UBeamAbility::SpawnBeamVFX()
{
	AActor* Owner = GetOwner();
	if (!Owner) return;

	if (!BeamVisual)
	{
		BeamVisual = NewObject<UDBDLightBeamComponent>(Owner);
		BeamVisual->SetupAttachment(Owner->GetRootComponent());
		BeamVisual->RegisterComponent();
	}
	BeamVisual->Show(BeamColor, BeamStrength);

	if (BeamImpactEffect)
	{
		ActiveImpactFX = UNiagaraFunctionLibrary::SpawnSystemAtLocation(
			GetWorld(), BeamImpactEffect,
			Owner->GetActorLocation(),
			FRotator::ZeroRotator,
			FVector(1.f),
			/*bAutoDestroy=*/false);
		if (ActiveImpactFX)
		{
			ActiveImpactFX->Deactivate(); // hidden until beam actually hits something
		}
	}
}

void UBeamAbility::StopBeamVFX()
{
	if (BeamVisual)
	{
		BeamVisual->Hide();
	}
	if (ActiveImpactFX)
	{
		ActiveImpactFX->DeactivateImmediate();
		ActiveImpactFX->DestroyComponent();
		ActiveImpactFX = nullptr;
	}
}

void UBeamAbility::UpdateBeamVFX(const FVector& BeamEnd, bool bHasTarget)
{
	if (BeamVisual)
	{
		BeamVisual->SetEnds(BeamSource(), BeamEnd);
	}

	if (ActiveImpactFX)
	{
		if (bHasTarget)
		{
			ActiveImpactFX->SetWorldLocation(BeamEnd);
			if (!ActiveImpactFX->IsActive())
			{
				ActiveImpactFX->Activate();
			}
		}
		else if (ActiveImpactFX->IsActive())
		{
			ActiveImpactFX->Deactivate();
		}
	}
}

FVector UBeamAbility::BeamSource() const
{
	const ACharacter* Character = Cast<ACharacter>(GetOwner());
	const USkeletalMeshComponent* Mesh = Character ? Character->GetMesh() : nullptr;
	if (Mesh && Mesh->GetBoneIndex(TEXT("RightHand")) != INDEX_NONE)
	{
		return Mesh->GetSocketLocation(TEXT("RightHand"));
	}
	return GetOwner() ? GetOwner()->GetActorLocation() + FVector(0.f, 0.f, 64.f) : FVector::ZeroVector;
}

ADBDCharacterBase* UBeamAbility::Aim(FVector& OutEnd) const
{
	AActor* Owner = GetOwner();
	OutEnd = BeamSource();
	if (!Owner) return nullptr;

	// Along the camera's line - what the player is looking at - but starting level with Auren, so a wall behind him
	// (the camera sits back on its arm) never stops it.
	const UCameraComponent* Camera = Owner->FindComponentByClass<UCameraComponent>();
	const FVector Dir = Camera ? Camera->GetForwardVector() : Owner->GetActorForwardVector();
	const FVector CamLoc = Camera ? Camera->GetComponentLocation() : Owner->GetActorLocation() + FVector(0.f, 0.f, 64.f);
	const FVector Start = CamLoc + Dir * FMath::Max(0.0f, FVector::DotProduct(Owner->GetActorLocation() - CamLoc, Dir));
	FVector End = Start + Dir * BeamRange;

	FCollisionQueryParams Params(SCENE_QUERY_STAT(DBDBeam), false, Owner);

	// The world stops it: the beam ends on the first wall, rock or pillar along the line.
	FHitResult Wall;
	if (GetWorld()->LineTraceSingleByChannel(Wall, Start, End, ECC_Visibility, Params))
	{
		if (ADBDArenaPillar* Pillar = Cast<ADBDArenaPillar>(Wall.GetActor()))
		{
			Pillar->ReceiveBeam(GetWorld()->GetDeltaSeconds());    // a darkened arena pillar takes the Beam to relight
		}
		if (ADBDCharacterBase* Char = Cast<ADBDCharacterBase>(Wall.GetActor()))
		{
			if (Char != Owner && Char->IsAlive()) { OutEnd = Char->GetActorLocation(); return Char; }
		}
		End = Wall.ImpactPoint;
	}
	OutEnd = End;

	// What it takes: the living character nearest the centre of the view, within the cone and the range, that Auren can
	// see from his hand (a wall between them stops it).
	// Measured from where the line passes Auren, not from the camera (which sits metres behind him): from there an enemy
	// right in front of him fell outside the cone even with the player looking straight at it, and the Beam ran dry on a
	// Corrupt it never touched. Anyone within a metre of the line counts, however near.
	const FVector Source = BeamSource();
	const float ConeTan = FMath::Tan(FMath::DegreesToRadians(AimConeDegrees));
	const bool bLogAim = DiagTimer <= 0.0f;
	// Sight is judged from his chest, not his hand: the hand follows the animation (it was under the ground in a pose, and the
	// terrain then "stood between" him and a Corrupt right in front of him).
	const FVector SightFrom = Owner->GetActorLocation() + FVector(0.f, 0.f, 40.f);
	ADBDCharacterBase* Best = nullptr;
	float BestPerp = TNumericLimits<float>::Max();
	for (TActorIterator<ADBDCharacterBase> It(GetWorld()); It; ++It)
	{
		ADBDCharacterBase* Char = *It;
		if (Char == Owner || !Char->IsAlive()) continue;
		const FVector Chest = Char->GetActorLocation() + FVector(0.f, 0.f, 20.f);
		if (FVector::Dist(Source, Chest) > BeamRange) continue;
		const FVector ToChar = Chest - Start;
		const float Along = FVector::DotProduct(ToChar, Dir);
		if (bLogAim) UE_LOG(LogTemp, Verbose, TEXT("Beam: considering %s at %s (cam line passes %.0f cm off)"), *Char->GetName(), *Chest.ToCompactString(), (ToChar - Dir * FVector::DotProduct(ToChar, Dir)).Size());
		if (Along <= -50.0f) continue;                                  // behind him
		const float Perp = (ToChar - Dir * Along).Size();
		if (Perp > 100.0f && Perp > ConeTan * FMath::Max(Along, 1.0f)) continue;
		if (bLogAim) UE_LOG(LogTemp, Verbose, TEXT("Beam: candidate %s along %.0f perp %.0f"), *Char->GetName(), Along, Perp);
		if (Perp >= BestPerp) continue;
		FHitResult Block;
		FCollisionQueryParams Sight(SCENE_QUERY_STAT(DBDBeamSight), false, Owner);
		Sight.AddIgnoredActor(Char);
		if (GetWorld()->LineTraceSingleByChannel(Block, SightFrom, Chest, ECC_Visibility, Sight))
		{
			if (bLogAim) UE_LOG(LogTemp, Verbose, TEXT("Beam: %s is out of sight: %s / %s stands between (hand at %s)"), *Char->GetName(), Block.GetActor() ? *Block.GetActor()->GetName() : TEXT("?"), Block.GetComponent() ? *Block.GetComponent()->GetName() : TEXT("?"), *Source.ToCompactString());
			continue;
		}
		Best = Char;
		BestPerp = Perp;
	}
	if (Best)
	{
		OutEnd = Best->GetActorLocation() + FVector(0.f, 0.f, 20.f);
		return Best;
	}
	return nullptr;
}

