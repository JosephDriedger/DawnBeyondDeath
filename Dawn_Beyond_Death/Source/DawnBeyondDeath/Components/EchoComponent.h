#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "EchoComponent.generated.h"

class AEchoActor;

/** A record of a single death or significant moment */
USTRUCT(BlueprintType)
struct FEchoRecord
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly) FVector   WorldLocation  = FVector::ZeroVector;
	UPROPERTY(BlueprintReadOnly) FRotator  WorldRotation  = FRotator::ZeroRotator;
	UPROPERTY(BlueprintReadOnly) float     Timestamp      = 0.0f;
	UPROPERTY(BlueprintReadOnly) int32     DeathIndex     = 0;
	UPROPERTY(BlueprintReadOnly) FString   Cause;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnEchoRecorded, FEchoRecord, Echo);

/**
 * UEchoComponent
 * Records Auren's deaths and key moments as Echoes.
 * These manifest as ghostly apparitions in the world — memory made visible.
 */
UCLASS(ClassGroup=(DawnBeyondDeath), meta=(BlueprintSpawnableComponent))
class DAWNBEYONDDEATH_API UEchoComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UEchoComponent();

	UPROPERTY(BlueprintAssignable, Category="Dawn|Echo")
	FOnEchoRecorded OnEchoRecorded;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dawn|Echo")
	TArray<FEchoRecord> Echoes;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Echo")
	int32 MaxEchoes = 12;

	/** Blueprint subclass of AEchoActor to spawn on each death. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dawn|Echo")
	TSubclassOf<AActor> EchoActorClass;

	UFUNCTION(BlueprintCallable, Category="Dawn|Echo")
	void RecordDeathEcho(FVector Location, FRotator Rotation, int32 DeathIndex, const FString& Cause);

	UFUNCTION(BlueprintPure, Category="Dawn|Echo")
	bool GetLatestEcho(FEchoRecord& OutEcho) const;

	UFUNCTION(BlueprintCallable, Category="Dawn|Echo")
	void ClearEchoes();

	UFUNCTION(BlueprintCallable, Category="Dawn|Echo")
	AEchoActor* SpawnEchoForRecord(const FEchoRecord& Record);

	TArray<AEchoActor*> SpawnedEchoes;

protected:
	virtual void BeginPlay() override;
};
