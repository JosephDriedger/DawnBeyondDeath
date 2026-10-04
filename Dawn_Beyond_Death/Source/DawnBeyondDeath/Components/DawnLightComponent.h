#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Materials/MaterialParameterCollection.h"
#include "DawnLightComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnLightLevelChanged, float, NewLevel);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnLightDepleted);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnLightRestored);

/**
 * UDawnLightComponent
 * Auren carries divine light that repels corruption and illuminates the world.
 * Light depletes over time in dark regions and is restored at shrines or sacred objects.
 */
UCLASS(ClassGroup=(DawnBeyondDeath), meta=(BlueprintSpawnableComponent))
class DAWNBEYONDDEATH_API UDawnLightComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UDawnLightComponent();

	// ── Events ────────────────────────────────────────────────────────────────
	UPROPERTY(BlueprintAssignable, Category="Dawn|Light")
	FOnLightLevelChanged OnLightLevelChanged;

	UPROPERTY(BlueprintAssignable, Category="Dawn|Light")
	FOnLightDepleted OnLightDepleted;

	UPROPERTY(BlueprintAssignable, Category="Dawn|Light")
	FOnLightRestored OnLightRestored;

	// ── Config ────────────────────────────────────────────────────────────────
	/** Maximum light the character can carry */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Light", meta=(ClampMin=0, ClampMax=1))
	float MaxLight = 1.0f;

	/** The Light a region begins with (a fraction of MaxLight) - or what he carried through the gate, if more. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Light", meta=(ClampMin=0, ClampMax=1))
	float StartLight = 0.40f;

	/** Slow always-on drain — world is fallen, light costs something everywhere */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Light")
	float AmbientDrainRate = 0.015f;

	/** Additional drain per second in a dark/corrupt region */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Light")
	float DrainRateInDarkness = 0.05f;

	/** How fast light recharges per second at a shrine */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Light")
	float RechargeRate = 0.2f;

	/** Radius enemies are pushed back when light is full */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Light")
	float RepelRadius = 500.0f;

	/**
	 * Assign MPC_WorldState here (in BP_Auren defaults or Details panel).
	 * The component will write AurenLightLevel (0-1) to it whenever Light changes.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dawn|Light")
	TObjectPtr<UMaterialParameterCollection> WorldStateMPC;

	// ── State ─────────────────────────────────────────────────────────────────
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dawn|Light")
	float CurrentLight = 1.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dawn|Light")
	bool bIsInDarkRegion = false;

	/** Number of overlapping DarkRegionVolumes currently containing this actor */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dawn|Light")
	int32 DarkRegionCount = 0;

	/** True at a shrine, sanctuary or inside Auren's own Sanctum - darkness cannot enter, Light recharges. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dawn|Light")
	bool bIsAtShrine = false;

	// ── API ───────────────────────────────────────────────────────────────────
	/** Returns light level normalized 0-1 */
	UFUNCTION(BlueprintPure, Category="Dawn|Light")
	float GetLightNormalized() const { return CurrentLight / MaxLight; }

	/** Consume light (e.g. use a divine ability). Returns false if insufficient. */
	UFUNCTION(BlueprintCallable, Category="Dawn|Light")
	bool ConsumeLight(float Amount);

	/** Restore light (shrine, pickup, Grace event) */
	UFUNCTION(BlueprintCallable, Category="Dawn|Light")
	void RestoreLight(float Amount);

	/** Call when entering/leaving a dark or corrupt region */
	UFUNCTION(BlueprintCallable, Category="Dawn|Light")
	void SetInDarkRegion(bool bDark);

	/** Call when in range of a shrine */
	UFUNCTION(BlueprintCallable, Category="Dawn|Light")
	void SetAtShrine(bool bAtShrine);

	/** Call on entering (true) / leaving (false) a Sanctum or lit arena pillar - counted, so overlapping ones stack. Kept apart from SetAtShrine so neither clears the other. */
	UFUNCTION(BlueprintCallable, Category="Dawn|Light")
	void SetInSanctum(bool bInSanctum);

protected:
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

private:
	bool bShrineFlag = false;
	int32 SanctumCount = 0;

	bool bWasDepleted = false;

	void BroadcastToMPC();
};
