#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DBDDialogueTrigger.generated.h"

class USphereComponent;

/**
 * ADBDDialogueTrigger
 * Drop into a region level to fire one UDBDDialogueSubsystem line when Auren walks into it -
 * this is the "Trigger" column of DIALOGUE.md's tables (e.g. Veil.Soren.04 at the bioluminescent
 * glade, Cath.Soren.06 at the West Gate). LineId must match an Id from
 * UDBDDialogueSubsystem::PopulateLines.
 */
UCLASS()
class DAWNBEYONDDEATH_API ADBDDialogueTrigger : public AActor
{
	GENERATED_BODY()

public:
	ADBDDialogueTrigger();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dawn|Dialogue")
	FName LineId = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dawn|Dialogue")
	float Radius = 500.0f;

	/** Most lines are fire-once, so this only matters for the ambient ones that aren't. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dawn|Dialogue")
	bool bRearmOnExit = false;

	/** The line waits until this story beat has fired (None = no condition). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dawn|Dialogue")
	FName RequiresBeat = NAME_None;

protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USphereComponent> Trigger;

	bool bFired = false;

	/** Auren may already be standing inside the volume when the chunk streams in around him. */
	void CheckInside();

	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* Comp, AActor* Other, UPrimitiveComponent* OtherComp,
	                     int32 OtherBodyIndex, bool bFromSweep, const FHitResult& Sweep);

	UFUNCTION()
	void OnOverlapEnd(UPrimitiveComponent* Comp, AActor* Other, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
};
