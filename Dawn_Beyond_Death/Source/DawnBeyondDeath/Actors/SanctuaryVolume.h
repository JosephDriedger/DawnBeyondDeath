#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SanctuaryVolume.generated.h"

class UBoxComponent;
class UDawnLightComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnSanctuaryEntered);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnSanctuaryLeft);

/**
 * ASanctuaryVolume
 * A box volume where ambient light drain is paused and light slowly recharges.
 * Place at Auren's spawn in Ashen Rise so he wakes up in a preserved pocket
 * of grace — giving the player time to find their footing before drain begins.
 *
 * bOneShot (default true): once Auren leaves for the first time the sanctuary
 * deactivates. The safe space is consumed by darkness on exit — it does not
 * come back.
 *
 * Blueprint subclass to add VFX (soft warm light pool, subtle particle haze).
 */
UCLASS()
class DAWNBEYONDDEATH_API ASanctuaryVolume : public AActor
{
	GENERATED_BODY()

public:
	ASanctuaryVolume();

	// ── Volume ────────────────────────────────────────────────────────────────
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dawn|Sanctuary")
	TObjectPtr<UBoxComponent> SanctuaryBox;

	// ── Config ────────────────────────────────────────────────────────────────
	/**
	 * If true, the sanctuary deactivates the first time Auren leaves.
	 * The opening area's grace is spent — it will not return.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Sanctuary")
	bool bOneShot = true;

	// ── State ─────────────────────────────────────────────────────────────────
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dawn|Sanctuary")
	bool bIsActive = true;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dawn|Sanctuary")
	bool bAurenInside = false;

	// ── Events ────────────────────────────────────────────────────────────────
	/** Fires when Auren enters — use for soft warm VFX fade-in */
	UPROPERTY(BlueprintAssignable, Category="Dawn|Sanctuary")
	FOnSanctuaryEntered OnSanctuaryEntered;

	/**
	 * Fires when Auren leaves. If bOneShot, this is the last time it fires.
	 * Use for "the light fades" VFX / audio moment.
	 */
	UPROPERTY(BlueprintAssignable, Category="Dawn|Sanctuary")
	FOnSanctuaryLeft OnSanctuaryLeft;

	/** Blueprint-implementable companion to OnSanctuaryLeft — override for subclass VFX */
	UFUNCTION(BlueprintImplementableEvent, Category="Dawn|Sanctuary")
	void OnGraceWithdrawn();

protected:
	virtual void BeginPlay() override;

private:
	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	                    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	                    bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	                  UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

	UDawnLightComponent* GetAurenLight(AActor* Actor) const;
};
