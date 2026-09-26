#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "DBDCharacterBase.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnDamageReceived, float, Amount, AActor*, DamageCauser);

class UDeathSystemComponent;
class UGraceComponent;
class UEchoComponent;
class URepentanceComponent;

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
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dawn|Health")
	float MaxHealth = 100.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dawn|Health")
	float CurrentHealth = 100.0f;

	UFUNCTION(BlueprintPure, Category="Dawn|Health")
	float GetHealthNormalized() const { return MaxHealth > 0.0f ? CurrentHealth / MaxHealth : 0.0f; }

	UFUNCTION(BlueprintPure, Category="Dawn|Health")
	bool IsAlive() const { return CurrentHealth > 0.0f; }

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

	/** Called when health hits zero. Override for custom death logic. */
	UFUNCTION(BlueprintNativeEvent, Category="Dawn|Health")
	void OnDeath(AActor* DamageCauser, const FString& Cause);
	virtual void OnDeath_Implementation(AActor* DamageCauser, const FString& Cause);
};
