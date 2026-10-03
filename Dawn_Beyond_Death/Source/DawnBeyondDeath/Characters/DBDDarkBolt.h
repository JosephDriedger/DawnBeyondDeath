#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DBDDarkBolt.generated.h"

class USphereComponent;
class UStaticMeshComponent;
class UPointLightComponent;

/**
 * ADBDDarkBolt
 * What a Spitter throws (ENEMIES.md): a slow violet orb. Touching Auren hurts him (a Light Step passes through it,
 * the step already makes him untouchable); the world stops it; a Pulse pops every bolt inside its radius.
 */
UCLASS(NotPlaceable)
class DAWNBEYONDDEATH_API ADBDDarkBolt : public AActor
{
	GENERATED_BODY()

public:
	ADBDDarkBolt();

	UPROPERTY(EditAnywhere, Category="Dawn|Spitter") float Speed = 800.0f;
	UPROPERTY(EditAnywhere, Category="Dawn|Spitter") float Damage = 8.0f;
	UPROPERTY(EditAnywhere, Category="Dawn|Spitter") float LifeSeconds = 4.0f;
	UPROPERTY() FVector Direction = FVector::ForwardVector;

	/** Pops every bolt within Radius of Centre (a Pulse). Returns how many. */
	static int32 PopAround(UWorld* World, const FVector& Centre, float Radius);

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

private:
	UPROPERTY(VisibleAnywhere) TObjectPtr<USphereComponent> Hit;
	UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> Orb;
	UPROPERTY(VisibleAnywhere) TObjectPtr<UPointLightComponent> Glow;

	float Age = 0.0f;

	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* Comp, AActor* Other, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& Sweep);
};
