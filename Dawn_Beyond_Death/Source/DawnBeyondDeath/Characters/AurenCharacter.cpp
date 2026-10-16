#include "Characters/AurenCharacter.h"
#include "Components/AurenFeedbackComponent.h"
#include "Game/DBDAudio.h"
#include "EngineUtils.h"
#include "Characters/SorenCharacter.h"
#include "Kismet/GameplayStatics.h"
#include "World/DBDRegionActor.h"
#include "Game/DBDMemories.h"
#include "Abilities/PulseAbility.h"
#include "Abilities/BeamAbility.h"
#include "Abilities/LightStepAbility.h"
#include "Abilities/SanctumAbility.h"
#include "InputAction.h"
#include "UObject/ConstructorHelpers.h"
#include "Components/DawnLightComponent.h"
#include "Components/DeathSystemComponent.h"
#include "Animation/AnimMontage.h"
#include "Anim/DBDAnimInstance.h"
#include "Anim/DBDAnimLibrary.h"
#include "Components/GraceComponent.h"
#include "Components/RepentanceComponent.h"
#include "Interfaces/Interactable.h"
#include "Game/DBDDialogueSubsystem.h"
#include "Game/DBDGameInstance.h"
#include "Game/DBDGameUserSettings.h"
#include "Game/DBDHUD.h"
#include "Camera/CameraComponent.h"
#include "Camera/PlayerCameraManager.h"
#include "Components/PointLightComponent.h"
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
	LightStep = CreateDefaultSubobject<ULightStepAbility>(TEXT("LightStepAbility"));
	Sanctum   = CreateDefaultSubobject<USanctumAbility>(TEXT("SanctumAbility"));
	Feedback  = CreateDefaultSubobject<UAurenFeedbackComponent>(TEXT("Feedback"));

	// Created by Tools/input/make_ability_inputs.py; BP_Auren inherits these defaults.
	static ConstructorHelpers::FObjectFinder<UInputAction> LightStepIA(TEXT("/Game/Input/Actions/IA_LightStep.IA_LightStep"));
	static ConstructorHelpers::FObjectFinder<UInputAction> SanctumIA(TEXT("/Game/Input/Actions/IA_Sanctum.IA_Sanctum"));
	if (LightStepIA.Succeeded()) LightStepAction = LightStepIA.Object;
	if (SanctumIA.Succeeded()) SanctumAction = SanctumIA.Object;

	// ── Divine Light ──────────────────────────────────────────────────────────
	DawnLight = CreateDefaultSubobject<UDawnLightComponent>(TEXT("DawnLight"));

	AurenPointLight = CreateDefaultSubobject<UPointLightComponent>(TEXT("AurenPointLight"));
	AurenPointLight->SetupAttachment(RootComponent);
	AurenPointLight->SetIntensity(8000.0f);
	AurenPointLight->SetLightColor(FLinearColor(1.0f, 0.95f, 0.8f));
	AurenPointLight->SetAttenuationRadius(1200.0f);
	AurenPointLight->SetCastShadows(false);

	// ── Movement ──────────────────────────────────────────────────────────────
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f);
	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
	GetCharacterMovement()->JumpZVelocity = 700.0f;
	bUseControllerRotationYaw = false;
}

void AAurenCharacter::ApplyDamage(float Amount, AActor* DamageCauser, const FString& DamageCause)
{
	if (!DeathSystem || !DeathSystem->IsAlive()) return;
	if (!DawnLight) return;
	if (LightStep && LightStep->IsStepping()) return;   // untouchable mid-step

	PendingDeathCauser = DamageCauser;
	PendingDeathCause  = DamageCause;

	int32 DeathsBefore = DeathSystem->DeathCount;
	DawnLight->ConsumeLight(Amount / 100.0f);
	bool bDied = DeathSystem->DeathCount > DeathsBefore;

	PendingDeathCauser.Reset();
	PendingDeathCause.Reset();

	if (!bDied)
	{
		OnDamageReceived.Broadcast(Amount, DamageCauser);
	}
}

