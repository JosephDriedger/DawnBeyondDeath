#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GraceComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnGraceChanged, float, NewGrace);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnGraceMaxReached);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnGraceLost);

/**
 * UGraceComponent
 * Grace is the spiritual currency of Dawn Beyond Death.
 * Accumulated through righteous acts, mercy, and completion of sacred tasks.
 * Spent to resist death (via DeathSystemComponent) or unlock divine abilities.
 * Losing all Grace in repeated failures deepens the weight of Repentance.
 */
UCLASS(ClassGroup=(DawnBeyondDeath), meta=(BlueprintSpawnableComponent))
class DAWNBEYONDDEATH_API UGraceComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UGraceComponent();

	// ── Events ────────────────────────────────────────────────────────────────
	UPROPERTY(BlueprintAssignable, Category="Dawn|Grace")
	FOnGraceChanged OnGraceChanged;

	UPROPERTY(BlueprintAssignable, Category="Dawn|Grace")
	FOnGraceMaxReached OnGraceMaxReached;

	UPROPERTY(BlueprintAssignable, Category="Dawn|Grace")
	FOnGraceLost OnGraceLost;

	// ── Config ────────────────────────────────────────────────────────────────
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Grace")
	float MaxGrace = 100.0f;

	/** Grace required to pull Auren back from the Liminal */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Grace")
	float GraceCostForReturn = 25.0f;

	// ── State ─────────────────────────────────────────────────────────────────
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dawn|Grace")
	float CurrentGrace = 0.0f;

	// ── API ───────────────────────────────────────────────────────────────────
	UFUNCTION(BlueprintPure, Category="Dawn|Grace")
	float GetGraceNormalized() const { return MaxGrace > 0.0f ? CurrentGrace / MaxGrace : 0.0f; }

	/** Add grace (righteous act, shrine touch, mercy shown) */
	UFUNCTION(BlueprintCallable, Category="Dawn|Grace")
	void AddGrace(float Amount);

	/** Spend grace. Returns false if insufficient. */
	UFUNCTION(BlueprintCallable, Category="Dawn|Grace")
	bool SpendGrace(float Amount);

	/** Attempt resurrection: spend return cost and return true if successful */
	UFUNCTION(BlueprintCallable, Category="Dawn|Grace")
	bool AttemptResurrection();

	UFUNCTION(BlueprintPure, Category="Dawn|Grace")
	bool CanResurrect() const { return CurrentGrace >= GraceCostForReturn; }

	/** Restore a normalised value (0-1) after a level load / save load, bypassing the per-event deltas. */
	UFUNCTION(BlueprintCallable, Category="Dawn|Grace")
	void SetGraceNormalized(float Normalized);

protected:
	virtual void BeginPlay() override;
};
