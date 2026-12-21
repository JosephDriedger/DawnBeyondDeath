#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DBDArenaPillar.generated.h"

class UCapsuleComponent;
class USphereComponent;
class UStaticMeshComponent;
class UPointLightComponent;
class UMaterialInstanceDynamic;
class AAurenCharacter;

/**
 * ADBDArenaPillar
 * A pillar of light on the Dawn Terrace for the Soren fight's third phase (FINALE.md §3).
 * While lit, its radius is holy ground (UDawnLightComponent::SetInSanctum): darkness keeps away,
 * Soren's drain can't reach Auren, Light recharges. Soren puts pillars out one by one; holding
 * Beam on a dark pillar for RelightSeconds lights it again (UBeamAbility::Aim).
 */
UCLASS()
class DAWNBEYONDDEATH_API ADBDArenaPillar : public AActor
{
	GENERATED_BODY()

public:
	ADBDArenaPillar();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dawn|Arena")
	float Radius = 400.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dawn|Arena")
	float RelightSeconds = 1.2f;

	UFUNCTION(BlueprintPure, Category = "Dawn|Arena")
	bool IsLit() const { return bLit; }

	/** 0-1 while the Beam is relighting it (for tests). */
	float GetRelightProgress() const { return RelightProgress; }

	UFUNCTION(BlueprintCallable, Category = "Dawn|Arena")
	void Extinguish();

	UFUNCTION(BlueprintCallable, Category = "Dawn|Arena")
	void Relight();

	/** Called each frame Beam is held on this pillar. */
	void ReceiveBeam(float DeltaSeconds);

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USphereComponent> Area;

	/** What Beam's visibility trace hits - the column itself is too thin to aim at. */
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UCapsuleComponent> BeamTarget;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UStaticMeshComponent> Column;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UStaticMeshComponent> Ground;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UPointLightComponent> Glow;

	UPROPERTY(Transient)
	TObjectPtr<UMaterialInstanceDynamic> ColumnMID;

	UPROPERTY(Transient)
	TObjectPtr<UMaterialInstanceDynamic> GroundMID;

	TWeakObjectPtr<AAurenCharacter> AurenInside;
	TWeakObjectPtr<AAurenCharacter> GraceHolder;
	bool bLit = true;
	bool bGivingGrace = false;
	float RelightProgress = 0.0f;

	UFUNCTION()
	void OnBegin(UPrimitiveComponent* Comp, AActor* Other, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& Sweep);

	UFUNCTION()
	void OnEnd(UPrimitiveComponent* Comp, AActor* Other, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

	void UpdateGrace();
	void UpdateLook();
};
