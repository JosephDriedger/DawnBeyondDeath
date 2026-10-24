#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "DBDMainMenuHUD.generated.h"

class SDBDMainMenuWidget;

/**
 * ADBDMainMenuHUD
 * The title screen: New Game / Continue / Quit. Built as plain Slate (see DBDMainMenuHUD.cpp),
 * same approach as ADBDHUD - no UMG widget blueprint to author.
 *
 * Set as the active HUD class only for the Main Menu level - ADBDGameMode::InitGame swaps
 * HUDClass to this one when the loading map's name contains "MainMenu", so the project's single
 * global GameMode covers both gameplay and the menu.
 */
UCLASS()
class DAWNBEYONDDEATH_API ADBDMainMenuHUD : public AHUD
{
	GENERATED_BODY()

public:
	/** What the menu's buttons do (public so tests can press them). */
	void HandleNewGame();
	void HandleContinue();
	void HandleLoadSlot(int32 Slot);
	void HandleDeleteSlot(int32 Slot);
	void HandleQuit();

	ADBDMainMenuHUD();

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	/** Makes the menu from what the saves hold now (and again after one is deleted). */
	void BuildMenu();

	TSharedPtr<SDBDMainMenuWidget> MenuWidget;

};
