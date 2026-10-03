#include "Game/DBDCutscene.h"
#include "Game/DBDAssets.h"
#include "Game/DBDAudio.h"

#include "Anim/DBDAnimInstance.h"
#include "Anim/DBDAnimLibrary.h"
#include "Camera/CameraActor.h"
#include "Camera/CameraComponent.h"
#include "Camera/PlayerCameraManager.h"
#include "Characters/DBDCharacterBase.h"
#include "Characters/SorenCharacter.h"
#include "Components/CapsuleComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Game/DBDDialogueSubsystem.h"
#include "Game/DBDMemories.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"
#include "World/DBDRegionActor.h"

namespace
{
	float CutEase(float A)
	{
		A = FMath::Clamp(A, 0.0f, 1.0f);
		return A * A * (3.0f - 2.0f * A);
	}

	const TCHAR* CutFigureClass(EDBDCutFigure Who)
	{
		switch (Who)
		{
		case EDBDCutFigure::Auren:   return TEXT("/Game/Characters/Auren/BP_Auren.BP_Auren_C");
		case EDBDCutFigure::Corrupt: return TEXT("/Game/Characters/Corrupt/BP_Corrupt.BP_Corrupt_C");
		case EDBDCutFigure::Lurker:  return TEXT("/Game/Characters/Lurker/BP_Lurker.BP_Lurker_C");
		default:                     return TEXT("/Game/Characters/Soren/BP_Soren.BP_Soren_C");
		}
	}

	EDBDAnimCharacter CutAnimKind(EDBDCutFigure Who)
	{
		switch (Who)
		{
		case EDBDCutFigure::Auren:   return EDBDAnimCharacter::Auren;
		case EDBDCutFigure::Corrupt: return EDBDAnimCharacter::Corrupt;
		case EDBDCutFigure::Lurker:  return EDBDAnimCharacter::Lurker;
		default:                     return EDBDAnimCharacter::Soren;
		}
	}

