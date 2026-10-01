#include "Abilities/PulseAbility.h"
#include "Characters/EnemyCharacterBase.h"
#include "Components/DawnLightComponent.h"
#include "Game/DBDGameInstance.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/KismetSystemLibrary.h"
#include "NiagaraFunctionLibrary.h"
#include "TimerManager.h"

UPulseAbility::UPulseAbility()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UPulseAbility::BeginPlay()
{
	Super::BeginPlay();
}

bool UPulseAbility::ActivatePulse()
{
	if (bOnCooldown) return false;

	AActor* Owner = GetOwner();
	if (!Owner) return false;

	// Scale damage with current light level
	float LightScale = 1.0f;
	if (UDawnLightComponent* Light = Owner->FindComponentByClass<UDawnLightComponent>())
	{
		LightScale = FMath::Clamp(Light->CurrentLight, 0.1f, 1.0f);
	}

	// Sphere overlap — find all enemy pawns in radius
	// KismetSystemLibrary returns TArray<AActor*> — no FOverlapResult needed
	TArray<AActor*> HitActors;
	TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes;
	ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECC_Pawn));

	UKismetSystemLibrary::SphereOverlapActors(
		GetWorld(),
		Owner->GetActorLocation(),
		PulseRadius,
		ObjectTypes,
		AEnemyCharacterBase::StaticClass(),
		TArray<AActor*>{ Owner },
		HitActors
	);

	for (AActor* HitActor : HitActors)
	{
		AEnemyCharacterBase* Enemy = Cast<AEnemyCharacterBase>(HitActor);
		if (!Enemy || !Enemy->IsAlive()) continue;

		// Apply scaled damage
		const UDBDGameInstance* GI = Cast<UDBDGameInstance>(GetWorld()->GetGameInstance());
		Enemy->ApplyDamage(BaseDamage * LightScale * (GI ? GI->GetMercyMultiplier() : 1.0f), Owner, TEXT("Pulse"));

		// Radial repel
		FVector Dir = (Enemy->GetActorLocation() - Owner->GetActorLocation()).GetSafeNormal();
		if (UCharacterMovementComponent* MoveComp = Enemy->GetCharacterMovement())
		{
			MoveComp->AddImpulse(Dir * RepelImpulse, /*bVelocityChange=*/true);
		}
	}

	if (PulseEffect)
	{
		FVector ChestPos = Owner->GetActorLocation() + FVector(0.f, 0.f, 90.f);
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(
			GetWorld(), PulseEffect,
			ChestPos,
			FRotator::ZeroRotator,
			FVector(1.f),
			/*bAutoDestroy=*/true);
	}

	OnPulseFired.Broadcast();

	bOnCooldown = true;
	GetWorld()->GetTimerManager().SetTimer(
		CooldownTimer, this, &UPulseAbility::ResetCooldown, CooldownSeconds, false);

	return true;
}

void UPulseAbility::ResetCooldown()
{
	bOnCooldown = false;
}
