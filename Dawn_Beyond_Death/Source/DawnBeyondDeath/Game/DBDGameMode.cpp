#include "Game/DBDGameMode.h"
#include "Characters/AurenCharacter.h"
#include "Game/DBDHUD.h"
#include "Game/DBDMainMenuHUD.h"
#include "GameFramework/PlayerController.h"
#include "UObject/ConstructorHelpers.h"

ADBDGameMode::ADBDGameMode()
{
	// The pawn is the bare C++ class here, and BP_Auren (mesh, input mapping, ability assets) is loaded when the pawn is
	// spawned: loading it from this constructor pulls its Niagara systems in during engine start-up, before Niagara
	// has finished initialising its stateless emitter templates, which crashed a packaged build.
	DefaultPawnClass = AAurenCharacter::StaticClass();
	HUDClass = ADBDHUD::StaticClass();
	// The engine default, as BP_DBDGameMode used: ADBDPlayerController's Liminal input lock has never
	// been exercised against Auren's actual death/respawn flow, so it isn't switched on here.
	PlayerControllerClass = APlayerController::StaticClass();
}

UClass* ADBDGameMode::GetDefaultPawnClassForController_Implementation(AController* InController)
{
	if (DefaultPawnClass == AAurenCharacter::StaticClass())
	{
		if (UClass* BP = LoadClass<APawn>(nullptr, TEXT("/Game/Characters/Auren/BP_Auren.BP_Auren_C")))
		{
			return BP;
		}
	}
	return Super::GetDefaultPawnClassForController_Implementation(InController);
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
