#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "Components/DeathSystemComponent.h"
#include "DBDPlayerController.generated.h"

/**
 * ADBDPlayerController
 * Bridges the DeathSystem's Liminal state to UI sequences and input management.
 *
 * When the owned pawn enters Liminal state (soul threshold between death and return):
 *   - Gameplay input on the pawn is paused.
 *   - OnEnterLiminalState fires — override in Blueprint to show the grace UI,
 *     play the threshold audio cue, and bind an accept-grace prompt.
 *
 * When the Liminal window resolves (grace accepted or window expired):
 *   - Input is restored.
 *   - OnExitLiminalState(bGraceAccepted) fires for camera / cinematic work.
 *
 * AcceptGrace() spends Grace and calls DeathSystem::AcceptGrace(). It silently
 * no-ops if Grace is insufficient so the window keeps ticking until departure.
 *
 * Set BP_PlayerController as the project's default player controller class.
 */
UCLASS()
class DAWNBEYONDDEATH_API ADBDPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	ADBDPlayerController();

	// ── Blueprint lifecycle hooks ─────────────────────────────────────────────
	/**
	 * Fires when Auren crosses into the Liminal (soul threshold) state.
	 * WindowSeconds = the full liminal duration — drive a countdown widget with it.
	 * Override in Blueprint: fade in UI, play audio cue, bind accept prompt.
	 */
	UFUNCTION(BlueprintImplementableEvent, Category="Dawn|Death")
	void OnEnterLiminalState(float WindowSeconds);

	/**
	 * Fires when the Liminal window resolves.
	 * bGraceAccepted = true  → Auren returns, trigger resurrection cinematic.
	 * bGraceAccepted = false → Auren departs, trigger departure sequence.
	 */
	UFUNCTION(BlueprintImplementableEvent, Category="Dawn|Death")
	void OnExitLiminalState(bool bGraceAccepted);

	/** Fires on true departure (no Grace, liminal window expired). Override for game-over flow. */
	UFUNCTION(BlueprintImplementableEvent, Category="Dawn|Death")
	void OnPlayerDeparted();

	// ── Gameplay API ──────────────────────────────────────────────────────────
	/**
	 * Attempt to pull Auren back from the Liminal state.
	 * Spends GraceCostForReturn from GraceComponent and calls DeathSystem::AcceptGrace().
	 * No-op if not in Liminal state or if Grace is insufficient.
	 * Bind to an input action (e.g. E key) in BP_PlayerController.
	 */
	UFUNCTION(BlueprintCallable, Category="Dawn|Death")
	void AcceptGrace();

	UFUNCTION(BlueprintPure, Category="Dawn|Death")
	bool IsInLiminalState() const { return bInLiminal; }

protected:
	virtual void OnPossess(APawn* InPawn) override;
	virtual void OnUnPossess() override;

private:
	UFUNCTION()
	void HandleDeathStateChanged(EDeathState NewState);

	bool bInLiminal = false;
};
