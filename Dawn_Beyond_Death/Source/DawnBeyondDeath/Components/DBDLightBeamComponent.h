#pragma once

#include "CoreMinimal.h"
#include "Components/SceneComponent.h"
#include "DBDLightBeamComponent.generated.h"

class UStaticMeshComponent;
class UPointLightComponent;
class UMaterialInstanceDynamic;

/**
 * UDBDLightBeamComponent
 * A beam of light drawn from one point to another: a glowing shaft, a bright core where it lands, and a light that
 * falls on whatever it touches. Auren's Beam ability and the cutscenes' beam both draw with it, so the Beam looks the
 * same in play and in the endings.
 */
UCLASS(ClassGroup=(Dawn), meta=(BlueprintSpawnableComponent))
class DAWNBEYONDDEATH_API UDBDLightBeamComponent : public USceneComponent
{
	GENERATED_BODY()

public:
	UDBDLightBeamComponent();

	/** Thickness of the shaft (cm) and how bright the light at its end is (lumens per unit of strength). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dawn|Beam")
	float Radius = 7.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dawn|Beam")
	float EndLightLumens = 4000.0f;

	/** Light the beam in Color at Strength (the glow material's strength; 1-6 reads well). */
	void Show(const FLinearColor& Color, float Strength);
	void Hide();
	bool IsShown() const { return bShown; }

	/** Where it runs, in world space. Call every frame while shown. */
	void SetEnds(const FVector& From, const FVector& To);

private:
	UPROPERTY(Transient)
	TObjectPtr<UStaticMeshComponent> Shaft;

	UPROPERTY(Transient)
	TObjectPtr<UStaticMeshComponent> Core;

	UPROPERTY(Transient)
	TObjectPtr<UPointLightComponent> EndLight;

	UPROPERTY(Transient)
	TObjectPtr<UMaterialInstanceDynamic> Glow;

	bool bShown = false;
	float Strength = 1.0f;

	void Build();
};
