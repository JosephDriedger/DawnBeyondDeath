#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "DBDCharacterBase.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnDamageReceived, float, Amount, AActor*, DamageCauser);

class UDeathSystemComponent;
class UGraceComponent;
class UEchoComponent;
class URepentanceComponent;
class UMaterialInstanceDynamic;

/**
 * ADBDCharacterBase
 * Base character for all Dawn Beyond Death actors.
 * Hosts the core spiritual systems as components.
 */
UCLASS(Abstract)
class DAWNBEYONDDEATH_API ADBDCharacterBase : public ACharacter
{
	GENERATED_BODY()

public:
	ADBDCharacterBase();

	// ── Events ───────────────────────────────────────────────────────────────
	/** Fires on any damage that doesn't kill — use in ABP to trigger hit reactions */
	UPROPERTY(BlueprintAssignable, Category="Dawn|Health")
	FOnDamageReceived OnDamageReceived;

	// ── Health ────────────────────────────────────────────────────────────────
	// Soren and the enemies are worn down by Health. Auren is not: his ApplyDamage spends Light, and he dies through
	// his Death system when it runs out, so his Health simply stays full.
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Health")
	float MaxHealth = 100.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dawn|Health")
	float CurrentHealth = 100.0f;

	UFUNCTION(BlueprintPure, Category="Dawn|Health")
	float GetHealthNormalized() const { return MaxHealth > 0.0f ? CurrentHealth / MaxHealth : 0.0f; }

	/** Health left and not in the middle of dying (the Death system) - right for Auren too. */
	UFUNCTION(BlueprintPure, Category="Dawn|Health")
	bool IsAlive() const;

	// ── Damage ────────────────────────────────────────────────────────────────
	UFUNCTION(BlueprintCallable, Category="Dawn|Health")
	virtual void ApplyDamage(float Amount, AActor* DamageCauser, const FString& DamageCause);

	UFUNCTION(BlueprintCallable, Category="Dawn|Health")
	virtual void Heal(float Amount);

	// ── Component Accessors ───────────────────────────────────────────────────
	UFUNCTION(BlueprintPure, Category="Dawn|Components")
	UDeathSystemComponent* GetDeathSystem() const { return DeathSystem; }

	UFUNCTION(BlueprintPure, Category="Dawn|Components")
	UGraceComponent* GetGraceSystem() const { return GraceSystem; }

	UFUNCTION(BlueprintPure, Category="Dawn|Components")
	UEchoComponent* GetEchoSystem() const { return EchoSystem; }

	UFUNCTION(BlueprintPure, Category="Dawn|Components")
	URepentanceComponent* GetRepentanceSystem() const { return RepentanceSystem; }

	// ── Restoration ───────────────────────────────────────────────────────────
	/**
	 * The armour turns to gold from the feet up (concept art 04, M_DBD_Restore as the mesh overlay).
	 * Starts after Delay seconds and takes Seconds. Purified Corrupts and a purified Soren use this.
	 */
	UFUNCTION(BlueprintCallable, Category="Dawn|Restoration")
	void BeginRestoration(float Seconds, float Delay = 0.0f);

	/** 0 = untouched, 1 = fully restored. */
	UFUNCTION(BlueprintPure, Category="Dawn|Restoration")
	float GetRestoration() const { return RestoreAlpha; }

protected:
	// ── Components ────────────────────────────────────────────────────────────
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dawn|Components")
	TObjectPtr<UDeathSystemComponent> DeathSystem;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dawn|Components")
	TObjectPtr<UGraceComponent> GraceSystem;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dawn|Components")
	TObjectPtr<UEchoComponent> EchoSystem;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dawn|Components")
	TObjectPtr<URepentanceComponent> RepentanceSystem;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(Transient)
	TObjectPtr<UMaterialInstanceDynamic> RestoreMID;

	float RestoreAlpha = 0.0f;
	float RestoreDelayLeft = -1.0f;
	float RestoreSeconds = 0.0f;

	/** Called when health hits zero. Override for custom death logic. */
	UFUNCTION(BlueprintNativeEvent, Category="Dawn|Health")
	void OnDeath(AActor* DamageCauser, const FString& Cause);
	virtual void OnDeath_Implementation(AActor* DamageCauser, const FString& Cause);
};
