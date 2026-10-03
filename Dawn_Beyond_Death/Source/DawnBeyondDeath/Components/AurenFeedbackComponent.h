#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AurenFeedbackComponent.generated.h"

/**
 * UAurenFeedbackComponent
 * The small things that tell the player what Auren is doing and how to play him, kept out of the character class:
 * a footstep per stride, and the controls shown once, a few seconds after he first wakes (GDD 12.2).
 */
UCLASS(ClassGroup=(Dawn), meta=(BlueprintSpawnableComponent))
class DAWNBEYONDDEATH_API UAurenFeedbackComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UAurenFeedbackComponent();

	/** Distance between footsteps (cm) at walking and at sprinting speed. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dawn|Feedback", meta=(ClampMin="50"))
	float WalkStride = 170.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dawn|Feedback", meta=(ClampMin="50"))
	float SprintStride = 230.0f;

	/** Above this ground speed (cm/s) the sprint stride is used. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dawn|Feedback")
	float SprintSpeed = 550.0f;

	/** Seconds after Auren first wakes in Ashen Rise before the controls are shown. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dawn|Feedback")
	float ControlsHintDelay = 6.0f;

protected:
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

private:
	float StepDistance = 0.0f;

	void ShowControlsOnce();
};
