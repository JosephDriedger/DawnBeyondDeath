#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DarkRegionVolume.generated.h"

class UBoxComponent;
class UDawnLightComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnAurenEnteredDark);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnAurenLeftDark);

/**
 * ADarkRegionVolume
 * A box volume where corruption is heavy and Auren's light drains faster.
 *
 * On entry: DawnLightComponent::SetInDarkRegion(true) → ambient drain accelerates
 *           by DrainRateInDarkness (configured on DawnLightComponent).
 * On exit:  SetInDarkRegion(false) → drain returns to ambient base rate.
 *
 * DawnLightComponent uses a reference count internally, so overlapping
 * DarkRegionVolumes don't fight each other — Auren stays in darkness
 * until he has left all of them.
 *
 * RepentancePerSecond (optional): adds low-level ongoing spiritual pressure
 * while Auren is inside — suitable for deeper corrupted areas.
 *
 * Blueprint subclass for atmospheric VFX: fog, desaturation, audio cue.
 */
UCLASS()
class DAWNBEYONDDEATH_API ADarkRegionVolume : public AActor
{
	GENERATED_BODY()

public:
	ADarkRegionVolume();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dawn|Dark")
	TObjectPtr<UBoxComponent> DarkBox;

	// ── Config ────────────────────────────────────────────────────────────────
	/**
	 * Repentance added per second while Auren is inside.
	 * 0 = no ongoing pressure — region is purely atmospheric (light drain only).
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Dark")
	float RepentancePerSecond = 0.0f;

	// ── State ─────────────────────────────────────────────────────────────────
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dawn|Dark")
	bool bAurenInside = false;

	// ── Events ────────────────────────────────────────────────────────────────
	UPROPERTY(BlueprintAssignable, Category="Dawn|Dark")
	FOnAurenEnteredDark OnAurenEnteredDark;

	UPROPERTY(BlueprintAssignable, Category="Dawn|Dark")
	FOnAurenLeftDark OnAurenLeftDark;

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

private:
	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* Comp, AActor* OtherActor,
	                    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	                    bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnOverlapEnd(UPrimitiveComponent* Comp, AActor* OtherActor,
	                  UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

	UDawnLightComponent* GetAurenLight(AActor* Actor) const;

	TWeakObjectPtr<AActor> TrackedAuren;
};