void AAurenCharacter::HandleLightDepleted()
{
	if (!DeathSystem || !DeathSystem->IsAlive()) return;
	AActor* Causer = PendingDeathCauser.Get();
	FString Cause  = PendingDeathCause.IsEmpty() ? TEXT("LightDepleted") : PendingDeathCause;
	OnDeath(Causer, Cause);
}

void AAurenCharacter::NotifyDialogueOfCombat()
{
	if (UGameInstance* GI = GetGameInstance())
	{
		if (UDBDDialogueSubsystem* Dialogue = GI->GetSubsystem<UDBDDialogueSubsystem>())
		{
			Dialogue->NotifyCombatEvent();
		}
	}
}

void AAurenCharacter::OnHit(float Amount, AActor* DamageCauser)
{
	NotifyDialogueOfCombat();
	DBDAudio::Play(this, TEXT("Hurt"), 0.8f, FMath::RandRange(0.92f, 1.08f));

	if (NativeAnim)
	{
		// Hit from in front plays the light flinch, from behind the heavier stumble
		bool bFront = true;
		if (DamageCauser)
		{
			const FVector ToCauser = (DamageCauser->GetActorLocation() - GetActorLocation()).GetSafeNormal2D();
			bFront = FVector::DotProduct(GetActorForwardVector(), ToCauser) >= 0.0f;
		}
		NativeAnim->PlayClip(bFront ? TEXT("HitFront") : TEXT("HitBack"));
		return;
	}
	if (HitReactMontage)
	{
		PlayAnimMontage(HitReactMontage);
	}
}

void AAurenCharacter::BeginPlay()
{
	Super::BeginPlay();

	OnDamageReceived.AddDynamic(this, &AAurenCharacter::OnHit);

	if (bUseNativeAnimation)
	{
		NativeAnim = UDBDAnimLibrary::InstallNativeAnimation(this, EDBDAnimCharacter::Auren);
		if (NativeAnim)
		{
			NativeAnim->OnClipFinished.AddDynamic(this, &AAurenCharacter::HandleClipFinished);
		}
	}

	if (DawnLight)
	{
		DawnLight->OnLightDepleted.AddDynamic(this, &AAurenCharacter::HandleLightDepleted);
	}

	// Carry Repentance/Grace/DeathCount across a level transition or a loaded save
	// (UDBDGameInstance's own doc comment: "After load: ... Auren's BeginPlay calls GetSnapshot()").
	if (UDBDGameInstance* GI = Cast<UDBDGameInstance>(GetGameInstance()))
	{
		if (GI->HasSnapshot())
		{
			int32 Deaths = 0;
			float RepNorm = 0.0f, GraceNorm = 0.0f;
			GI->GetSnapshot(Deaths, RepNorm, GraceNorm);

			if (UDeathSystemComponent* Death = GetDeathSystem())
			{
				Death->DeathCount = Deaths;
			}
			if (URepentanceComponent* Rep = GetRepentanceSystem())
			{
				Rep->SetRepentanceNormalized(RepNorm);
			}
			if (UGraceComponent* GraceComp = GetGraceSystem())
			{
				GraceComp->SetGraceNormalized(GraceNorm);
			}
		}
	}

	ADBDKeepsakeLantern::RestoreCarried(this);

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

	// The opening of the game: Auren wakes on his back in the crater - once per playthrough (a story beat, so a new game
	// wakes him again and a Continue does not).
	UDBDGameInstance* WakeGI = GetWorld() ? Cast<UDBDGameInstance>(GetWorld()->GetGameInstance()) : nullptr;
	const FName WokeBeat(TEXT("Ash.Woke"));
	const bool bFirstWaking = WakeGI && !WakeGI->HasStoryBeatFired(WokeBeat) && GetWorld()->GetMapName().Contains(TEXT("AshenRise"));
	if (NativeAnim && (bWakeOnStart || bFirstWaking))
	{
		if (WakeGI) WakeGI->RegisterStoryBeatFired(WokeBeat);
		const float Length = NativeAnim->PlayClip(TEXT("Resurrect"), 1.0f);
		if (Length > 0.0f)
		{
			DisableInput(Cast<APlayerController>(Controller));
			GetWorldTimerManager().SetTimer(InputRestoreTimer, this, &AAurenCharacter::RestoreInputAfterWake, Length * 0.86f, false);
		}
	}
}

void AAurenCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (!(LightStep && LightStep->IsStepping()))   // the step drives speed itself
	{
		UpdateMovementSpeed();
	}

	if (DawnLight && AurenPointLight)
	{
		AurenPointLight->SetIntensity(DawnLight->CurrentLight * MaxLightIntensity);
	}

	// What Light is and where it comes from, told once each, in the narration's voice (DIALOGUE.md 5.4): the first
	// time a shrine's glow fills him, and the first time his Light runs low. Without them a player who walked the
	// road and never stopped at a shrine ran out, and woke back at the start to run out again.
	if (DawnLight)
	{
		const bool bAtShrine = DawnLight->bIsAtShrine && DawnLight->CurrentLight < DawnLight->MaxLight;
		// not while he is down: running dry is what killed him, and the line came up over the death screen
		const bool bLow = DawnLight->GetLightNormalized() < LowLightHint && (!DeathSystem || DeathSystem->IsAlive());
		if ((bAtShrine && !bWasAtShrine) || (bLow && !bWasLow))
		{
			if (UDBDDialogueSubsystem* Dialogue = GetGameInstance() ? GetGameInstance()->GetSubsystem<UDBDDialogueSubsystem>() : nullptr)
			{
				Dialogue->TriggerLine(bLow && !bWasLow ? TEXT("Hint.LightFailing") : TEXT("Hint.ShrineGlow"), -1.0f, nullptr, /*bIgnoreCombatState=*/true);
			}
		}
		bWasAtShrine = bAtShrine;
		bWasLow = bLow;
	}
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
		if (PauseAction)
			EIC->BindAction(PauseAction, ETriggerEvent::Started, this, &AAurenCharacter::TogglePause);
		if (LightStepAction)
			EIC->BindAction(LightStepAction, ETriggerEvent::Started, this, &AAurenCharacter::ActivateLightStep);
		if (SanctumAction)
			EIC->BindAction(SanctumAction, ETriggerEvent::Started, this, &AAurenCharacter::ActivateSanctum);
	}
}

// ── Movement ─────────────────────────────────────────────────────────────────

void AAurenCharacter::Move(const FInputActionValue& Value)
{
	FVector2D MovementVector = Value.Get<FVector2D>();
	if (bKneeling && MovementVector.SizeSquared() > 0.01f)
	{
		EndKneel();    // walking away from a prayer stands him up
	}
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
	// Pushing the mouse or the right stick up must look up. The project keeps Unreal's legacy input scales (pitch x -2.5),
	// which turn a raw "up" into "look down"; the IA_Look bindings carry no Negate (Unreal's templates do), so it is
	// flipped here, once, for both devices. (Measured with the harness: axis=MouseY,3,1 looked straight down before.)
	LookAxisVector.Y = -LookAxisVector.Y;
	if (const UDBDGameUserSettings* Settings = UDBDGameUserSettings::Get())
	{
		LookAxisVector *= Settings->LookSensitivity;
		if (Settings->bInvertLook)
		{
			LookAxisVector.Y = -LookAxisVector.Y;
		}
	}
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
	if (bKneeling || !DeathSystem || !DeathSystem->IsAlive()) return;
	if (Pulse && Pulse->ActivatePulse() && NativeAnim)
	{
		NativeAnim->PlayClip(TEXT("Pulse"));
		NotifyDialogueOfCombat();
	}
}

