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

	FVector CamLoc = Focus->GetActorLocation();
	FRotator CamRot = FRotator::ZeroRotator;
	if (Pawn)
	{
		const FVector ToFocus = Focus->GetActorLocation() - Pawn->GetActorLocation();
		const FVector Side = FVector::CrossProduct(ToFocus.GetSafeNormal2D(), FVector::UpVector);
		CamLoc = Pawn->GetActorLocation() + FVector(0.0f, 0.0f, 160.0f) + ToFocus.GetSafeNormal2D() * 250.0f + Side * 180.0f;
		CamRot = (Focus->GetActorLocation() - CamLoc).Rotation();
	}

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
