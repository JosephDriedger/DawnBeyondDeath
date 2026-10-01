#include "Game/DBDGameMode.h"
#include "Characters/AurenCharacter.h"
#include "Game/DBDHUD.h"
#include "Game/DBDMainMenuHUD.h"
#include "Game/DBDPlayerController.h"

ADBDGameMode::ADBDGameMode()
{
	DefaultPawnClass = AAurenCharacter::StaticClass();
	HUDClass = ADBDHUD::StaticClass();
	PlayerControllerClass = ADBDPlayerController::StaticClass();
}

void ADBDGameMode::BeginPlay()
{
	Super::BeginPlay();
}

void ADBDGameMode::InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage)
{
	Super::InitGame(MapName, Options, ErrorMessage);

	if (MapName.Contains(TEXT("MainMenu")))
	{
		DefaultPawnClass = nullptr;
		HUDClass = ADBDMainMenuHUD::StaticClass();
	}
}

void ADBDGameMode::OnRepentanceLevelChanged(uint8 NewLevel)
{
	// TODO: Drive world material parameter collections, enemy spawn weights, ambient audio
	UE_LOG(LogTemp, Log, TEXT("DBDGameMode: Repentance level changed to %d"), NewLevel);
}

void ADBDGameMode::OnPlayerDeparted()
{
	// TODO: Trigger end-state — world fully breaks, final cinematic
	UE_LOG(LogTemp, Log, TEXT("DBDGameMode: Player has departed. World breaks."));
}
