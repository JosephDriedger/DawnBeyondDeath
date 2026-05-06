#include "Characters/AurenCharacter.h"
#include "Abilities/PulseAbility.h"
#include "Abilities/BeamAbility.h"
#include "Components/DawnLightComponent.h"
#include "Components/DeathSystemComponent.h"
#include "Components/GraceComponent.h"
#include "Components/RepentanceComponent.h"
#include "Interfaces/Interactable.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"

AAurenCharacter::AAurenCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	// ── Camera ────────────────────────────────────────────────────────────────
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.0f;
	CameraBoom->bUsePawnControlRotation = true;

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	// ── Abilities ─────────────────────────────────────────────────────────────
	Pulse = CreateDefaultSubobject<UPulseAbility>(TEXT("PulseAbility"));
	Beam  = CreateDefaultSubobject<UBeamAbility>(TEXT("BeamAbility"));

	// ── Divine Light ──────────────────────────────────────────────────────────
	DawnLight = CreateDefaultSubobject<UDawnLightComponent>(TEXT("DawnLight"));

	// ── Movement ──────────────────────────────────────────────────────────────
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f);
	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
	GetCharacterMovement()->JumpZVelocity = 700.0f;
	bUseControllerRotationYaw = false;
}

void AAurenCharacter::BeginPlay()
{
	Super::BeginPlay();

	if (APlayerController* PC = Cast<APlayerController>(Controller))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
			ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
		{
			if (DefaultMappingContext)
			{
				Subsystem->AddMappingContext(DefaultMappingContext, 0);
			}
		}
	}
}

void AAurenCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	UpdateMovementSpeed();
}

void AAurenCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (JumpAction)
		{
			EIC->BindAction(JumpAction, ETriggerEvent::Started,   this, &ACharacter::Jump);
			EIC->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);
		}
		if (MoveAction)
			EIC->BindAction(MoveAction,    ETriggerEvent::Triggered, this, &AAurenCharacter::Move);
		if (LookAction)
			EIC->BindAction(LookAction,    ETriggerEvent::Triggered, this, &AAurenCharacter::Look);
		if (SprintAction)
		{
			EIC->BindAction(SprintAction, ETriggerEvent::Started,   this, &AAurenCharacter::SprintStart);
			EIC->BindAction(SprintAction, ETriggerEvent::Completed, this, &AAurenCharacter::SprintStop);
		}
		if (PulseAction)
			EIC->BindAction(PulseAction,   ETriggerEvent::Started,   this, &AAurenCharacter::ActivatePulse);
		if (BeamAction)
		{
			EIC->BindAction(BeamAction, ETriggerEvent::Started,   this, &AAurenCharacter::BeamStart);
			EIC->BindAction(BeamAction, ETriggerEvent::Completed, this, &AAurenCharacter::BeamStop);
			EIC->BindAction(BeamAction, ETriggerEvent::Canceled,  this, &AAurenCharacter::BeamStop);
		}
		if (InteractAction)
			EIC->BindAction(InteractAction, ETriggerEvent::Started, this, &AAurenCharacter::Interact);
	}
}

// ── Movement ─────────────────────────────────────────────────────────────────

void AAurenCharacter::Move(const FInputActionValue& Value)
{
	FVector2D MovementVector = Value.Get<FVector2D>();
	if (Controller)
	{
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);
		AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X), MovementVector.Y);
		AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y), MovementVector.X);
	}
}

void AAurenCharacter::Look(const FInputActionValue& Value)
{
	FVector2D LookAxisVector = Value.Get<FVector2D>();
	AddControllerYawInput(LookAxisVector.X);
	AddControllerPitchInput(LookAxisVector.Y);
}

void AAurenCharacter::SprintStart()
{
	bSprintHeld = true;
	// Actual speed gate is handled in UpdateMovementSpeed
}

void AAurenCharacter::SprintStop()
{
	bSprintHeld = false;
}

void AAurenCharacter::UpdateMovementSpeed()
{
	if (!DawnLight) return;

	float Light = DawnLight->CurrentLight; // normalised 0..1

	// Sprint only available when light > threshold and shift is held (GDD §8.2)
	bool bCanSprint = bSprintHeld && Light >= SprintLightThreshold;
	float TargetSpeed = bCanSprint ? SprintSpeed : WalkSpeed;

	// Scale walk speed down at very low light (below 25% Auren slows perceptibly)
	if (!bCanSprint && Light < 0.25f)
	{
		float SlowScale = FMath::GetMappedRangeValueClamped(
			FVector2D(0.0f, 0.25f), FVector2D(0.5f, 1.0f), Light);
		TargetSpeed *= SlowScale;
	}

	GetCharacterMovement()->MaxWalkSpeed = TargetSpeed;
}

// ── Abilities ─────────────────────────────────────────────────────────────────

void AAurenCharacter::ActivatePulse()
{
	if (Pulse)
	{
		Pulse->ActivatePulse();
	}
}

void AAurenCharacter::BeamStart()
{
	if (Beam)
	{
		Beam->StartBeam();
	}
}

void AAurenCharacter::BeamStop()
{
	if (Beam)
	{
		Beam->StopBeam();
	}
}

void AAurenCharacter::Interact()
{
	if (!GetWorld()) return;

	FVector Start = GetActorLocation();
	FVector End   = Start + GetActorForwardVector() * InteractReach;

	FHitResult Hit;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);

	bool bHit = GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params);
	if (!bHit || !Hit.GetActor()) return;

	AActor* Target = Hit.GetActor();
	if (!Target->Implements<UInteractable>()) return;

	if (!IInteractable::Execute_CanInteract(Target, this)) return;

	IInteractable::Execute_OnInteract(Target, this);
}

// ── Death ─────────────────────────────────────────────────────────────────────

void AAurenCharacter::OnDeath_Implementation(AActor* DamageCauser, const FString& Cause)
{
	Super::OnDeath_Implementation(DamageCauser, Cause);

	// Stop beam if firing when death occurs
	if (Beam && Beam->bBeamActive)
	{
		Beam->StopBeam();
	}

	// Try resurrection via Grace (GDD: Auren always respawns — no game over)
	UGraceComponent* Grace = GetGraceSystem();
	UDeathSystemComponent* Death = GetDeathSystem();

	if (Grace && Grace->CanResurrect())
	{
		if (Grace->AttemptResurrection() && Death)
		{
			Death->AcceptGrace();
			CurrentHealth = MaxHealth * 0.3f;

			// Restore partial light — never full (GDD: restore is unearned, partial)
			if (DawnLight)
			{
				DawnLight->RestoreLight(0.30f);
			}
		}
	}
}
