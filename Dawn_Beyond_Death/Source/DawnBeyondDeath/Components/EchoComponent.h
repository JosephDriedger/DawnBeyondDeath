#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "EchoComponent.generated.h"

/** A record of a single death or significant moment */
USTRUCT(BlueprintType)
struct FEchoRecord
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly) FVector   WorldLocation  = FVector::ZeroVector;
	UPROPERTY(BlueprintReadOnly) FRotator  WorldRotation  = FRotator::ZeroRotator;
	UPROPERTY(BlueprintReadOnly) float     Timestamp      = 0.0f;
	UPROPERTY(BlueprintReadOnly) int32     DeathIndex     = 0;
	UPROPERTY(BlueprintReadOnly) FString   Cause;   // e.g. "Corruption", "Enemy", "Fall"
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnEchoRecorded, FEchoRecord, Echo);

/**
 * UEchoComponent
 * Records Auren's deaths and key moments as Echoes.
 * These manifest as ghostly apparitions in the world — memory made visible.
 * Echoes affect world state and can unlock story reveals.
 */
UCLASS(ClassGroup=(DawnBeyondDeath), meta=(BlueprintSpawnableComponent))
class DAWNBEYONDDEATH_API UEchoComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UEchoComponent();

	UPROPERTY(BlueprintAssignable, Category="Dawn|Echo")
	FOnEchoRecorded OnEchoRecorded;

	/** All recorded echoes this session */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dawn|Echo")
	TArray<FEchoRecord> Echoes;

	/** Maximum echoes kept in memory before oldest are dropped */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Echo")
	int32 MaxEchoes = 12;

	/** Record a death echo at the given location */
	UFUNCTION(BlueprintCallable, Category="Dawn|Echo")
	void RecordDeathEcho(FVector Location, FRotator Rotation, int32 DeathIndex, const FString& Cause);

	/** Get the most recent echo */
	UFUNCTION(BlueprintPure, Category="Dawn|Echo")
	bool GetLatestEcho(FEchoRecord& OutEcho) const;

	/** Clear all echoes (e.g. after a major story threshold is crossed) */
	UFUNCTION(BlueprintCallable, Category="Dawn|Echo")
	void ClearEchoes();

protected:
	virtual void BeginPlay() override;
};
