#include "Abilities/PulseAbility.h"
#include "Characters/DBDDarkBolt.h"
#include "Game/DBDAudio.h"
#include "Characters/EnemyCharacterBase.h"
#include "Characters/SorenCharacter.h"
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
	DBDAudio::Play(Owner, TEXT("Pulse"));

	// Scale damage with current light level
	float LightScale = 1.0f;
	if (UDawnLightComponent* Light = Owner->FindComponentByClass<UDawnLightComponent>())
	{
		LightScale = FMath::Clamp(Light->CurrentLight, 0.1f, 1.0f);
	}

	// It costs a little Light, but never the last of it. Damage uses the Light it was fired with.
	if (UDawnLightComponent* Light = Owner->FindComponentByClass<UDawnLightComponent>())
	{
		const float Spend = FMath::Min(LightCost * Light->MaxLight, FMath::Max(0.0f, Light->CurrentLight - 0.02f * Light->MaxLight));
		if (Spend > 0.0f)
		{
			Light->ConsumeLight(Spend);
		}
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
		ADBDCharacterBase::StaticClass(),   // Lurkers, Corrupts, and Soren in the finale
		TArray<AActor*>{ Owner },
		HitActors
	);

	ADBDDarkBolt::PopAround(GetWorld(), Owner->GetActorLocation(), PulseRadius);   // a Spitter's bolts inside the burst

	for (AActor* HitActor : HitActors)
	{
		ADBDCharacterBase* Enemy = Cast<ADBDCharacterBase>(HitActor);
		if (!Enemy || !Enemy->IsAlive()) continue;

		// Apply scaled damage
		const UDBDGameInstance* GI = Cast<UDBDGameInstance>(GetWorld()->GetGameInstance());
		Enemy->ApplyDamage(BaseDamage * LightScale * (GI ? GI->GetMercyMultiplier() : 1.0f), Owner, TEXT("Pulse"));

		// Radial repel
		FVector Dir = (Enemy->GetActorLocation() - Owner->GetActorLocation()).GetSafeNormal();
		if (UCharacterMovementComponent* MoveComp = Enemy->GetCharacterMovement())
		{
			// Soren gives ground, he isn't thrown.
			const float Scale = Enemy->IsA<ASorenCharacter>() ? 0.35f : 1.0f;
			MoveComp->AddImpulse(Dir * RepelImpulse * Scale, /*bVelocityChange=*/true);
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

float UPulseAbility::GetCooldownFraction() const
{
	const UWorld* World = GetWorld();
	if (!bOnCooldown || !World || CooldownSeconds <= 0.0f) return 0.0f;
	return FMath::Clamp(World->GetTimerManager().GetTimerRemaining(CooldownTimer) / CooldownSeconds, 0.0f, 1.0f);
}
