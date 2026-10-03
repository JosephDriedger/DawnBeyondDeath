#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DBDRegionGate.generated.h"

class USphereComponent;

/**
 * ADBDRegionGate
 * The threshold between regions. When Auren walks into it the level named NextLevel is opened - unless the gate waits
 * on a story beat (the Cathedral's west doors open only after Soren's revelation), in which case he is told where to go.
 * (Persistent state - Repentance, Grace, deaths, shrines - lives in UDBDGameInstance and carries over.)
 */
UCLASS()
class DAWNBEYONDDEATH_API ADBDRegionGate : public AActor
{
	GENERATED_BODY()

public:
	ADBDRegionGate();

	void Configure(FName InNextLevel, float Radius, FName InRequiresBeat = NAME_None, const FText& InShutTitle = FText(), const FText& InShutHint = FText());

	/** Open when it needs no story beat, or its beat has fired. */
	bool IsOpen() const;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dawn|Region")
	FName NextLevel = NAME_None;

protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USphereComponent> Trigger;

	bool bFired = false;
	FName RequiresBeat;
	FText ShutTitle;
	FText ShutHint;

	void CheckInside();

	UFUNCTION()
	void OnOverlap(UPrimitiveComponent* Comp, AActor* Other, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& Sweep);
};
