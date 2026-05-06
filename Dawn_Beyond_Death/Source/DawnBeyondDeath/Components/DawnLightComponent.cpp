#include "Components/DawnLightComponent.h"
#include "Kismet/KismetMaterialLibrary.h"

UDawnLightComponent::UDawnLightComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UDawnLightComponent::BeginPlay()
{
	Super::BeginPlay();
	CurrentLight = MaxLight;
}

void UDawnLightComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	float PreviousLight = CurrentLight;

	if (bIsAtShrine && CurrentLight < MaxLight)
	{
		CurrentLight = FMath::Min(MaxLight, CurrentLight + RechargeRate * DeltaTime);
		if (bWasDepleted && CurrentLight > 0.01f)
		{
			bWasDepleted = false;
			OnLightRestored.Broadcast();
		}
	}
	else if (CurrentLight > 0.0f)
	{
		// Ambient drain — world is fallen, light costs something everywhere
		float Drain = AmbientDrainRate;
		if (bIsInDarkRegion) Drain += DrainRateInDarkness;
		CurrentLight = FMath::Max(0.0f, CurrentLight - Drain * DeltaTime);

		if (CurrentLight <= 0.0f && !bWasDepleted)
		{
			bWasDepleted = true;
			OnLightDepleted.Broadcast();
		}
	}

	if (!FMath::IsNearlyEqual(PreviousLight, CurrentLight, 0.001f))
	{
		OnLightLevelChanged.Broadcast(CurrentLight);
		BroadcastToMPC();
	}
}

bool UDawnLightComponent::ConsumeLight(float Amount)
{
	if (CurrentLight < Amount) return false;
	CurrentLight = FMath::Max(0.0f, CurrentLight - Amount);
	OnLightLevelChanged.Broadcast(CurrentLight);
	BroadcastToMPC();
	return true;
}

void UDawnLightComponent::RestoreLight(float Amount)
{
	float Previous = CurrentLight;
	CurrentLight = FMath::Min(MaxLight, CurrentLight + Amount);
	if (bWasDepleted && CurrentLight > 0.01f)
	{
		bWasDepleted = false;
		OnLightRestored.Broadcast();
	}
	if (!FMath::IsNearlyEqual(Previous, CurrentLight, 0.001f))
	{
		OnLightLevelChanged.Broadcast(CurrentLight);
		BroadcastToMPC();
	}
}

void UDawnLightComponent::BroadcastToMPC()
{
	if (!WorldStateMPC || !GetWorld()) return;
	UKismetMaterialLibrary::SetScalarParameterValue(
		GetWorld(), WorldStateMPC, FName("AurenLightLevel"), GetLightNormalized());
}

void UDawnLightComponent::SetInDarkRegion(bool bDark)
{
	bIsInDarkRegion = bDark;
}

void UDawnLightComponent::SetAtShrine(bool bAtShrine)
{
	bIsAtShrine = bAtShrine;
}
