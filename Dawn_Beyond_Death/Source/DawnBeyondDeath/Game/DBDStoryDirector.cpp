#include "Game/DBDStoryDirector.h"

#include "Camera/CameraActor.h"
#include "Characters/EnemyCharacterBase.h"
#include "EngineUtils.h"
#include "Game/DBDGameInstance.h"
#include "GameFramework/PlayerController.h"
#include "TimerManager.h"

namespace
{
	/**
	 * The establishing shot's camera: over his shoulder if nothing stands between, else the first of the other angles
	 * with a clear view (in the Cathedral the altar filled the frame), else the most open one, brought in front of what blocks it.
	 */
	FVector FindClearCamera(const UWorld* World, const AActor* Focus, const APawn* Pawn, const FVector& LookAt, const FVector& Fwd, const FVector& Side)
	{
		constexpr float LensRadius = 25.0f;
		const FVector2D Angles[] = {   // along his facing (negative = behind him), to his side
			{-380.0f, 160.0f}, {-380.0f, -160.0f}, {-250.0f, 330.0f}, {-250.0f, -330.0f}, {60.0f, 410.0f}, {60.0f, -410.0f}, {360.0f, 200.0f}, {360.0f, -200.0f}};

		FCollisionQueryParams Params(SCENE_QUERY_STAT(DBDStoryCamera), false, Focus);
		if (Pawn) Params.AddIgnoredActor(Pawn);
		const FCollisionObjectQueryParams Objects(ECC_WorldStatic);

		FVector Best = LookAt;
		float BestClear = -1.0f;
		for (const FVector2D& A : Angles)
		{
			const FVector Loc = LookAt + FVector(0.0f, 0.0f, 40.0f) + Fwd * A.X + Side * A.Y;
			FHitResult Hit;
			if (!World->SweepSingleByObjectType(Hit, LookAt, Loc, FQuat::Identity, Objects, FCollisionShape::MakeSphere(LensRadius), Params)) return Loc;
			if (Hit.Distance > BestClear) { BestClear = Hit.Distance; Best = Hit.Location; }
		}
		return Best;
	}
}

bool UDBDStoryDirector::TryFireBeat(FName BeatId)
{
	UDBDGameInstance* GI = Cast<UDBDGameInstance>(GetGameInstance());
	if (!GI || BeatId.IsNone() || GI->HasStoryBeatFired(BeatId))
	{
		return false;
	}
	GI->RegisterStoryBeatFired(BeatId);
	return true;
}

void UDBDStoryDirector::CutTo(AActor* Focus, float HoldSeconds, float BlendSeconds)
{
	UWorld* World = GetGameInstance() ? GetGameInstance()->GetWorld() : nullptr;
	if (!Focus || !World) return;

	APlayerController* PC = World->GetFirstPlayerController();
	if (!PC) return;
	APawn* Pawn = PC->GetPawn();

	// A close establishing shot of Focus - offset back and to the side along HIS OWN
	// facing, not the player's, so this reads clearly regardless of how far away the
	// player is standing (STORY.md Scene 3: "the camera catches a figure standing on a
	// ridge" - Soren can be hundreds of metres from Auren when this fires).
	const FVector FocusLoc = Focus->GetActorLocation();
	const FVector FocusFwd = Focus->GetActorForwardVector();
	const FVector Side = FVector::CrossProduct(FocusFwd, FVector::UpVector);
	const FVector LookAt = FocusLoc + FVector(0.0f, 0.0f, 130.0f);
	const FVector CamLoc = FindClearCamera(World, Focus, Pawn, LookAt, FocusFwd, Side);
	const FRotator CamRot = (LookAt - CamLoc).Rotation();

	if (!CutsceneCam)
	{
		CutsceneCam = World->SpawnActor<ACameraActor>(CamLoc, CamRot);
	}
	else
	{
		CutsceneCam->SetActorLocationAndRotation(CamLoc, CamRot);
	}

	if (Pawn)
	{
		Pawn->DisableInput(PC);
	}
	LockedController = PC;
	PC->SetViewTargetWithBlend(CutsceneCam, BlendSeconds);

	World->GetTimerManager().SetTimer(ReturnTimer, this, &UDBDStoryDirector::ReturnToPlayer, HoldSeconds, false);
}

void UDBDStoryDirector::ReturnToPlayer()
{
	UWorld* World = GetGameInstance() ? GetGameInstance()->GetWorld() : nullptr;
	if (World)
	{
		World->GetTimerManager().ClearTimer(ReturnTimer);
	}

	if (APlayerController* PC = LockedController.Get())
	{
		if (APawn* Pawn = PC->GetPawn())
		{
			PC->SetViewTargetWithBlend(Pawn, 0.5f);
			Pawn->EnableInput(PC);
		}
	}
	LockedController = nullptr;

	if (CutsceneCam)
	{
		CutsceneCam->Destroy();
		CutsceneCam = nullptr;
	}
}

void UDBDStoryDirector::SetEnemiesFrozen(bool bFrozen)
{
	UWorld* World = GetGameInstance() ? GetGameInstance()->GetWorld() : nullptr;
	if (!World) return;

	for (TActorIterator<AEnemyCharacterBase> It(World); It; ++It)
	{
		It->SetFrozen(bFrozen);
	}
}
