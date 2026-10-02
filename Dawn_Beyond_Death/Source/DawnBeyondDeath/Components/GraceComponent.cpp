#include "Components/GraceComponent.h"
#include "Game/DBDAudio.h"

UGraceComponent::UGraceComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UGraceComponent::BeginPlay()
{
	Super::BeginPlay();
}

void UGraceComponent::AddGrace(float Amount)
{
	float Previous = CurrentGrace;
	CurrentGrace = FMath::Min(MaxGrace, CurrentGrace + Amount);

	if (!FMath::IsNearlyEqual(Previous, CurrentGrace))
	{
		if (CurrentGrace > Previous) DBDAudio::Play(GetOwner(), TEXT("Grace"), 0.6f);
		OnGraceChanged.Broadcast(CurrentGrace);
		if (FMath::IsNearlyEqual(CurrentGrace, MaxGrace))
		{
			OnGraceMaxReached.Broadcast();
		}
	}
}

bool UGraceComponent::SpendGrace(float Amount)
{
	if (CurrentGrace < Amount) return false;
	CurrentGrace = FMath::Max(0.0f, CurrentGrace - Amount);
	OnGraceChanged.Broadcast(CurrentGrace);
	if (FMath::IsNearlyZero(CurrentGrace))
	{
		OnGraceLost.Broadcast();
	}
	return true;
}

bool UGraceComponent::AttemptResurrection()
{
	return SpendGrace(GraceCostForReturn);
}

void UGraceComponent::SetGraceNormalized(float Normalized)
{
	CurrentGrace = FMath::Clamp(Normalized, 0.0f, 1.0f) * MaxGrace;
	OnGraceChanged.Broadcast(CurrentGrace);
}