	UStaticMesh* CutShapeMesh(EDBDCutShape Shape)
	{
		switch (Shape)
		{
		case EDBDCutShape::Sphere:   return LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Sphere.Sphere"));
		case EDBDCutShape::Cylinder: return LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
		default:                     return LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
		}
	}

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

// ─────────────────────────────────────────────────────────────────────────────
// ADBDCutsceneFigure
// ─────────────────────────────────────────────────────────────────────────────
ADBDCutsceneFigure::ADBDCutsceneFigure()
{
	PrimaryActorTick.bCanEverTick = true;
	// Needs a controller to walk (same as the enemies).
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
	bUseControllerRotationYaw = false;
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 360.0f, 0.0f);
	GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);
	GetMesh()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void ADBDCutsceneFigure::Setup(EDBDCutFigure Who, bool bGhost)
{
	// Same mesh, offset and capsule as the character's Blueprint.
	if (UClass* Class = LoadClass<ACharacter>(nullptr, CutFigureClass(Who)))
	{
		const ACharacter* CDO = Class->GetDefaultObject<ACharacter>();
		if (const USkeletalMeshComponent* From = CDO ? CDO->GetMesh() : nullptr)
		{
			GetMesh()->SetSkeletalMesh(From->GetSkeletalMeshAsset());
			GetMesh()->SetRelativeLocationAndRotation(From->GetRelativeLocation(), From->GetRelativeRotation());
			GetMesh()->SetRelativeScale3D(From->GetRelativeScale3D());
		}
		if (const UCapsuleComponent* Cap = CDO ? CDO->GetCapsuleComponent() : nullptr)
		{
			GetCapsuleComponent()->SetCapsuleSize(Cap->GetUnscaledCapsuleRadius(), Cap->GetUnscaledCapsuleHalfHeight());
		}
	}

	Anim = UDBDAnimLibrary::InstallNativeAnimation(this, CutAnimKind(Who));

	if (bGhost)
	{
		if (UMaterialInterface* Ghost = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Characters/Echo/MI_EchoGhost.MI_EchoGhost")))
		{
			for (int32 i = 0; i < GetMesh()->GetNumMaterials(); ++i)
			{
				GetMesh()->SetMaterial(i, Ghost);
			}
		}
	}
}

// ─────────────────────────────────────────────────────────────────────────────
// ADBDCutscenePlayer
// ─────────────────────────────────────────────────────────────────────────────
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

	StoneMaterial = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/World/Materials/MI_Dawn_Stone.MI_Dawn_Stone"));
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

	BeamFrom = BeamTo = INDEX_NONE;
	if (BeamMesh) BeamMesh->SetVisibility(false);
	if (BeamLight) BeamLight->SetVisibility(false);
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

// ── Figures and props ────────────────────────────────────────────────────────

float ADBDCutscenePlayer::GroundBelow(const FVector& World, const ACharacter* Ignore) const
{
	FCollisionQueryParams Params(SCENE_QUERY_STAT(DBDCutGround), false, Ignore);
	FCollisionObjectQueryParams Objects(ECC_WorldStatic);
	FHitResult Hit;
	if (GetWorld()->LineTraceSingleByObjectType(Hit, World + FVector(0, 0, 600.0f), World - FVector(0, 0, 6000.0f), Objects, Params))
	{
		return Hit.ImpactPoint.Z;
	}
	return World.Z;
}

void ADBDCutscenePlayer::PlaceCharacter(ACharacter* C, const FVector& Local, float LocalYaw)
{
	if (!C) return;
	FVector At = ToWorld(Local);
	At.Z = GroundBelow(At, C) + C->GetCapsuleComponent()->GetScaledCapsuleHalfHeight() + 2.0f;
	C->SetActorLocationAndRotation(At, FRotator(0.0f, ToWorldYaw(LocalYaw), 0.0f), false, nullptr, ETeleportType::TeleportPhysics);
	C->GetCharacterMovement()->StopMovementImmediately();
}

void ADBDCutscenePlayer::SpawnFigure(const FDBDCutFigureDef& F)
{
	FFigureState S;
	ACharacter* C = F.Existing.Get();
	if (!C)
	{
		FActorSpawnParameters Params;
		Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		ADBDCutsceneFigure* Fig = GetWorld()->SpawnActor<ADBDCutsceneFigure>(ADBDCutsceneFigure::StaticClass(), ToWorld(F.Location), FRotator::ZeroRotator, Params);
		if (Fig)
		{
			Fig->Setup(F.Who, F.bGhost);
			C = Fig;
			S.bSpawned = true;
			Owned.Add(Fig);
		}
	}
	S.Char = C;
	Figures.Add(S);
	const int32 Index = Figures.Num() - 1;
	if (!C) return;

	PlaceCharacter(C, F.Location, F.Yaw);
	{
		const FBoxSphereBounds B = C->GetMesh()->CalcBounds(C->GetMesh()->GetComponentTransform());
		const float Feet = C->GetActorLocation().Z - C->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
		UE_LOG(LogTemp, Display, TEXT("Cutscene figure %d (%s): mesh %.0f cm tall, mesh bottom %.0f above capsule bottom, at %s"),
		       Index, *C->GetName(), B.BoxExtent.Z * 2.0f, (B.Origin.Z - B.BoxExtent.Z) - Feet, *C->GetActorLocation().ToCompactString());
	}
	if (UDBDAnimInstance* Anim = AnimOf(Index))
	{
		// A character the cutscene borrows may still be lying in his Death clip (Auren, if the fight's
		// last blow landed while he was down): get him up before anything else plays.
		if (!S.bSpawned && Anim->IsLatchedDead())
		{
			Anim->ClearLatch();
			Anim->StopClip(NAME_None, 0.0f);
		}
		if (!F.Idle.IsNone()) Anim->SetIdleClip(F.Idle);
		if (!F.StartClip.IsNone()) Anim->PlayClip(F.StartClip);
	}
	if (F.Glow.A > 0.0f)
	{
		Figures[Index].GlowFrom = Figures[Index].GlowTo = F.Glow;
		SetFigureGlow(Index, F.Glow);
	}
	if (F.bYoung && S.bSpawned && C->GetMesh())
	{
		if (UMaterialInterface* Gold = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/World/Materials/M_DBD_Restore.M_DBD_Restore")))
		{
			UMaterialInstanceDynamic* MID = UMaterialInstanceDynamic::Create(Gold, this);
			MID->SetScalarParameterValue(TEXT("Restoration"), 1.0f);
			// Still a memory: the gold is a tint over the ghost, not a cutout of it.
			MID->SetScalarParameterValue(TEXT("MaxOpacity"), 0.35f);
			MID->SetVectorParameterValue(TEXT("Color"), FLinearColor(1.0f, 0.86f, 0.55f));
			C->GetMesh()->SetOverlayMaterial(MID);
			Owned.Add(MID);
		}
	}
	C->SetActorHiddenInGame(F.bHidden);
}

ADBDCutscenePlayer::FPropState ADBDCutscenePlayer::SpawnProp(const FDBDCutPropDef& P)
{
	FPropState S;
	UStaticMeshComponent* M = NewObject<UStaticMeshComponent>(this);
	M->SetMobility(EComponentMobility::Movable);
	M->SetStaticMesh(CutShapeMesh(P.Shape));
	M->SetCastShadow(!P.bGlow);
	if (P.bGlow)
	{
		M->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		if (GlowMaterial)
		{
			UMaterialInstanceDynamic* MID = UMaterialInstanceDynamic::Create(GlowMaterial, this);
			MID->SetVectorParameterValue(TEXT("Color"), P.Color);
			MID->SetScalarParameterValue(TEXT("Strength"), P.Strength);
			M->SetMaterial(0, MID);
			S.MID = MID;
		}
	}
	else
	{
		M->SetCollisionProfileName(TEXT("BlockAll"));
		if (StoneMaterial) M->SetMaterial(0, StoneMaterial);
	}
	M->SetupAttachment(GetRootComponent());
	M->RegisterComponent();

	ACharacter* Holder = Figures.IsValidIndex(P.Figure) ? Figures[P.Figure].Char.Get() : nullptr;
	if (Holder && Holder->GetMesh())
	{
		const FName Bone = Holder->GetMesh()->GetBoneIndex(P.Bone) != INDEX_NONE ? P.Bone : NAME_None;
		M->AttachToComponent(Holder->GetMesh(), FAttachmentTransformRules::SnapToTargetNotIncludingScale, Bone);
		M->SetRelativeLocation(P.Location);
		M->SetWorldScale3D(P.Size / 100.0f);
	}
	else
	{
		M->SetWorldLocationAndRotation(ToWorld(P.Location), FRotator(0.0f, Act().Yaw, 0.0f) + P.Rotation);
		M->SetWorldScale3D(P.Size / 100.0f);
	}
	M->SetHiddenInGame(P.bHidden);
	S.Mesh = M;
	S.Strength = S.StrengthFrom = S.StrengthTo = P.Strength;
	Owned.Add(M);

	if (P.Light > 0.0f)
	{
		UPointLightComponent* L = NewObject<UPointLightComponent>(this);
		L->SetMobility(EComponentMobility::Movable);
		L->SetupAttachment(M);
		L->RegisterComponent();
		L->SetAbsolute(false, false, true);
		L->SetIntensityUnits(ELightUnits::Lumens);
		L->SetIntensity(P.Light);
		L->SetAttenuationRadius(P.LightRadius);
		L->SetLightColor(P.Color);
		L->SetCastShadows(false);
		L->SetHiddenInGame(P.bHidden);
		S.Light = L;
		S.LightNow = S.LightFrom = S.LightTo = P.Light;
		Owned.Add(L);
	}
	return S;
}

UDBDAnimInstance* ADBDCutscenePlayer::AnimOf(int32 Index) const
{
	ACharacter* C = GetFigure(Index);
	return C && C->GetMesh() ? Cast<UDBDAnimInstance>(C->GetMesh()->GetAnimInstance()) : nullptr;
}

void ADBDCutscenePlayer::SetFigureGlow(int32 Index, const FLinearColor& Color)
{
	ACharacter* C = GetFigure(Index);
	if (!C) return;

	if (ASorenCharacter* Soren = Cast<ASorenCharacter>(C))
	{
		Soren->SetGlowOverride(true, Color, Color.A);
		return;
	}

	FFigureState& F = Figures[Index];
	UMaterialInstanceDynamic* MID = F.GlowMID.Get();
	if (!MID && GlowMaterial)
	{
		MID = UMaterialInstanceDynamic::Create(GlowMaterial, this);
		C->GetMesh()->SetOverlayMaterial(MID);
		F.GlowMID = MID;
		Owned.Add(MID);
	}
	if (MID)
	{
		MID->SetVectorParameterValue(TEXT("Color"), FLinearColor(Color.R, Color.G, Color.B, 1.0f));
		MID->SetScalarParameterValue(TEXT("Strength"), Color.A);
	}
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
				? FMath::Lerp(F.GlowFrom, F.GlowTo, CutEase(F.GlowTime / F.GlowDuration))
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
		if (A.Amount <= 0.0f)
		{
			BeamFrom = BeamTo = INDEX_NONE;
			if (BeamMesh) BeamMesh->SetVisibility(false);
			if (BeamLight) BeamLight->SetVisibility(false);
		}
		else
		{
			BeamFrom = A.Figure;
			BeamTo = A.Target;
			if (!BeamMesh)
			{
				BeamMesh = NewObject<UStaticMeshComponent>(this);
				BeamMesh->SetMobility(EComponentMobility::Movable);
				BeamMesh->SetStaticMesh(CutShapeMesh(EDBDCutShape::Cylinder));
				BeamMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
				BeamMesh->SetCastShadow(false);
				BeamMesh->SetupAttachment(GetRootComponent());
				BeamMesh->RegisterComponent();
				BeamMesh->SetUsingAbsoluteLocation(true);
				BeamMesh->SetUsingAbsoluteRotation(true);
				BeamMesh->SetUsingAbsoluteScale(true);
				BeamLight = NewObject<UPointLightComponent>(this);
				BeamLight->SetMobility(EComponentMobility::Movable);
				BeamLight->SetupAttachment(GetRootComponent());
				BeamLight->RegisterComponent();
				BeamLight->SetUsingAbsoluteLocation(true);
				BeamLight->SetIntensityUnits(ELightUnits::Lumens);
				BeamLight->SetAttenuationRadius(900.0f);
				BeamLight->SetCastShadows(false);
			}
			if (GlowMaterial)
			{
				UMaterialInstanceDynamic* MID = UMaterialInstanceDynamic::Create(GlowMaterial, this);
				MID->SetVectorParameterValue(TEXT("Color"), A.Color);
				MID->SetScalarParameterValue(TEXT("Strength"), A.Amount);
				BeamMesh->SetMaterial(0, MID);
			}
			BeamLight->SetLightColor(A.Color);
			BeamLight->SetIntensity(4000.0f * A.Amount);
			BeamMesh->SetVisibility(true);
			BeamLight->SetVisibility(true);
			UpdateBeam();
		}
		break;
	case EDBDCutAction::Burst:
		if (C)
		{
			UMaterialInterface* Dark = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/World/Materials/MI_Dawn_DarkStone.MI_Dawn_DarkStone"));
			const float HalfH = C->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
			const int32 Count = A.Amount > 0.0f ? FMath::RoundToInt(A.Amount) : 60;
			for (int32 i = 0; i < Count; ++i)
			{
				UStaticMeshComponent* M = NewObject<UStaticMeshComponent>(this);
				M->SetMobility(EComponentMobility::Movable);
				M->SetStaticMesh(CutShapeMesh(i % 3 == 0 ? EDBDCutShape::Box : EDBDCutShape::Sphere));
				M->SetCollisionEnabled(ECollisionEnabled::NoCollision);
				M->SetCastShadow(false);
				if (Dark) M->SetMaterial(0, Dark);
				M->SetupAttachment(GetRootComponent());
				M->RegisterComponent();
				const FVector Off(FMath::FRandRange(-30.0f, 30.0f), FMath::FRandRange(-30.0f, 30.0f), FMath::FRandRange(-HalfH, HalfH * 0.9f));
				M->SetWorldLocationAndRotation(C->GetActorLocation() + Off, FRotator(FMath::FRand() * 360.0f, FMath::FRand() * 360.0f, 0.0f));
				FMote Mote;
				Mote.Mesh = M;
				Mote.Scale = FMath::FRandRange(0.04f, 0.11f);
				Mote.Life = FMath::FRandRange(1.6f, 3.4f) + (A.Duration > 0.0f ? FMath::FRand() * A.Duration : 0.0f);
				Mote.Velocity = FVector(Off.X * 2.0f, Off.Y * 2.0f, FMath::FRandRange(60.0f, 220.0f));
				M->SetWorldScale3D(FVector(Mote.Scale));
				Motes.Add(Mote);
				Owned.Add(M);
			}
		}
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
	const float Alpha = CutEase(T / FMath::Max(S.Duration, 0.01f));
	const FVector Loc = ToWorld(FMath::Lerp(S.From, S.To, Alpha));
	const FVector Look = ToWorld(FMath::Lerp(S.LookFrom, S.LookTo, Alpha));
	Camera->SetActorLocationAndRotation(Loc, (Look - Loc).Rotation());
	// Shots are authored as a 16:9 lens; the letterbox is wider, so widen the angle to keep the same height in frame.
	const float HalfTan = FMath::Tan(FMath::DegreesToRadians(S.Fov * 0.5f)) * (2.39f / (16.0f / 9.0f));
	Camera->GetCameraComponent()->SetFieldOfView(FMath::RadiansToDegrees(2.0f * FMath::Atan(HalfTan)));
}

void ADBDCutscenePlayer::UpdateFigures(float DeltaSeconds)
{
	for (int32 i = 0; i < Figures.Num(); ++i)
	{
		FFigureState& F = Figures[i];
		ACharacter* C = F.Char.Get();
		if (!C) continue;

		if (F.bWalking)
		{
			const FVector To = F.WalkTarget - C->GetActorLocation();
			if (To.Size2D() < 25.0f)
			{
				F.bWalking = false;
			}
			else
			{
				C->AddMovementInput(FVector(To.X, To.Y, 0.0f).GetSafeNormal());
			}
		}
		else if (F.bTurning)
		{
			const FRotator Now = C->GetActorRotation();
			const FRotator Want(0.0f, F.TargetYaw, 0.0f);
			const FRotator Next = FMath::RInterpTo(Now, Want, DeltaSeconds, 5.0f);
			C->SetActorRotation(Next);
			if (FMath::Abs(FRotator::NormalizeAxis(Next.Yaw - F.TargetYaw)) < 1.0f) F.bTurning = false;
		}

		if (F.GlowDuration > 0.0f && F.GlowTime < F.GlowDuration)
		{
			F.GlowTime = FMath::Min(F.GlowTime + DeltaSeconds, F.GlowDuration);
			SetFigureGlow(i, FMath::Lerp(F.GlowFrom, F.GlowTo, CutEase(F.GlowTime / F.GlowDuration)));
		}
	}
}

void ADBDCutscenePlayer::UpdateProps(float DeltaSeconds)
{
	for (FPropState& P : Props)
	{
		if (P.StrengthDuration > 0.0f && P.StrengthTime < P.StrengthDuration)
		{
			P.StrengthTime = FMath::Min(P.StrengthTime + DeltaSeconds, P.StrengthDuration);
			P.Strength = FMath::Lerp(P.StrengthFrom, P.StrengthTo, CutEase(P.StrengthTime / P.StrengthDuration));
			if (UMaterialInstanceDynamic* MID = P.MID.Get()) MID->SetScalarParameterValue(TEXT("Strength"), P.Strength);
		}
		if (P.LightDuration > 0.0f && P.LightTime < P.LightDuration)
		{
			P.LightTime = FMath::Min(P.LightTime + DeltaSeconds, P.LightDuration);
			P.LightNow = FMath::Lerp(P.LightFrom, P.LightTo, CutEase(P.LightTime / P.LightDuration));
			if (UPointLightComponent* L = P.Light.Get()) L->SetIntensity(P.LightNow);
		}
		if (P.bHanding)
		{
			UStaticMeshComponent* M = P.Mesh.Get();
			ACharacter* To = P.HandTo.Get();
			if (!M || !To) { P.bHanding = false; continue; }
			USkeletalMeshComponent* Mesh = To->GetMesh();
			const FName Bone = Mesh->GetBoneIndex(P.HandBone) != INDEX_NONE ? P.HandBone : NAME_None;
			const FVector Target = Bone.IsNone() ? To->GetActorLocation() : Mesh->GetSocketLocation(Bone);
			P.HandTime += DeltaSeconds;
			const float Alpha = CutEase(P.HandTime / P.HandDuration);
			// A small arc, as if lifted across.
			M->SetWorldLocation(FMath::Lerp(P.HandFrom, Target, Alpha) + FVector(0, 0, 25.0f * FMath::Sin(Alpha * PI)));
			if (P.HandTime >= P.HandDuration)
			{
				P.bHanding = false;
				const FVector Scale = M->GetComponentScale();
				M->AttachToComponent(Mesh, FAttachmentTransformRules::SnapToTargetNotIncludingScale, Bone);
				M->SetWorldScale3D(Scale);
			}
		}
	}
}

void ADBDCutscenePlayer::UpdateBeam()
{
	if (!BeamMesh || BeamFrom == INDEX_NONE) return;
	ACharacter* From = GetFigure(BeamFrom);
	ACharacter* To = GetFigure(BeamTo);
	if (!From || !To) return;

	USkeletalMeshComponent* Mesh = From->GetMesh();
	const FVector Start = Mesh && Mesh->GetBoneIndex(TEXT("RightHand")) != INDEX_NONE
		? Mesh->GetSocketLocation(TEXT("RightHand"))
		: From->GetActorLocation() + From->GetActorForwardVector() * 40.0f + FVector(0, 0, 40.0f);
	const FVector End = To->GetActorLocation() + FVector(0, 0, 10.0f);
	const FVector Dir = End - Start;
	const float Len = Dir.Size();
	if (Len < 1.0f) return;

	BeamMesh->SetWorldLocationAndRotation((Start + End) * 0.5f, FRotationMatrix::MakeFromZ(Dir / Len).Rotator());
	BeamMesh->SetWorldScale3D(FVector(0.07f, 0.07f, Len / 100.0f));
	BeamLight->SetWorldLocation(End - Dir / Len * 40.0f);
}

void ADBDCutscenePlayer::UpdateMotes(float DeltaSeconds)
{
	for (int32 i = Motes.Num() - 1; i >= 0; --i)
	{
		FMote& M = Motes[i];
		UStaticMeshComponent* C = M.Mesh.Get();
		M.Age += DeltaSeconds;
		if (!C || M.Age >= M.Life)
		{
			if (C) C->DestroyComponent();
			Motes.RemoveAtSwap(i);
			continue;
		}
		M.Velocity.Z += 40.0f * DeltaSeconds;
		C->SetWorldLocation(C->GetComponentLocation() + M.Velocity * DeltaSeconds);
		C->AddLocalRotation(FRotator(90.0f * DeltaSeconds, 60.0f * DeltaSeconds, 0.0f));
		C->SetWorldScale3D(FVector(M.Scale * (1.0f - M.Age / M.Life)));
	}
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
