#include "Abilities/BeamAbility.h"
#include "Characters/EnemyCharacterBase.h"
#include "Characters/CorruptCharacter.h"
#include "Components/DawnLightComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/Character.h"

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
	CurrentTarget.Reset();
	PrimaryComponentTick.SetTickFunctionEnable(false);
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
	AEnemyCharacterBase* NewTarget = TraceForEnemy();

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
		NewTarget->ApplyDamage(DamagePerSecond * DeltaTime, Owner, TEXT("Beam"));
	}
}

AEnemyCharacterBase* UBeamAbility::TraceForEnemy() const
{
	AActor* Owner = GetOwner();
	if (!Owner) return nullptr;

	UCameraComponent* Camera = Owner->FindComponentByClass<UCameraComponent>();
	FVector Start = Camera ? Camera->GetComponentLocation() : Owner->GetActorLocation();
	FVector Dir   = Camera ? Camera->GetForwardVector()    : Owner->GetActorForwardVector();
	FVector End   = Start + Dir * BeamRange;

	FHitResult Hit;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(Owner);

	if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Pawn, Params))
	{
		return Cast<AEnemyCharacterBase>(Hit.GetActor());
	}
	return nullptr;
}
