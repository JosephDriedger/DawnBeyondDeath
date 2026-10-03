#include "Game/DBDCutscene.h"
#include "Game/DBDAudio.h"

#include "Camera/CameraActor.h"
#include "Camera/CameraComponent.h"
#include "Camera/PlayerCameraManager.h"
#include "Characters/DBDCharacterBase.h"
#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Game/DBDAssets.h"
#include "Game/DBDDialogueSubsystem.h"
#include "Game/DBDMemories.h"
#include "Anim/DBDAnimInstance.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "Materials/MaterialInterface.h"
#include "World/DBDRegionActor.h"

// Playback: acts, actions, lines, the camera and the grade. What stands on the stage (figures, props, the beam,
// motes) is in DBDCutsceneStage.cpp.

namespace
{
	ADBDRegionActor* CutRegion(UWorld* World)
	{
		for (TActorIterator<ADBDRegionActor> It(World); It; ++It) return *It;
		return nullptr;
	}
}

float FDBDCutActDef::Length() const
{
	float L = 0.0f;
	for (const FDBDCutShotDef& S : Shots) L += S.Duration;
	return FMath::Max(L, Duration);
}

float ADBDCutscenePlayer::Ease(float A)
{
	A = FMath::Clamp(A, 0.0f, 1.0f);
	return A * A * (3.0f - 2.0f * A);
}

ADBDCutscenePlayer::ADBDCutscenePlayer()
{
	PrimaryActorTick.bCanEverTick = true;
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Root")));
}

FName ADBDCutscenePlayer::GetActId() const
{
	return Def.Acts.IsValidIndex(ActIndex) ? Def.Acts[ActIndex].Id : NAME_None;
}

ACharacter* ADBDCutscenePlayer::GetFigure(int32 Index) const
{
	return Figures.IsValidIndex(Index) ? Figures[Index].Char.Get() : nullptr;
}

FVector ADBDCutscenePlayer::ToWorld(const FVector& Local) const
{
	return Act().Stage().TransformPosition(Local);
}

float ADBDCutscenePlayer::ToWorldYaw(float LocalYaw) const
{
	return Act().Yaw + LocalYaw;
}

void ADBDCutscenePlayer::Play(const FDBDCutsceneDef& InDef)
{
	Def = InDef;
	if (Def.bLockPlayer)
	{
		if (UDBDAudioDirector* Audio = UDBDAudioDirector::Get(this)) Audio->SetDuck(0.7f);
	}
	else
	{
		DBDAudio::Play(this, TEXT("Memory_In"), 0.8f);   // a memory: the world hushes and a swell rises
	}
	for (FDBDCutActDef& A : Def.Acts)
	{
		A.Actions.StableSort([](const FDBDCutActionDef& X, const FDBDCutActionDef& Y) { return X.At < Y.At; });
		A.Lines.StableSort([](const FDBDCutLineDef& X, const FDBDCutLineDef& Y) { return X.At < Y.At; });
	}
	if (Def.Acts.Num() == 0)
	{
		OnFinished.Broadcast();
		Destroy();
		return;
	}

	StoneMaterial = LoadObject<UMaterialInterface>(nullptr, DBDAssets::StoneMaterialPath);
	GlowMaterial = LoadObject<UMaterialInterface>(nullptr, DBDAssets::GlowMaterialPath);

	APlayerController* PC = GetWorld()->GetFirstPlayerController();
	if (Def.bLockPlayer)
	{
		ADBDKeepsakeLantern::SetCarriedHidden(GetWorld(), true);   // the scene brings its own lantern
		if (APawn* Pawn = PC ? PC->GetPawn() : nullptr)
		{
			Pawn->DisableInput(PC);
			LockedPawn = Pawn;
		}
	}

	Camera = Def.bLockPlayer ? GetWorld()->SpawnActor<ACameraActor>(GetActorLocation(), FRotator::ZeroRotator) : nullptr;
	if (Camera)
	{
		UCameraComponent* Cam = Camera->GetCameraComponent();
		// Letterboxed - a cutscene should look like one.
		Cam->SetConstraintAspectRatio(true);
		Cam->SetAspectRatio(2.39f);
		if (PC) PC->SetViewTarget(Camera);
	}

	bPlaying = true;
	UE_LOG(LogTemp, Display, TEXT("Cutscene %s: %d acts."), *Def.Id.ToString(), Def.Acts.Num());
	BeginAct(0);
}

