#include "Components/AurenFeedbackComponent.h"

#include "Engine/World.h"
#include "Game/DBDAudio.h"
#include "Game/DBDGameInstance.h"
#include "Game/DBDHUD.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "TimerManager.h"

namespace
{
	const FName ControlsBeat(TEXT("Ash.Controls"));
}

UAurenFeedbackComponent::UAurenFeedbackComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UAurenFeedbackComponent::BeginPlay()
{
	Super::BeginPlay();

	// The first thing a new player needs: how to move. Once per playthrough (saved as a story beat), in the first region.
	const UDBDGameInstance* GI = GetWorld() ? Cast<UDBDGameInstance>(GetWorld()->GetGameInstance()) : nullptr;
	if (GI && GetWorld()->GetMapName().Contains(TEXT("AshenRise")) && !GI->HasStoryBeatFired(ControlsBeat))
	{
		FTimerHandle Handle;
		GetWorld()->GetTimerManager().SetTimer(Handle, FTimerDelegate::CreateUObject(this, &UAurenFeedbackComponent::ShowControlsOnce), ControlsHintDelay, false);
	}
}

void UAurenFeedbackComponent::ShowControlsOnce()
{
	UDBDGameInstance* GI = Cast<UDBDGameInstance>(GetWorld()->GetGameInstance());
	const APawn* Pawn = Cast<APawn>(GetOwner());
	APlayerController* PC = Pawn ? Cast<APlayerController>(Pawn->GetController()) : nullptr;
	if (!GI || !PC || GI->HasStoryBeatFired(ControlsBeat)) return;

	GI->RegisterStoryBeatFired(ControlsBeat);
	if (ADBDHUD* HUD = Cast<ADBDHUD>(PC->GetHUD()))
	{
		HUD->ShowHint(NSLOCTEXT("DawnBeyondDeath", "ControlsTitle", "Rise"),
		              NSLOCTEXT("DawnBeyondDeath", "ControlsHint", "WASD  move   -   Mouse  look   -   Left Mouse  Pulse   -   E  kneel at a shrine"));
	}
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
