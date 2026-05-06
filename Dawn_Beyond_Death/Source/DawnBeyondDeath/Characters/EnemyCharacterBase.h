#pragma once

#include "CoreMinimal.h"
#include "Characters/DBDCharacterBase.h"
#include "EnemyCharacterBase.generated.h"

/**
 * AEnemyCharacterBase
 * Base class for all corrupted enemies.
 * Enemies flee from or are repelled by Auren's divine light.
 * Aggression scales with Repentance level.
 */
UCLASS(Abstract)
class DAWNBEYONDDEATH_API AEnemyCharacterBase : public ADBDCharacterBase
{
	GENERATED_BODY()

public:
	AEnemyCharacterBase();

	/** How much damage this enemy deals per hit */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Enemy")
	float AttackDamage = 15.0f;

	/** Radius at which this enemy detects the player */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Enemy")
	float DetectionRadius = 800.0f;

	/** Light level at which this enemy flees instead of attacks */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Enemy")
	float LightFleeThreshold = 0.75f;

	/** How much Grace the player gains for defeating this enemy */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Enemy")
	float GraceOnDefeat = 10.0f;

	/** Whether this enemy is currently fleeing from light */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dawn|Enemy")
	bool bIsFleeing = false;

	/** Distance within which this enemy continuously drains Auren's Light */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Enemy")
	float ProximityDrainRadius = 300.0f;

	/** Light drained per second when Auren is within ProximityDrainRadius */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Enemy")
	float ProximityLightDrainRate = 0.02f;

	/** Called by DawnLightComponent when light enters/leaves this enemy's range */
	UFUNCTION(BlueprintCallable, Category="Dawn|Enemy")
	void ReactToLight(float LightLevel);

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void OnDeath_Implementation(AActor* DamageCauser, const FString& Cause) override;

	UFUNCTION(BlueprintNativeEvent, Category="Dawn|Enemy")
	void OnStartFleeing();
	virtual void OnStartFleeing_Implementation() {}

	UFUNCTION(BlueprintNativeEvent, Category="Dawn|Enemy")
	void OnStopFleeing();
	virtual void OnStopFleeing_Implementation() {}
};
