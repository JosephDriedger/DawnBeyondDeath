#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "Interactable.generated.h"

UINTERFACE(MinimalAPI, BlueprintType)
class UInteractable : public UInterface
{
	GENERATED_BODY()
};

/**
 * IInteractable
 * Implemented by any actor Auren can interact with via the E key:
 * shrines, grace points, echo ghosts, story triggers.
 *
 * Implement OnInteract in Blueprint or C++.
 * CanInteract lets actors gate interaction (e.g. already used, wrong light level).
 */
class DAWNBEYONDDEATH_API IInteractable
{
	GENERATED_BODY()

public:
	/** Called when Auren presses the interact key while facing this actor. */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category="Dawn|Interact")
	void OnInteract(AActor* Interactor);

	/** Return false to suppress the interaction prompt and block the interact call. */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category="Dawn|Interact")
	bool CanInteract(AActor* Interactor) const;
};
