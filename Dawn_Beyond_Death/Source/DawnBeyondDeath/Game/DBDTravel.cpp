#include "Game/DBDTravel.h"

#include "Camera/PlayerCameraManager.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

namespace
{
	APlayerCameraManager* TravelCamera(UWorld* World)
	{
		APlayerController* PC = World ? World->GetFirstPlayerController() : nullptr;
		return PC ? PC->PlayerCameraManager.Get() : nullptr;
	}
}

void DBDTravel::FadeAndOpen(const UObject* WorldContext, FName Level, float Seconds)
{
	UWorld* World = GEngine ? GEngine->GetWorldFromContextObject(WorldContext, EGetWorldErrorMode::ReturnNull) : nullptr;
	if (!World) return;

	// One departure per level: a second click on New Game, or a gate touched twice, changes nothing. The mark is a tag on
	// the level's player controller, so it goes with the level.
	static const FName Pending(TEXT("DBDTravelPending"));
	APlayerController* PC = World->GetFirstPlayerController();
	if (PC && PC->Tags.Contains(Pending)) return;
	if (PC) PC->Tags.Add(Pending);

	if (PC && PC->IsPaused()) PC->SetPause(false);         // timers and fades do not run in a paused world
	if (APlayerCameraManager* Cam = TravelCamera(World))
	{
		Cam->StartCameraFade(0.0f, 1.0f, Seconds, FLinearColor::Black, false, /*bHoldWhenFinished=*/true);
	}

	FTimerHandle Handle;
	const TWeakObjectPtr<UWorld> WeakWorld = World;
	World->GetTimerManager().SetTimer(Handle, FTimerDelegate::CreateLambda([WeakWorld, Level]()
	{
		if (UWorld* W = WeakWorld.Get()) UGameplayStatics::OpenLevel(W, Level);
	}), FMath::Max(Seconds, 0.05f), false);
}

void DBDTravel::FadeIn(const UObject* WorldContext, float Seconds)
{
	UWorld* World = GEngine ? GEngine->GetWorldFromContextObject(WorldContext, EGetWorldErrorMode::ReturnNull) : nullptr;
	if (APlayerCameraManager* Cam = TravelCamera(World))
	{
		Cam->StartCameraFade(1.0f, 0.0f, Seconds, FLinearColor::Black, false, false);
	}
}
