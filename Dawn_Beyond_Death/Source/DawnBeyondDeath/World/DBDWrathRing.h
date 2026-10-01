#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DBDWrathRing.generated.h"

class UStaticMeshComponent;
class UMaterialInstanceDynamic;

/**
 * ADBDWrathRing
 * The warning for Soren's Wrath (FINALE.md §3, phase 2+): a violet disc on the ground that grows
 * to the blast radius over the wind-up. Stand outside it when it stops growing. Soren destroys it
 * when the blast lands; LifeSpan is a backstop.
 */
UCLASS()
class DAWNBEYONDDEATH_API ADBDWrathRing : public AActor
{
	GENERATED_BODY()

public:
	ADBDWrathRing();

	/** Set before FinishSpawning. */
	float Radius = 600.0f;
	float GrowSeconds = 1.0f;

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

private:
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UStaticMeshComponent> Disc;

	UPROPERTY(Transient)
	TObjectPtr<UMaterialInstanceDynamic> DiscMID;

	float Elapsed = 0.0f;
};
