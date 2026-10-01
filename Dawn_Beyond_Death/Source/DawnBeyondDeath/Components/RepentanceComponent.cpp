#include "Components/RepentanceComponent.h"
#include "Kismet/KismetMaterialLibrary.h"
#include "UObject/ConstructorHelpers.h"

URepentanceComponent::URepentanceComponent()
{
	PrimaryComponentTick.bCanEverTick = false;

	static ConstructorHelpers::FObjectFinder<UMaterialParameterCollection>
		MPCFinder(TEXT("/Game/Materials/MPC_WorldState"));
	if (MPCFinder.Succeeded())
	{
		WorldStateMPC = MPCFinder.Object;
	}
}

void URepentanceComponent::BeginPlay()
{
	Super::BeginPlay();
	BroadcastToMPC();
}

void URepentanceComponent::AddRepentance(float Amount)
{
	CurrentRepentance = FMath::Min(MaxRepentance, CurrentRepentance + Amount);
	RecalculateLevel();
}

void URepentanceComponent::ResolveRepentance(float Amount)
{
	float Previous = CurrentRepentance;
	CurrentRepentance = FMath::Max(0.0f, CurrentRepentance - Amount);
	RecalculateLevel();

	if (FMath::IsNearlyZero(CurrentRepentance) && !FMath::IsNearlyZero(Previous))
	{
		OnRepentanceResolved.Broadcast();
	}
}

void URepentanceComponent::FullResolution()
{
	CurrentRepentance = 0.0f;
	RecalculateLevel();
	OnRepentanceResolved.Broadcast();
}

void URepentanceComponent::SetRepentanceNormalized(float Normalized)
{
	CurrentRepentance = FMath::Clamp(Normalized, 0.0f, 1.0f) * MaxRepentance;
	RecalculateLevel();
}

void URepentanceComponent::RecalculateLevel()
{
	float N = GetRepentanceNormalized();
	ERepentanceLevel NewLevel;

	if      (N <= 0.0f)  NewLevel = ERepentanceLevel::None;
	else if (N < 0.25f)  NewLevel = ERepentanceLevel::Light;
	else if (N < 0.55f)  NewLevel = ERepentanceLevel::Moderate;
	else if (N < 0.80f)  NewLevel = ERepentanceLevel::Heavy;
	else                 NewLevel = ERepentanceLevel::Breaking;

	if (NewLevel != RepentanceLevel)
	{
		RepentanceLevel = NewLevel;
		OnRepentanceLevelChanged.Broadcast(NewLevel);
	}

	BroadcastToMPC();
}

void URepentanceComponent::BroadcastToMPC()
{
	if (!WorldStateMPC || !GetWorld()) return;
	UKismetMaterialLibrary::SetScalarParameterValue(
		GetWorld(), WorldStateMPC, RepentanceMPCParam, GetRepentanceNormalized());
}
