#include "Abilities/LightStepAbility.h"
#include "Game/DBDAudio.h"

#include "Components/DawnLightComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "TimerManager.h"

ULightStepAbility::ULightStepAbility()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = false;
}

void ULightStepAbility::BeginPlay()
{
	Super::BeginPlay();

	// Velocity is set here each frame, so the movement component must tick after this.
	if (ACharacter* Char = Cast<ACharacter>(GetOwner()))
	{
		Char->GetCharacterMovement()->AddTickPrerequisiteComponent(this);
	}
}

bool ULightStepAbility::TryStep()
{
	ACharacter* Char = Cast<ACharacter>(GetOwner());
	if (!Char || bStepping || bOnCooldown) return false;

	UCharacterMovementComponent* Move = Char->GetCharacterMovement();
	if (!Move || Move->IsFalling()) return false;

	if (UDawnLightComponent* Light = Char->FindComponentByClass<UDawnLightComponent>())
	{
		if (Light->CurrentLight <= LightCost * Light->MaxLight + KINDA_SMALL_NUMBER) return false;
		Light->ConsumeLight(LightCost * Light->MaxLight);
	}

	FVector Dir = Char->GetLastMovementInputVector();
	Dir.Z = 0.0f;
	if (Dir.IsNearlyZero())
	{
		Dir = Char->GetActorForwardVector();
		Dir.Z = 0.0f;
	}
	Direction = Dir.GetSafeNormal();

	SavedGroundFriction = Move->GroundFriction;
	SavedBrakingDeceleration = Move->BrakingDecelerationWalking;
	Move->GroundFriction = 0.0f;
	Move->BrakingDecelerationWalking = 0.0f;

	bStepping = true;
	bOnCooldown = true;
	Elapsed = 0.0f;
	SetComponentTickEnabled(true);
	GetWorld()->GetTimerManager().SetTimer(CooldownTimer, FTimerDelegate::CreateWeakLambda(this, [this]() { bOnCooldown = false; }), CooldownSeconds, false);

	DBDAudio::Play(Char, TEXT("LightStep"));
	OnLightStep.Broadcast();
	return true;
}

void ULightStepAbility::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	if (!bStepping) return;

	ACharacter* Char = Cast<ACharacter>(GetOwner());
	UCharacterMovementComponent* Move = Char ? Char->GetCharacterMovement() : nullptr;
	if (!Move)
	{
		EndStep();
		return;
	}

	Elapsed += DeltaTime;
	if (Elapsed >= DurationSeconds)
	{
		EndStep();
		return;
	}

	const float Speed = Distance / FMath::Max(DurationSeconds, 0.01f);
	Move->MaxWalkSpeed = Speed;
	Move->Velocity = Direction * Speed + FVector(0.0f, 0.0f, Move->Velocity.Z);
}

void ULightStepAbility::EndStep()
{
	bStepping = false;
	SetComponentTickEnabled(false);

	if (ACharacter* Char = Cast<ACharacter>(GetOwner()))
	{
		if (UCharacterMovementComponent* Move = Char->GetCharacterMovement())
		{
			Move->GroundFriction = SavedGroundFriction;
			Move->BrakingDecelerationWalking = SavedBrakingDeceleration;
			// Leave him moving at a run, not at dash speed - AAurenCharacter resets MaxWalkSpeed next tick.
			Move->Velocity = Direction * FMath::Min(Move->Velocity.Size2D(), 600.0f) + FVector(0.0f, 0.0f, Move->Velocity.Z);
		}
	}
}

float ULightStepAbility::GetCooldownFraction() const
{
	const UWorld* World = GetWorld();
	if (!bOnCooldown || !World || CooldownSeconds <= 0.0f) return 0.0f;
	return FMath::Clamp(World->GetTimerManager().GetTimerRemaining(CooldownTimer) / CooldownSeconds, 0.0f, 1.0f);
}
