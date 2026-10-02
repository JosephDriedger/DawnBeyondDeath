#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "DBDGameMode.generated.h"

/**
 * ADBDGameMode
 * Game mode for Dawn Beyond Death.
 * Manages world state, Repentance-driven world changes, and session flow.
 */
UCLASS()
class DAWNBEYONDDEATH_API ADBDGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ADBDGameMode();

	/** Called by RepentanceComponent when the level changes */
	UFUNCTION(BlueprintCallable, Category="Dawn|World")
	void OnRepentanceLevelChanged(uint8 NewLevel);

	/** Called when Auren fully departs (no Grace, no return) */
	UFUNCTION(BlueprintCallable, Category="Dawn|World")
	void OnPlayerDeparted();

protected:
	virtual void BeginPlay() override;
	virtual UClass* GetDefaultPawnClassForController_Implementation(AController* InController) override;

	/**
	 * Switches HUDClass to ADBDMainMenuHUD and disables the default pawn when MapName is the Main
	 * Menu level, so the one global GameMode works for both gameplay and the menu without needing
	 * a per-level GameMode override in that level's World Settings.
	 */
	virtual void InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage) override;
};
