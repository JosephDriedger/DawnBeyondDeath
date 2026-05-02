#include "Game/DBDGameMode.h"
#include "Characters/AurenCharacter.h"

ADBDGameMode::ADBDGameMode()
{
	DefaultPawnClass = AAurenCharacter::StaticClass();
}

void ADBDGameMode::BeginPlay()
{
	Super::BeginPlay();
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
