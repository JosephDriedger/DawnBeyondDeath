#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "Abilities/DBDAbilityTypes.h"
#include "DBDHUD.generated.h"

class SDBDHUDWidget;

/**
 * ADBDHUD
 * The whole visible UI (DIALOGUE.md §6 - "the world is the HUD", kept deliberately minimal):
 * the Soren subtitle band, the purification caption, the death screen, the pause menu and the
 * interact prompt. Built as plain Slate (see DBDHUD.cpp) - there is no UMG widget blueprint to
 * author, so this needs nothing from the editor to work.
 *
 * Set as the project HUD class in Project Settings -> Maps & Modes (or on ADBDGameMode).
 */
UCLASS()
class DAWNBEYONDDEATH_API ADBDHUD : public AHUD
{
	GENERATED_BODY()

public:
	ADBDHUD();

	/** Bound to the Pause input action (see AAurenCharacter). No-ops if there is nothing to pause for. */
	UFUNCTION(BlueprintCallable, Category = "Dawn|HUD")
	void TogglePause();

	UFUNCTION(BlueprintPure, Category = "Dawn|HUD")
	bool IsPaused() const { return bPaused; }

	/** Pauses (if not already) and shows the Settings panel. */
	UFUNCTION(BlueprintCallable, Category = "Dawn|HUD")
	void OpenSettings();

	/** The game's last screen: a title over a full-screen fade (light after Purification, dark after Elimination). */
	void ShowEndCard(const FText& Title, const FText& Line, bool bLight);

	/** The upper-third notice the ability unlocks use, for any short instruction (the opening controls). */
	void ShowHint(const FText& Title, const FText& Hint);

	/** Arriving in a region: "I", "Ashen Rise", fading in and out in the upper third. */
	void ShowRegionTitle(const FText& Numeral, const FText& Name);

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	TSharedPtr<SDBDHUDWidget> HUDWidget;

	void HandleSubtitleChanged(const FText& Text);
	void HandleCaptionChanged(const FText& Text, AActor* AtActor);
	void HandleDeathLine(const FText& Line, bool bFullBeat);

	/** Pause menu's "Leave" - saves (same checkpoint behaviour as a shrine) and returns to the Main Menu. */
	void HandleLeaveToMainMenu();

	void HandleAbilityUnlocked(EDBDAbility Ability);

	void UpdateInteractPrompt();
	void UpdateCaptionPosition(float DeltaTime);

	/** The objective and its waymarker (DBDObjectives). */
	void UpdateObjectives(float DeltaTime);

	TWeakObjectPtr<AActor> CaptionAnchor;
	TWeakObjectPtr<class ADBDRegionActor> ObjectiveRegion;
	float ObjectiveSearch = 0.0f;
	/** The objective last written to the log (so a test walk shows the order a player is given them in). */
	int32 LoggedObjectiveKey = INDEX_NONE;
	bool bSorenFighting = false;
	bool bPaused = false;
};