bool AAurenCharacter::HasAbility(EDBDAbility Ability) const
{
	const UDBDGameInstance* GI = Cast<UDBDGameInstance>(GetGameInstance());
	return !GI || GI->HasAbility(Ability);
}

void AAurenCharacter::ActivateLightStep()
{
	if (bKneeling || !DeathSystem || !DeathSystem->IsAlive() || !HasAbility(EDBDAbility::LightStep)) return;
	if (LightStep && LightStep->TryStep())
	{
		NotifyDialogueOfCombat();
	}
}

void AAurenCharacter::ActivateSanctum()
{
	if (bKneeling || !DeathSystem || !DeathSystem->IsAlive() || !HasAbility(EDBDAbility::Sanctum)) return;
	if (Sanctum && Sanctum->TryPlant() && NativeAnim)
	{
		NativeAnim->PlayClip(TEXT("Pulse"));   // the same raised-hands release reads as planting light
	}
}

void AAurenCharacter::BeamStart()
{
	if (bKneeling || !HasAbility(EDBDAbility::Beam)) return;
	if (Beam)
	{
		Beam->StartBeam();
		if (NativeAnim && Beam->bBeamActive)
		{
			NativeAnim->PlayClip(TEXT("Beam"));
			NotifyDialogueOfCombat();
		}
	}
}

void AAurenCharacter::BeamStop()
{
	if (Beam)
	{
		Beam->StopBeam();
	}
	if (NativeAnim)
	{
		NativeAnim->StopClip(TEXT("Beam"));
	}
}

void AAurenCharacter::BeginKneel()
{
	if (bKneeling || !NativeAnim) return;
	bKneeling = true;
	DBDAudio::Play(this, TEXT("Kneel"));
	if (Beam && Beam->bBeamActive) Beam->StopBeam();
	GetCharacterMovement()->StopMovementImmediately();
	NativeAnim->PlayClip(TEXT("KneelStart"));
}

void AAurenCharacter::EndKneel()
{
	if (!bKneeling) return;
	bKneeling = false;
	if (NativeAnim)
	{
		NativeAnim->PlayClip(TEXT("KneelEnd"));
	}
}

void AAurenCharacter::HandleClipFinished(FName ClipName)
{
	// KneelStart holds its last frame; hand over to the breathing loop
	if (ClipName == TEXT("KneelStart") && bKneeling && NativeAnim)
	{
		NativeAnim->PlayClip(TEXT("KneelLoop"));
	}
}

void AAurenCharacter::RestoreInputAfterWake()
{
	EnableInput(Cast<APlayerController>(Controller));
}

void AAurenCharacter::GetUpAfterDeath()
{
	if (NativeAnim)
	{
		// He wakes where he fell: the Resurrect clip at speed, input returns as he gets to his feet.
		// (Not RestoreInputAfterWake itself - that is the timer that ends this, and replaying the
		// clip from it restarted it every time, so input never came back.)
		NativeAnim->ClearLatch();
		const float Length = NativeAnim->PlayClip(TEXT("Resurrect"), 2.4f);
		if (Length > 0.0f)
		{
			GetWorldTimerManager().SetTimer(InputRestoreTimer, this, &AAurenCharacter::RestoreInputAfterWake, Length * 0.86f, false);
			return;
		}
	}
	RestoreInputAfterWake();
}

AActor* AAurenCharacter::FindInteractTarget() const
{
	if (!GetWorld()) return nullptr;

	FVector Start = GetActorLocation();
	FVector End   = Start + GetActorForwardVector() * InteractReach;

	FHitResult Hit;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);

	bool bHit = GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params);
	if (!bHit || !Hit.GetActor()) return nullptr;

	AActor* Target = Hit.GetActor();
	if (!Target->Implements<UInteractable>()) return nullptr;
	if (!IInteractable::Execute_CanInteract(Target, const_cast<AAurenCharacter*>(this))) return nullptr;

	return Target;
}