void ADBDCutscenePlayer::BeginAct(int32 Index)
{
	ActIndex = Index;
	ActTime = 0.0f;
	NextAction = 0;
	NextLine = 0;
	bFadingOut = false;
	const FDBDCutActDef& A = Act();
	UE_LOG(LogTemp, Display, TEXT("Cutscene %s: act %s (%.1f s)."), *Def.Id.ToString(), *A.Id.ToString(), A.Length());

	// The ground first (figures are placed on it), then the figures, then what they hold.
	Props.SetNum(A.Props.Num());
	for (int32 i = 0; i < A.Props.Num(); ++i)
	{
		if (A.Props[i].Figure == INDEX_NONE) Props[i] = SpawnProp(A.Props[i]);
	}
	Figures.Reset();
	for (const FDBDCutFigureDef& F : A.Figures)
	{
		SpawnFigure(F);
	}
	for (int32 i = 0; i < A.Props.Num(); ++i)
	{
		if (A.Props[i].Figure != INDEX_NONE) Props[i] = SpawnProp(A.Props[i]);
	}

	if (!Def.bLockPlayer)
	{
		return;
	}
	ApplyGrade(A.Grade);
	SetSky(A.Grade.bSky ? &A.Grade : nullptr);

	if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
	{
		if (PC->PlayerCameraManager)
		{
			if (A.FadeIn > 0.0f)
			{
				PC->PlayerCameraManager->StartCameraFade(1.0f, 0.0f, A.FadeIn, A.FadeInColor, false, false);
			}
			else
			{
				PC->PlayerCameraManager->StopCameraFade();
			}
		}
	}
	UpdateCamera();
}

void ADBDCutscenePlayer::EndAct()
{
	for (FFigureState& F : Figures)
	{
		ACharacter* C = F.Char.Get();
		if (!C) continue;
		if (F.bSpawned)
		{
			C->Destroy();
		}
		else if (F.SavedWalkSpeed > 0.0f)
		{
			C->GetCharacterMovement()->MaxWalkSpeed = F.SavedWalkSpeed;
		}
	}
	Figures.Reset();

	for (FPropState& P : Props)
	{
		if (UPointLightComponent* L = P.Light.Get()) L->DestroyComponent();
		if (UStaticMeshComponent* M = P.Mesh.Get()) M->DestroyComponent();
	}
	Props.Reset();

	for (FMote& M : Motes)
	{
		if (UStaticMeshComponent* C = M.Mesh.Get()) C->DestroyComponent();
	}
	Motes.Reset();

	StopBeam();
	Owned.Reset();
}

void ADBDCutscenePlayer::Finish()
{
	const FLinearColor LastColor = Act().FadeOutColor;
	const bool bFaded = Act().FadeOut > 0.0f;
	if (!Def.bHoldAtEnd)
	{
		EndAct();
	}
	bPlaying = false;
	if (Def.bLockPlayer)
	{
		if (UDBDAudioDirector* Audio = UDBDAudioDirector::Get(this)) Audio->SetDuck(0.0f);
	}
	else
	{
		DBDAudio::Play(this, TEXT("Memory_Out"), 0.8f);
	}
	if (Def.bLockPlayer)
	{
		SetSky(nullptr);
	}

	APlayerController* PC = GetWorld()->GetFirstPlayerController();
	if (Def.bLockPlayer && !Def.bHoldAtEnd && PC)
	{
		ADBDKeepsakeLantern::SetCarriedHidden(GetWorld(), false);
		if (APawn* Pawn = LockedPawn.Get())
		{
			PC->SetViewTarget(Pawn);
			Pawn->EnableInput(PC);
		}
		LockedPawn = nullptr;
		if (PC->PlayerCameraManager)
		{
			if (bFaded) PC->PlayerCameraManager->StartCameraFade(1.0f, 0.0f, 0.9f, LastColor, false, false);
			else PC->PlayerCameraManager->StopCameraFade();
		}
	}

	UE_LOG(LogTemp, Display, TEXT("Cutscene %s: finished."), *Def.Id.ToString());
	OnFinished.Broadcast();
	if (!Def.bHoldAtEnd)
	{
		Destroy();
	}
}

