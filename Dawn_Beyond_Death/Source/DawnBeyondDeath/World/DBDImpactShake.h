#pragma once

#include "CoreMinimal.h"
#include "Camera/CameraModifier.h"
#include "DBDImpactShake.generated.h"

/**
 * UDBDImpactShake
 * A short jolt of the view when something heavy lands near Auren (a falling block, WASTELAND.md §4). A camera modifier,
 * so it moves only what the player sees, never the aim. Kick() adds to it; it settles in about half a second.
 */
UCLASS()
class DAWNBEYONDDEATH_API UDBDImpactShake : public UCameraModifier
{
	GENERATED_BODY()

public:
	/** Strength 0..1 (1 = something landed right beside him). */
	void Kick(float Strength);

	/** The shake on this player's camera, added the first time it is needed. */
	static UDBDImpactShake* Get(class APlayerController* PC);

	/** Degrees of jolt at full strength, and how fast it settles (per second). */
	UPROPERTY(EditAnywhere, Category="Dawn|Shake")
	float MaxDegrees = 2.5f;

	UPROPERTY(EditAnywhere, Category="Dawn|Shake")
	float Settle = 2.5f;

protected:
	virtual bool ModifyCamera(float DeltaTime, FMinimalViewInfo& InOutPOV) override;

private:
	float Amount = 0.0f;
	float Phase = 0.0f;
};
