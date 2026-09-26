#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "DeathSystemComponent.generated.h"

UENUM(BlueprintType)
enum class EDeathState : uint8
{
	Alive        UMETA(DisplayName = "Alive"),
	Liminal      UMETA(DisplayName = "Liminal"),   // Between death and return — the soul threshold
	Returning    UMETA(DisplayName = "Returning"),  // Grace accepted, rising back
	Departed     UMETA(DisplayName = "Departed"),   // True death — no grace remaining
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDeathStateChanged, EDeathState, NewState);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDeathCountChanged, int32, NewCount);

/**
 * UDeathSystemComponent
 * Manages Auren's death and return cycle.
 * Death leads to a Liminal state — a threshold between worlds.
 * Grace can pull Auren back. Without Grace, departure is permanent.
 */
UCLASS(ClassGroup=(DawnBeyondDeath), meta=(BlueprintSpawnableComponent))
class DAWNBEYONDDEATH_API UDeathSystemComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UDeathSystemComponent();

	// ── Events ────────────────────────────────────────────────────────────────
	UPROPERTY(BlueprintAssignable, Category="Dawn|Death")
	FOnDeathStateChanged OnDeathStateChanged;

	UPROPERTY(BlueprintAssignable, Category="Dawn|Death")
	FOnDeathCountChanged OnDeathCountChanged;

	// ── Config ────────────────────────────────────────────────────────────────
	/** How long the liminal window stays open before departure */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Death")
	float LiminalWindowSeconds = 8.0f;

	/** Location to return to on resurrection. Defaults to spawn location set on BeginPlay. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dawn|Death")
	FVector LastShrineLocation = FVector::ZeroVector;

	/** Captured at BeginPlay — fallback if no shrine has been touched */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dawn|Death")
	FVector SpawnLocation = FVector::ZeroVector;

	// ── State ─────────────────────────────────────────────────────────────────
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dawn|Death")
	EDeathState DeathState = EDeathState::Alive;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dawn|Death")
	int32 DeathCount = 0;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dawn|Death")
	float LiminalTimeRemaining = 0.0f;

	// ── API ───────────────────────────────────────────────────────────────────
	/** Trigger death — enters Liminal state. Call when health reaches zero. */
	UFUNCTION(BlueprintCallable, Category="Dawn|Death")
	void TriggerDeath(FVector DeathLocation);

	/** Accept Grace and return to life. Must be in Liminal state. */
	UFUNCTION(BlueprintCallable, Category="Dawn|Death")
	bool AcceptGrace();

	/** Record the last shrine touched for resurrection position */
	UFUNCTION(BlueprintCallable, Category="Dawn|Death")
	void SetShrineLocation(FVector Location);

	UFUNCTION(BlueprintPure, Category="Dawn|Death")
	bool IsAlive() const { return DeathState == EDeathState::Alive; }

	UFUNCTION(BlueprintPure, Category="Dawn|Death")
	bool IsInLiminal() const { return DeathState == EDeathState::Liminal; }

protected:
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

private:
	void SetDeathState(EDeathState NewState);
};
