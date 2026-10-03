#include "Components/AurenFeedbackComponent.h"

#include "Engine/World.h"
#include "Game/DBDAudio.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"

UAurenFeedbackComponent::UAurenFeedbackComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UAurenFeedbackComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// One soft tap per stride while he moves on the ground.
	const ACharacter* Character = Cast<ACharacter>(GetOwner());
	const UCharacterMovementComponent* Move = Character ? Character->GetCharacterMovement() : nullptr;
	if (!Move || !Move->IsMovingOnGround()) return;

	const float Speed = Character->GetVelocity().Size2D();
	StepDistance += Speed * DeltaTime;
	const float Stride = Speed > SprintSpeed ? SprintStride : WalkStride;
	if (StepDistance >= Stride)
	{
		StepDistance = 0.0f;
		DBDAudio::Play(GetOwner(), TEXT("Step"), 0.35f, FMath::RandRange(0.85f, 1.15f));
	}
}