void ADBDCutscenePlayer::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (bPlaying && Def.Acts.IsValidIndex(ActIndex))
	{
		EndAct();
		if (Def.bLockPlayer)
		{
			SetSky(nullptr);
		}
	}
	if (APawn* Pawn = LockedPawn.Get())
	{
		APlayerController* PC = GetWorld() ? GetWorld()->GetFirstPlayerController() : nullptr;
		// Not while the world is being torn down (the ending's travel to the menu): the pawn has no controller by then.
		if (PC && Pawn->GetController() == PC && EndPlayReason == EEndPlayReason::Destroyed)
		{
			PC->SetViewTarget(Pawn);
			Pawn->EnableInput(PC);
		}
	}
	if (Camera)
	{
		Camera->Destroy();
		Camera = nullptr;
	}
	Super::EndPlay(EndPlayReason);
}

// ── Actions ──────────────────────────────────────────────────────────────────

void ADBDCutscenePlayer::RunAction(const FDBDCutActionDef& A)
{
	ACharacter* C = GetFigure(A.Figure);
	UDBDAnimInstance* Anim = AnimOf(A.Figure);
	switch (A.Kind)
	{
	case EDBDCutAction::Clip:
		if (Anim) Anim->PlayClip(A.Name);
		break;
	case EDBDCutAction::StopClip:
		if (Anim) Anim->StopClip(NAME_None, A.Duration > 0.0f ? A.Duration : -1.0f);
		break;
	case EDBDCutAction::Idle:
		if (Anim) Anim->SetIdleClip(A.Name);
		break;
	case EDBDCutAction::WalkTo:
		if (C)
		{
			FFigureState& F = Figures[A.Figure];
			F.bWalking = true;
			F.bTurning = false;
			F.WalkTarget = ToWorld(A.Location);
			if (A.Amount > 0.0f)
			{
				if (!F.bSpawned && F.SavedWalkSpeed <= 0.0f) F.SavedWalkSpeed = C->GetCharacterMovement()->MaxWalkSpeed;
				C->GetCharacterMovement()->MaxWalkSpeed = A.Amount;
			}
		}
		break;
	case EDBDCutAction::Face:
		if (C)
		{
			const ACharacter* T = GetFigure(A.Target);
			const FVector To = T ? T->GetActorLocation() : ToWorld(A.Location);
			FFigureState& F = Figures[A.Figure];
			F.TargetYaw = (To - C->GetActorLocation()).Rotation().Yaw;
			F.bTurning = true;
		}
		break;
	case EDBDCutAction::Place:
		if (C)
		{
			Figures[A.Figure].bWalking = false;
			Figures[A.Figure].bTurning = false;
			PlaceCharacter(C, A.Location, A.Amount);
		}
		break;
	case EDBDCutAction::Hide:
	case EDBDCutAction::Show:
	{
		const bool bHide = A.Kind == EDBDCutAction::Hide;
		if (C)
		{
			C->SetActorHiddenInGame(bHide);
		}
		else if (Props.IsValidIndex(A.Target))
		{
			if (UStaticMeshComponent* M = Props[A.Target].Mesh.Get()) M->SetHiddenInGame(bHide);
			if (UPointLightComponent* L = Props[A.Target].Light.Get()) L->SetHiddenInGame(bHide);
		}
		break;
	}
	case EDBDCutAction::Glow:
		if (C)
		{
			FFigureState& F = Figures[A.Figure];
			F.GlowFrom = F.GlowTime < F.GlowDuration
				? FMath::Lerp(F.GlowFrom, F.GlowTo, Ease(F.GlowTime / F.GlowDuration))
				: F.GlowTo;
			F.GlowTo = A.Color;
			F.GlowTime = 0.0f;
			F.GlowDuration = FMath::Max(A.Duration, 0.01f);
		}
		break;
	case EDBDCutAction::PropGlow:
		if (Props.IsValidIndex(A.Target))
		{
			FPropState& P = Props[A.Target];
			P.StrengthFrom = P.Strength;
			P.StrengthTo = A.Amount;
			P.StrengthTime = 0.0f;
			P.StrengthDuration = FMath::Max(A.Duration, 0.01f);
		}
		break;
	case EDBDCutAction::PropLight:
		if (Props.IsValidIndex(A.Target))
		{
			FPropState& P = Props[A.Target];
			P.LightFrom = P.LightNow;
			P.LightTo = A.Amount;
			P.LightTime = 0.0f;
			P.LightDuration = FMath::Max(A.Duration, 0.01f);
		}
		break;
	case EDBDCutAction::HandProp:
		if (C && Props.IsValidIndex(A.Target))
		{
			FPropState& P = Props[A.Target];
			if (UStaticMeshComponent* M = P.Mesh.Get())
			{
				M->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform);
				P.HandFrom = M->GetComponentLocation();
				P.HandTo = C;
				P.HandBone = A.Name;
				P.HandTime = 0.0f;
				P.HandDuration = FMath::Max(A.Duration, 0.01f);
				P.bHanding = true;
			}
		}
		break;
	case EDBDCutAction::Restore:
		if (ADBDCharacterBase* Base = Cast<ADBDCharacterBase>(C))
		{
			Base->BeginRestoration(A.Duration);
		}
		break;
	case EDBDCutAction::Beam:
		if (A.Amount <= 0.0f) StopBeam();
		else StartBeam(A);
		break;
	case EDBDCutAction::Burst:
		if (C) Burst(C, A);
		break;
	case EDBDCutAction::Call:
		if (A.Call) A.Call();
		break;
	}
}