AActor* AAurenCharacter::GetInteractTarget() const
{
	return FindInteractTarget();
}

void AAurenCharacter::Interact()
{
	if (AActor* Target = FindInteractTarget())
	{
		IInteractable::Execute_OnInteract(Target, this);
	}
}

void AAurenCharacter::TogglePause()
{
	if (APlayerController* PC = Cast<APlayerController>(Controller))
	{
		if (ADBDHUD* HUD = Cast<ADBDHUD>(PC->GetHUD()))
		{
			HUD->TogglePause();
		}
	}
}

// ── Death ─────────────────────────────────────────────────────────────────────

void AAurenCharacter::OnDeath_Implementation(AActor* DamageCauser, const FString& Cause)
{
	Super::OnDeath_Implementation(DamageCauser, Cause);

	if (UGameInstance* GI = GetGameInstance())
	{
		if (UDBDDialogueSubsystem* Dialogue = GI->GetSubsystem<UDBDDialogueSubsystem>())
		{
			Dialogue->PlayDeathScreen(Cause, DeathSystem ? DeathSystem->DeathCount : 1);
		}
	}

	if (Beam && Beam->bBeamActive)
	{
		Beam->StopBeam();
	}

	DBDAudio::Play(this, TEXT("Death"));

	UGraceComponent* Grace = GetGraceSystem();
	PendingLightRestore = (Grace && Grace->CanResurrect()) ? 0.30f : 0.20f;
	// A fall in Soren's fight starts the phase over and puts him back at a shrine far from the arena: with 20 % he reached the
	// drain with nothing to spend and fell again on the way in, every time. He comes back strong enough to cross to a pillar.
	for (TActorIterator<ASorenCharacter> It(GetWorld()); It; ++It)
	{
		if (It->IsFighting()) { PendingLightRestore = 0.80f; break; }
	}
	if (Grace && Grace->CanResurrect())
	{
		Grace->AttemptResurrection();
	}

	GetCharacterMovement()->StopMovementImmediately();
	DisableInput(Cast<APlayerController>(Controller));

	float MontageDuration = 2.0f;
	if (NativeAnim)
	{
		bKneeling = false;
		const float Length = NativeAnim->PlayClip(TEXT("Death"));
		if (Length > 0.0f)
		{
			MontageDuration = Length + 0.9f;   // let the body settle before the world takes him back
		}
	}
	else if (DeathMontage)
	{
		float PlayedDuration = PlayAnimMontage(DeathMontage);
		if (PlayedDuration > 0.0f)
		{
			MontageDuration = PlayedDuration;
		}
	}

	GetWorldTimerManager().SetTimer(
		RespawnTimer,
		this,
		&AAurenCharacter::ExecuteRespawn,
		MontageDuration,
		false);

	// Black before the cut to the shrine: the jump, and the ground there being built, are never seen.
	GetWorldTimerManager().SetTimer(RespawnFadeTimer, FTimerDelegate::CreateWeakLambda(this, [this]()
	{
		APlayerController* PC = Cast<APlayerController>(Controller);
		if (PC && PC->PlayerCameraManager)
		{
			PC->PlayerCameraManager->StartCameraFade(0.0f, 1.0f, RespawnFadeOut, FLinearColor::Black, false, /*bHoldWhenFinished=*/true);
		}
	}), FMath::Max(0.05f, MontageDuration - RespawnFadeOut), false);
}

void AAurenCharacter::ExecuteRespawn()
{
	UDeathSystemComponent* Death = GetDeathSystem();
	if (Death)
	{
		Death->AcceptGrace();
	}
	APlayerController* PC = Cast<APlayerController>(Controller);
	if (PC && PC->PlayerCameraManager)
	{
		PC->PlayerCameraManager->StartCameraFade(1.0f, 0.0f, RespawnFadeIn, FLinearColor::Black, false, false);
	}

	if (DawnLight)
	{
		DawnLight->RestoreLight(PendingLightRestore);
	}

	// Death latched the animation: without this he came back standing in his death pose. Get up
	// the way he does at the start of the game (Resurrect, sped up); input returns as he stands.
	DBDAudio::Play(this, TEXT("Respawn"));
	GetUpAfterDeath();
}

