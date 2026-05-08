#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GraceEventActor.generated.h"

/**
 * What condition causes this Grace event to fire.
 * All conditions are authored (world-driven), never player-skill-driven. GDD §7.3.
 */
UENUM(BlueprintType)
enum class EGraceTriggerCondition : uint8
{
	PlayerProximity     UMETA(DisplayName = "Player Proximity"),
	DeathCountThreshold UMETA(DisplayName = "Death Count Threshold"),
	TimeSinceBeginPlay  UMETA(DisplayName = "Time Since Begin Play"),
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnGraceEventFired);

/**
 * AGraceEventActor
 * A placed actor that fires a one-shot authored Grace event when its condition
 * is met. Grace events are unearned — they fire on world/authored conditions,
 * not player skill. GDD §7.3.
 *
 * Place in the level, set TriggerCondition and TriggerThreshold, then bind
 * OnGraceEventFired in Blueprint to open a door, restore Light, scatter enemies, etc.
 *
 * Subclass in Blueprint to add VFX (volumetric light pulse, GDD §14 VFX) and
 * the distinct audio motif.
 */
UCLASS()
class DAWNBEYONDDEATH_API AGraceEventActor : public AActor
{
	GENERATED_BODY()

public:
	AGraceEventActor();

	// ── Trigger config ────────────────────────────────────────────────────────
	/** What condition fires this Grace event */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Grace")
	EGraceTriggerCondition TriggerCondition = EGraceTriggerCondition::PlayerProximity;

	/**
	 * Threshold value interpreted per condition:
	 *   PlayerProximity:     distance in cm (fires when player <= this)
	 *   DeathCountThreshold: fire when player death count >= this integer value
	 *   TimeSinceBeginPlay:  fire after this many seconds have elapsed
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Grace")
	float TriggerThreshold = 500.0f;

	// ── State ─────────────────────────────────────────────────────────────────
	/** Read in Blueprint to suppress triggers, drive VFX cleanup, etc. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dawn|Grace")
	bool bHasFired = false;

	// ── Event ─────────────────────────────────────────────────────────────────
	/**
	 * Fired when the Grace event fires. Wire up door-opening, Light restore,
	 * enemy scatter, VFX, etc. in Blueprint.
	 * Only fires once per instance per play session.
	 */
	UPROPERTY(BlueprintAssignable, Category="Dawn|Grace")
	FOnGraceEventFired OnGraceEventFired;

	// ── API ───────────────────────────────────────────────────────────────────
	/** Force-fire from Blueprint (e.g. triggered by a Level Sequence or external condition) */
	UFUNCTION(BlueprintCallable, Category="Dawn|Grace")
	void Fire();

	/** Blueprint-implementable event — fires alongside OnGraceEventFired for BPs that subclass */
	UFUNCTION(BlueprintImplementableEvent, Category="Dawn|Grace")
	void OnGraceFired();

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

private:
	float ElapsedSeconds = 0.0f;

	void CheckCondition();
	AActor* FindPlayer() const;
};
