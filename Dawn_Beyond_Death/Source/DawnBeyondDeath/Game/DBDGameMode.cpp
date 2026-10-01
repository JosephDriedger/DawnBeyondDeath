#include "Game/DBDGameMode.h"
#include "Characters/AurenCharacter.h"
#include "Game/DBDHUD.h"
#include "Game/DBDMainMenuHUD.h"
#include "GameFramework/PlayerController.h"
#include "UObject/ConstructorHelpers.h"

ADBDGameMode::ADBDGameMode()
{
	// BP_Auren carries the mesh, input mapping and ability assets; the bare C++ class has none.
	static ConstructorHelpers::FClassFinder<APawn> AurenBP(TEXT("/Game/Characters/Auren/BP_Auren"));
	DefaultPawnClass = AurenBP.Succeeded() ? AurenBP.Class : TSubclassOf<APawn>(AAurenCharacter::StaticClass());
	HUDClass = ADBDHUD::StaticClass();
	// The engine default, as BP_DBDGameMode used: ADBDPlayerController's Liminal input lock has never
	// been exercised against Auren's actual death/respawn flow, so it isn't switched on here.
	PlayerControllerClass = APlayerController::StaticClass();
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
