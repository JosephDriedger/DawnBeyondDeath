#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "EchoComponent.generated.h"

class AEchoActor;

/** A single recorded movement frame in the ring buffer (position + rotation at a timestamp) */
USTRUCT(BlueprintType)
struct FEchoFrame
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly) FVector  Location  = FVector::ZeroVector;
	UPROPERTY(BlueprintReadOnly) FRotator Rotation  = FRotator::ZeroRotator;
	UPROPERTY(BlueprintReadOnly) float    Timestamp = 0.0f;
};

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

	// ── Ring-buffer movement recording ────────────────────────────────────────
	/** Seconds between recorded movement frames (~10 fps default) */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Echo")
	float RecordInterval = 0.1f;

	/** How many seconds of movement to retain in the ring buffer */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Echo")
	float PlaybackDuration = 30.0f;

	/** Current ring buffer — movement frames recorded since last clear */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dawn|Echo")
	TArray<FEchoFrame> MovementBuffer;

	UFUNCTION(BlueprintCallable, Category="Dawn|Echo")
	void RecordDeathEcho(FVector Location, FRotator Rotation, int32 DeathIndex, const FString& Cause);

	UFUNCTION(BlueprintPure, Category="Dawn|Echo")
	bool GetLatestEcho(FEchoRecord& OutEcho) const;

	UFUNCTION(BlueprintCallable, Category="Dawn|Echo")
	void ClearEchoes();

	UFUNCTION(BlueprintCallable, Category="Dawn|Echo")
	AEchoActor* SpawnEchoForRecord(const FEchoRecord& Record, const TArray<FEchoFrame>& Frames);

	TArray<AEchoActor*> SpawnedEchoes;

protected:
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;

private:
	float TimeSinceLastRecord = 0.0f;
};
