#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Materials/MaterialParameterCollection.h"
#include "RepentanceComponent.generated.h"

UENUM(BlueprintType)
enum class ERepentanceLevel : uint8
{
	None       UMETA(DisplayName = "None"),
	Light      UMETA(DisplayName = "Light"),      // Minor burden — world dims slightly
	Moderate   UMETA(DisplayName = "Moderate"),   // Enemies grow stronger, light drains faster
	Heavy      UMETA(DisplayName = "Heavy"),       // Significant world consequences
	Breaking   UMETA(DisplayName = "Breaking"),   // Near-breaking point — reality fractures
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnRepentanceLevelChanged, ERepentanceLevel, NewLevel);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnRepentanceResolved);

/**
 * URepentanceComponent
 * Tracks the weight of Auren's failures and choices.
 * As Repentance grows, the world darkens and enemies become more aggressive.
 * Repentance is resolved through acts of courage, sacrifice, or prayer at sacred sites.
 */
UCLASS(ClassGroup=(DawnBeyondDeath), meta=(BlueprintSpawnableComponent))
class DAWNBEYONDDEATH_API URepentanceComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	URepentanceComponent();

	UPROPERTY(BlueprintAssignable, Category="Dawn|Repentance")
	FOnRepentanceLevelChanged OnRepentanceLevelChanged;

	UPROPERTY(BlueprintAssignable, Category="Dawn|Repentance")
	FOnRepentanceResolved OnRepentanceResolved;

	// ── Config ────────────────────────────────────────────────────────────────
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Repentance")
	float MaxRepentance = 100.0f;

	/**
	 * Assign MPC_WorldState here (or leave as auto-loaded).
	 * The component writes AurenRepentanceLevel (0–1) each time the value changes.
	 * Add a scalar parameter "AurenRepentanceLevel" to MPC_WorldState to activate.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dawn|Repentance")
	TObjectPtr<UMaterialParameterCollection> WorldStateMPC;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Repentance")
	FName RepentanceMPCParam = TEXT("AurenRepentanceLevel");

	/** Repentance added per death */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Repentance")
	float RepentancePerDeath = 15.0f;

	// ── State ─────────────────────────────────────────────────────────────────
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dawn|Repentance")
	float CurrentRepentance = 0.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dawn|Repentance")
	ERepentanceLevel RepentanceLevel = ERepentanceLevel::None;

	// ── API ───────────────────────────────────────────────────────────────────
	UFUNCTION(BlueprintPure, Category="Dawn|Repentance")
	float GetRepentanceNormalized() const { return MaxRepentance > 0.0f ? CurrentRepentance / MaxRepentance : 0.0f; }

	/** Add repentance weight (called on death, failure, corrupt choice) */
	UFUNCTION(BlueprintCallable, Category="Dawn|Repentance")
	void AddRepentance(float Amount);

	/** Reduce repentance (prayer, sacrifice, righteous act) */
	UFUNCTION(BlueprintCallable, Category="Dawn|Repentance")
	void ResolveRepentance(float Amount);

	/** Fully clear repentance (major story beat resolution) */
	UFUNCTION(BlueprintCallable, Category="Dawn|Repentance")
	void FullResolution();

	/** Restore a normalised value (0-1) after a level load / save load, bypassing the per-event deltas. */
	UFUNCTION(BlueprintCallable, Category="Dawn|Repentance")
	void SetRepentanceNormalized(float Normalized);

protected:
	virtual void BeginPlay() override;

private:
	void RecalculateLevel();
	void BroadcastToMPC();
};