// ── Tick ─────────────────────────────────────────────────────────────────────

void ADBDCutscenePlayer::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (!bPlaying || !Def.Acts.IsValidIndex(ActIndex)) return;

	ActTime += DeltaSeconds;
	const FDBDCutActDef& A = Act();

	while (A.Actions.IsValidIndex(NextAction) && A.Actions[NextAction].At <= ActTime)
	{
		RunAction(A.Actions[NextAction++]);
		if (!bPlaying) return;
	}
	while (A.Lines.IsValidIndex(NextLine) && A.Lines[NextLine].At <= ActTime)
	{
		const FDBDCutLineDef& L = A.Lines[NextLine++];
		if (UDBDDialogueSubsystem* Dialogue = GetGameInstance()->GetSubsystem<UDBDDialogueSubsystem>())
		{
			Dialogue->TriggerLine(L.Id, -1.0f, GetFigure(L.Figure), /*bIgnoreCombatState=*/true);
		}
	}

	UpdateFigures(DeltaSeconds);
	UpdateProps(DeltaSeconds);
	UpdateBeam();
	UpdateMotes(DeltaSeconds);
	UpdateCamera();

	const float Length = A.Length();
	if (Def.bLockPlayer && !bFadingOut && A.FadeOut > 0.0f && ActTime >= Length - A.FadeOut)
	{
		bFadingOut = true;
		if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
		{
			if (PC->PlayerCameraManager)
			{
				PC->PlayerCameraManager->StartCameraFade(0.0f, 1.0f, A.FadeOut, A.FadeOutColor, false, true);
			}
		}
	}

	if (ActTime >= Length)
	{
		if (Def.Acts.IsValidIndex(ActIndex + 1))
		{
			EndAct();
			BeginAct(ActIndex + 1);
		}
		else
		{
			Finish();
		}
	}
}

