#include "Game/DBDCutscene.h"

#include "Anim/DBDAnimInstance.h"
#include "Anim/DBDAnimLibrary.h"
#include "Characters/SorenCharacter.h"
#include "Components/CapsuleComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Game/DBDAssets.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"

// The stage: the figures a cutscene puts in front of the camera, the props they stand among or carry, the beam
// between two of them and the motes a figure bursts into. Playback (acts, actions, camera) is in DBDCutscene.cpp.

namespace
{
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
		if (UMaterialInterface* Gold = LoadObject<UMaterialInterface>(nullptr, DBDAssets::RestoreMaterialPath))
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

// ── Beam and motes ───────────────────────────────────────────────────────────

void ADBDCutscenePlayer::StartBeam(const FDBDCutActionDef& A)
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

void ADBDCutscenePlayer::StopBeam()
{
	BeamFrom = BeamTo = INDEX_NONE;
	if (BeamMesh) BeamMesh->SetVisibility(false);
	if (BeamLight) BeamLight->SetVisibility(false);
}

void ADBDCutscenePlayer::Burst(ACharacter* C, const FDBDCutActionDef& A)
{
	// The figure comes apart into dark motes that drift up and shrink away.
	UMaterialInterface* Dark = LoadObject<UMaterialInterface>(nullptr, DBDAssets::DarkStoneMaterialPath);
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
			SetFigureGlow(i, FMath::Lerp(F.GlowFrom, F.GlowTo, Ease(F.GlowTime / F.GlowDuration)));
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
			P.Strength = FMath::Lerp(P.StrengthFrom, P.StrengthTo, Ease(P.StrengthTime / P.StrengthDuration));
			if (UMaterialInstanceDynamic* MID = P.MID.Get()) MID->SetScalarParameterValue(TEXT("Strength"), P.Strength);
		}
		if (P.LightDuration > 0.0f && P.LightTime < P.LightDuration)
		{
			P.LightTime = FMath::Min(P.LightTime + DeltaSeconds, P.LightDuration);
			P.LightNow = FMath::Lerp(P.LightFrom, P.LightTo, Ease(P.LightTime / P.LightDuration));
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
			const float Alpha = Ease(P.HandTime / P.HandDuration);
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
