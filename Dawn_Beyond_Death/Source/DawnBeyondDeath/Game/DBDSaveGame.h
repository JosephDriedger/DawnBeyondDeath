#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "DBDSaveGame.generated.h"

/**
 * UDBDSaveGame
 * Everything UDBDGameInstance needs to resume a playthrough across game sessions (not just the
 * in-memory level-transition snapshot it already carries): which region to return to, the last
 * shrine touched there (Auren's resurrection anchor - see AShrineActor), and the run's
 * accumulated state. Written to disk via UDBDGameInstance::WriteSaveGame, read back via
 * LoadSaveGameAndTravel.
 */
UCLASS()
class DAWNBEYONDDEATH_API UDBDSaveGame : public USaveGame
{
	GENERATED_BODY()

public:
	/** Full package path (e.g. "/Game/Maps/Regions/Lvl_Veilwood") so OpenLevel is never ambiguous. */
	UPROPERTY()
	FString LastLevelName;

	/** NAME_None if no shrine has been touched yet in that level - Continue uses the region's own entrance. */
	UPROPERTY()
	FName LastShrineId = NAME_None;

	UPROPERTY()
	int32 TotalDeathCount = 0;

	UPROPERTY()
	float RepentanceNormalized = 0.0f;

	UPROPERTY()
	float GraceNormalized = 0.0f;

	UPROPERTY()
	TArray<FName> TouchedShrineIds;

	UPROPERTY()
	TArray<FName> FiredStoryBeats;

	/** Bit per EDBDAbility (FINALE.md §2). */
	UPROPERTY()
	int32 UnlockedAbilityMask = 0;

	/** Corrupts purified / destroyed this run - decides the ending (FINALE.md §5). */
	UPROPERTY()
	int32 PurifiedCount = 0;

	UPROPERTY()
	int32 DestroyedCount = 0;

	/** When it was written (UTC); a save from before this field existed reads as the oldest. */
	UPROPERTY()
	FDateTime SavedAt = FDateTime(0);
};