FVector ADBDCutscenePlayer::KeepInView(FVector Loc, const FVector& Look) const
{
	// Shots are authored around a stage that lands wherever the fight ended, so the ground there may rise above an
	// authored camera, or a pillar may stand between it and the figures. Lift it clear of the ground, then bring it in
	// in front of whatever blocks the view (only for shots of the figures - a view out over the land may look at a hill).
	FCollisionQueryParams Params(SCENE_QUERY_STAT(DBDCutCamera), false);
	for (const FFigureState& F : Figures) Params.AddIgnoredActor(F.Char.Get());
	const FCollisionObjectQueryParams Objects(ECC_WorldStatic);
	FHitResult Hit;
	if (GetWorld()->LineTraceSingleByObjectType(Hit, Loc + FVector(0, 0, 2000.0f), Loc - FVector(0, 0, 100.0f), Objects, Params))
	{
		Loc.Z = FMath::Max(Loc.Z, Hit.ImpactPoint.Z + CameraClearance);
	}
	if (FVector::Dist(Loc, Look) < 1200.0f && GetWorld()->LineTraceSingleByObjectType(Hit, Look, Loc, Objects, Params))
	{
		Loc = Hit.ImpactPoint + (Look - Loc).GetSafeNormal() * CameraClearance;
	}
	return Loc;
}

void ADBDCutscenePlayer::UpdateCamera()
{
	if (!Camera) return;
	const FDBDCutActDef& A = Act();
	if (A.Shots.Num() == 0) return;

	float T = ActTime;
	int32 Shot = 0;
	while (Shot < A.Shots.Num() - 1 && T > A.Shots[Shot].Duration)
	{
		T -= A.Shots[Shot].Duration;
		++Shot;
	}
	const FDBDCutShotDef& S = A.Shots[Shot];
	const float Alpha = Ease(T / FMath::Max(S.Duration, 0.01f));
	const FVector Look = ToWorld(FMath::Lerp(S.LookFrom, S.LookTo, Alpha));
	const FVector Loc = KeepInView(ToWorld(FMath::Lerp(S.From, S.To, Alpha)), Look);
	Camera->SetActorLocationAndRotation(Loc, (Look - Loc).Rotation());
	// Shots are authored as a 16:9 lens; the letterbox is wider, so widen the angle to keep the same height in frame.
	const float HalfTan = FMath::Tan(FMath::DegreesToRadians(S.Fov * 0.5f)) * (2.39f / (16.0f / 9.0f));
	Camera->GetCameraComponent()->SetFieldOfView(FMath::RadiansToDegrees(2.0f * FMath::Atan(HalfTan)));
}

// ── Look ─────────────────────────────────────────────────────────────────────

void ADBDCutscenePlayer::ApplyGrade(const FDBDCutGrade& Grade)
{
	if (!Camera) return;
	UCameraComponent* Cam = Camera->GetCameraComponent();
	FPostProcessSettings& S = Cam->PostProcessSettings;
	S = FPostProcessSettings();
	Cam->PostProcessBlendWeight = 1.0f;

	S.bOverride_ColorSaturation = true;
	S.ColorSaturation = FVector4(Grade.Saturation, Grade.Saturation, Grade.Saturation, 1.0f);
	S.bOverride_ColorGain = true;
	S.ColorGain = FVector4(Grade.Tint.R, Grade.Tint.G, Grade.Tint.B, 1.0f);
	S.bOverride_VignetteIntensity = true;
	S.VignetteIntensity = Grade.Vignette;
	S.bOverride_BloomIntensity = true;
	S.BloomIntensity = Grade.Bloom;
	if (Grade.Exposure != 0.0f)
	{
		const ADBDRegionActor* Region = CutRegion(GetWorld());
		S.bOverride_AutoExposureBias = true;
		S.AutoExposureBias = (Region ? Region->GetExposureBias() : 0.0f) + Grade.Exposure;
	}
}

void ADBDCutscenePlayer::SetSky(const FDBDCutGrade* Grade)
{
	ADBDRegionActor* Region = CutRegion(GetWorld());
	if (!Region) return;
	if (Grade)
	{
		Region->SetSkyOverride(Grade->SkyZenith, Grade->SkyHorizon, Grade->SkyGlow, Grade->Sun);
	}
	else
	{
		Region->ClearSkyOverride();
	}
}
