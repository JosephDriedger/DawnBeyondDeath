#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interfaces/Interactable.h"
#include "ShrineActor.generated.h"

class USphereComponent;
class UStaticMeshComponent;
class UPointLightComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnShrineActivated);

/**
 * AShrineActor
 * A sacred pillar — Auren's resurrection anchor and a pocket of permanent grace.
 *
 * Interaction (E key, IInteractable):
 *   - Records this location in DeathSystemComponent::LastShrineLocation.
 *   - Awards FirstTouchGrace on first touch, RepeatGrace on subsequent visits.
 *   - Resolves RepentanceReduction worth of Repentance.
 *
 * Proximity (GraceSphere):
 *   - While Auren stands within GraceRadius cm, DawnLightComponent::bIsAtShrine is true.
 *   - EnemyCharacterBase treats bIsAtShrine as maximum light → all darkness enemies flee.
 *   - Ambient light drain is also paused (DawnLightComponent handles this internally).
 *
 * The shrine is a glowing pillar (ShrineMesh) at the centre of the platform its region builds around it.
 */
UCLASS()
class DAWNBEYONDDEATH_API AShrineActor : public AActor, public IInteractable
{
	GENERATED_BODY()

public:
	AShrineActor();

	// ── Mesh & Light ──────────────────────────────────────────────────────────
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dawn|Shrine")
	TObjectPtr<UStaticMeshComponent> ShrineMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dawn|Shrine")
	TObjectPtr<UPointLightComponent> ShrineLight;

	/** The shrine's light before Auren first kneels at it, and after. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Shrine")
	float UnlitIntensity = 700.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Shrine")
	float LitIntensity = 4000.0f;

	/** How bright the pillar glows before Auren first kneels at it, and after. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Shrine")
	float UnlitGlow = 1.5f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Shrine")
	float LitGlow = 5.0f;

	// ── Volume ────────────────────────────────────────────────────────────────
	/** Auren entering this sphere consecrates the ground — enemies treat it as holy */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dawn|Shrine")
	TObjectPtr<USphereComponent> GraceSphere;

	// ── Identity ──────────────────────────────────────────────────────────────
	/**
	 * Unique name for this shrine across the whole game.
	 * Set this in the Details panel for each placed BP_Shrine instance.
	 * Used by DBDGameInstance to remember which shrines have been activated
	 * across level transitions. Leave as NAME_None to skip persistence.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Shrine")
	FName ShrineId = NAME_None;

	// ── Config ────────────────────────────────────────────────────────────────
	/** Grace awarded the first time this shrine is touched */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Shrine")
	float FirstTouchGrace = 40.0f;

	/** Grace awarded on repeat visits — touching a shrine again is still grace, not the full awakening */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Shrine")
	float RepeatGrace = 10.0f;

	/** Repentance resolved each time the shrine is touched */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Shrine")
	float RepentanceReduction = 20.0f;

	/** Radius (cm) in which Auren's presence consecrates the ground */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Shrine")
	float GraceRadius = 800.0f;

	// ── State ─────────────────────────────────────────────────────────────────
	/** Becomes true the first time Auren interacts with this shrine */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dawn|Shrine")
	bool bActivated = false;

	// ── Events ────────────────────────────────────────────────────────────────
	UPROPERTY(BlueprintAssignable, Category="Dawn|Shrine")
	FOnShrineActivated OnShrineActivated;

	/** Override in Blueprint to play the first-awakening VFX sequence */
	UFUNCTION(BlueprintImplementableEvent, Category="Dawn|Shrine")
	void OnFirstActivation();

	// ── IInteractable ─────────────────────────────────────────────────────────
	virtual void OnInteract_Implementation(AActor* Interactor) override;
	virtual bool CanInteract_Implementation(AActor* Interactor) const override;
	virtual FText GetInteractPromptText_Implementation() const override;

protected:
	virtual void BeginPlay() override;

private:
	bool bFirstTouchDone = false;

	UPROPERTY(Transient)
	TObjectPtr<class UMaterialInstanceDynamic> PillarGlow;

	UFUNCTION()
	void OnGraceSphereOverlapBegin(UPrimitiveComponent* Comp, AActor* OtherActor,
	                                UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	                                bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnGraceSphereOverlapEnd(UPrimitiveComponent* Comp, AActor* OtherActor,
	                              UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
};