#if !UE_BUILD_SHIPPING
// -- Playtest console commands --------------------------------------------------------------------------

void AAurenCharacter::DBDGoto(const FString& Region)
{
	UDBDGameInstance* GI = Cast<UDBDGameInstance>(GetGameInstance());
	if (!GI) return;

	const FString R = Region.ToLower();
	const TCHAR* Level = nullptr;
	int32 Stage = 0;   // how many of the three abilities Auren would have been given by the start of this region
	if (R.StartsWith(TEXT("a")))      { Level = TEXT("Lvl_AshenRise"); Stage = 0; }
	else if (R.StartsWith(TEXT("v"))) { Level = TEXT("Lvl_Veilwood"); Stage = 1; }
	else if (R.StartsWith(TEXT("c"))) { Level = TEXT("Lvl_CathedralOfSilence"); Stage = 2; }
	else if (R.StartsWith(TEXT("d")) || R.StartsWith(TEXT("b"))) { Level = TEXT("Lvl_BreakingDawn"); Stage = 3; }
	if (!Level)
	{
		UE_LOG(LogTemp, Warning, TEXT("DBDGoto: use Ashen, Veil, Cathedral or Dawn"));
		return;
	}
	if (Stage >= 1) GI->UnlockAbility(EDBDAbility::Beam, false);
	if (Stage >= 2) GI->UnlockAbility(EDBDAbility::LightStep, false);
	if (Stage >= 3) GI->UnlockAbility(EDBDAbility::Sanctum, false);
	UGameplayStatics::OpenLevel(this, FName(*(FString(TEXT("/Game/Maps/Regions/")) + Level)));
}

void AAurenCharacter::DBDTp(float XMetres, float YMetres)
{
	const float X = XMetres * 100.0f, Y = YMetres * 100.0f;
	float Z = GetActorLocation().Z;
	for (TActorIterator<ADBDRegionActor> It(GetWorld()); It; ++It) { It->EnsureGroundAt(FVector(X, Y, 0.0f)); Z = It->GetGroundHeight(X, Y) + 130.0f; }
	SetActorLocation(FVector(X, Y, Z), false, nullptr, ETeleportType::TeleportPhysics);
}

void AAurenCharacter::DBDUnlockAll()
{
	if (UDBDGameInstance* GI = Cast<UDBDGameInstance>(GetGameInstance()))
	{
		GI->UnlockAbility(EDBDAbility::Beam, false);
		GI->UnlockAbility(EDBDAbility::LightStep, false);
		GI->UnlockAbility(EDBDAbility::Sanctum, false);
	}
}

void AAurenCharacter::DBDRefill()
{
	if (DawnLight) DawnLight->RestoreLight(DawnLight->MaxLight);
}

void AAurenCharacter::DBDMercy(int32 Purified, int32 Destroyed)
{
	if (UDBDGameInstance* GI = Cast<UDBDGameInstance>(GetGameInstance()))
	{
		while (GI->GetPurifiedCount() < Purified) GI->RegisterCorruptPurified();
		while (GI->GetDestroyedCount() < Destroyed) GI->RegisterCorruptDestroyed();
	}
}

#else
// Cheats are compiled out of Shipping: UHT needs the functions to exist, so they are empty.
void AAurenCharacter::DBDGoto(const FString&) {}
void AAurenCharacter::DBDTp(float, float) {}
void AAurenCharacter::DBDUnlockAll() {}
void AAurenCharacter::DBDRefill() {}
void AAurenCharacter::DBDMercy(int32, int32) {}
#endif
