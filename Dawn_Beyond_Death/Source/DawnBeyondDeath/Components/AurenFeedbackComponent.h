#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AurenFeedbackComponent.generated.h"

/**
 * UAurenFeedbackComponent
 * The small things that tell the player what Auren is doing, kept out of the character class: a footstep per stride.
 * (The controls are not shown on screen; they are a screen of their own in the menus - SDBDControlsWidget.)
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

protected:
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

private:
	float StepDistance = 0.0f;

};
