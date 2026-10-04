#include "Components/DawnLightComponent.h"
#include "Game/DBDGameInstance.h"
#include "Kismet/KismetMaterialLibrary.h"
#include "UObject/ConstructorHelpers.h"

UDawnLightComponent::UDawnLightComponent()
{
	PrimaryComponentTick.bCanEverTick = true;

	static ConstructorHelpers::FObjectFinder<UMaterialParameterCollection>
		MPCFinder(TEXT("/Game/Materials/MPC_WorldState"));
	if (MPCFinder.Succeeded())
	{
		WorldStateMPC = MPCFinder.Object;
	}
}

void UDawnLightComponent::BeginPlay()
{
	Super::BeginPlay();
	// A region begins at 40 %, or with what he carried through the gate if that was more.
	float Start = StartLight;
	if (UDBDGameInstance* GI = GetOwner() ? Cast<UDBDGameInstance>(GetOwner()->GetGameInstance()) : nullptr)
	{
		Start = FMath::Max(Start, GI->LightThroughGate);
		GI->LightThroughGate = -1.0f;
	}
	CurrentLight = MaxLight * FMath::Clamp(Start, 0.0f, 1.0f);
	BroadcastToMPC();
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
	if (CurrentLight <= 0.0f) return false;
	CurrentLight = FMath::Max(0.0f, CurrentLight - Amount);
	OnLightLevelChanged.Broadcast(CurrentLight);
	BroadcastToMPC();
	if (CurrentLight <= 0.0f && !bWasDepleted)
	{
		bWasDepleted = true;
		OnLightDepleted.Broadcast();
	}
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
	DarkRegionCount = FMath::Max(0, DarkRegionCount + (bDark ? 1 : -1));
	bIsInDarkRegion = DarkRegionCount > 0;
}

void UDawnLightComponent::SetAtShrine(bool bAtShrine)
{
	bShrineFlag = bAtShrine;
	bIsAtShrine = bShrineFlag || SanctumCount > 0;
}

void UDawnLightComponent::SetInSanctum(bool bInSanctum)
{
	SanctumCount = FMath::Max(0, SanctumCount + (bInSanctum ? 1 : -1));
	bIsAtShrine = bShrineFlag || SanctumCount > 0;
}
