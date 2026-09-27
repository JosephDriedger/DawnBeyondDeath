#include "Game/DBDStoryDirector.h"

#include "Camera/CameraActor.h"
#include "Characters/EnemyCharacterBase.h"
#include "EngineUtils.h"
#include "Game/DBDGameInstance.h"
#include "GameFramework/PlayerController.h"
#include "TimerManager.h"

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
	const FVector CamLoc = FocusLoc + FVector(0.0f, 0.0f, 170.0f) - FocusFwd * 380.0f + Side * 160.0f;
	const FVector LookAt = FocusLoc + FVector(0.0f, 0.0f, 130.0f);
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
