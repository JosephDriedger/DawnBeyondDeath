#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameFramework/Actor.h"
#include "SanctumAbility.generated.h"

class USphereComponent;
class UStaticMeshComponent;
class UPointLightComponent;

/**
 * ADBDSanctumPillar
 * The pillar of light Sanctum plants. Inside its radius Auren is on holy ground, exactly as at a
 * shrine: darkness won't come near him and his Light recharges (UDawnLightComponent::SetInSanctum).
 * Gone after LifeSeconds.
 */
UCLASS()
class DAWNBEYONDDEATH_API ADBDSanctumPillar : public AActor
{
	GENERATED_BODY()

public:
	ADBDSanctumPillar();

	/** Set before FinishSpawning (USanctumAbility does). */
	float Radius = 500.0f;
	float LifeSeconds = 7.0f;

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USphereComponent> Area;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UStaticMeshComponent> Column;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UStaticMeshComponent> Ground;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UPointLightComponent> Glow;

	UFUNCTION()
	void OnBegin(UPrimitiveComponent* Comp, AActor* Other, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& Sweep);

	UFUNCTION()
	void OnEnd(UPrimitiveComponent* Comp, AActor* Other, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

	void SetAurenInside(AActor* Other, bool bInside);
};

/**
 * USanctumAbility
 * Sanctum (FINALE.md §2, given at the Cathedral's Grace 4): plants an ADBDSanctumPillar at
 * Auren's feet. One at a time - planting a new one removes the old.
 */
UCLASS(ClassGroup=(Dawn), meta=(BlueprintSpawnableComponent))
class DAWNBEYONDDEATH_API USanctumAbility : public UActorComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Sanctum")
	float Radius = 500.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Sanctum")
	float LifeSeconds = 7.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Sanctum")
	float CooldownSeconds = 18.0f;

	/** 0 when ready, 1 the moment it was used, falling to 0 as the cooldown runs out (the HUD's cooldown fill). */
	float GetCooldownFraction() const;

	/** Light spent to plant one, normalised. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Sanctum")
	float LightCost = 0.12f;

	/** Returns true if a pillar was planted. */
	UFUNCTION(BlueprintCallable, Category="Dawn|Sanctum")
	bool TryPlant();

	UFUNCTION(BlueprintPure, Category="Dawn|Sanctum")
	bool IsOnCooldown() const { return bOnCooldown; }

private:
	bool bOnCooldown = false;
	FTimerHandle CooldownTimer;

	UPROPERTY(Transient)
	TObjectPtr<ADBDSanctumPillar> Active;
};
