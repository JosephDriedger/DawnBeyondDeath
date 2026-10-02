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
	ADBDCharacterBase* NewTarget = TraceForEnemy();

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

	// Beam endpoint: target location if we have one, otherwise max-range point ahead
	FVector EyePos = Owner->GetActorLocation() + FVector(0.f, 0.f, 64.f);
	FVector BeamEnd;
	if (NewTarget)
	{
		BeamEnd = NewTarget->GetActorLocation();
	}
	else
	{
		UCameraComponent* Camera = Owner->FindComponentByClass<UCameraComponent>();
		FVector Dir = Camera ? Camera->GetForwardVector() : Owner->GetActorForwardVector();
		BeamEnd = EyePos + Dir * BeamRange;
	}
	UpdateBeamVFX(BeamEnd, NewTarget != nullptr);
}

// ── VFX helpers ──────────────────────────────────────────────────────────────

void UBeamAbility::SpawnBeamVFX()
{
	AActor* Owner = GetOwner();
	if (!Owner) return;

	if (BeamEffect)
	{
		ActiveBeamFX = UNiagaraFunctionLibrary::SpawnSystemAttached(
			BeamEffect,
			Owner->GetRootComponent(),
			NAME_None,
			FVector(0.f, 0.f, 64.f), // eye-height offset
			FRotator::ZeroRotator,
			EAttachLocation::KeepRelativeOffset,
			/*bAutoDestroy=*/false);
	}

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
	if (ActiveBeamFX)
	{
		ActiveBeamFX->DeactivateImmediate();
		ActiveBeamFX->DestroyComponent();
		ActiveBeamFX = nullptr;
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
	if (ActiveBeamFX)
	{
		AActor* Owner = GetOwner();
		if (Owner)
		{
			FVector EyePos = Owner->GetActorLocation() + FVector(0.f, 0.f, 64.f);
			ActiveBeamFX->SetVariableVec3(BeamStartParam, EyePos);
		}
		ActiveBeamFX->SetVariableVec3(BeamEndParam, BeamEnd);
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

ADBDCharacterBase* UBeamAbility::TraceForEnemy() const
{
	AActor* Owner = GetOwner();
	if (!Owner) return nullptr;

	UCameraComponent* Camera = Owner->FindComponentByClass<UCameraComponent>();
	// Aim direction from camera, but start the trace from Auren's eye position.
	// Starting from the camera causes immediate wall hits in third-person since the
	// spring arm places the camera behind/inside geometry.
	FVector Dir   = Camera ? Camera->GetForwardVector() : Owner->GetActorForwardVector();
	FVector Start = Owner->GetActorLocation() + FVector(0.f, 0.f, 64.f); // eye height
	FVector End   = Start + Dir * BeamRange;

	FHitResult Hit;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(Owner);

	if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params))
	{
		// Any character but Auren: Lurkers and Corrupts, and Soren in the finale.
		if (ADBDCharacterBase* Char = Cast<ADBDCharacterBase>(Hit.GetActor()))
		{
			return Char != Owner ? Char : nullptr;
		}
		// A darkened arena pillar takes the Beam to relight (FINALE.md §3, phase 3).
		if (ADBDArenaPillar* Pillar = Cast<ADBDArenaPillar>(Hit.GetActor()))
		{
			Pillar->ReceiveBeam(GetWorld()->GetDeltaSeconds());
		}
	}
	return nullptr;
}
