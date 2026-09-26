#include "Game/DBDPlayerController.h"
#include "Components/DeathSystemComponent.h"
#include "Components/GraceComponent.h"

ADBDPlayerController::ADBDPlayerController()
{
}

void ADBDPlayerController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	if (!InPawn) return;

	if (UDeathSystemComponent* Death = InPawn->FindComponentByClass<UDeathSystemComponent>())
	{
		Death->OnDeathStateChanged.AddDynamic(this, &ADBDPlayerController::HandleDeathStateChanged);
	}
}

void ADBDPlayerController::OnUnPossess()
{
	if (APawn* ControlledPawn = GetPawn())
	{
		if (UDeathSystemComponent* Death = ControlledPawn->FindComponentByClass<UDeathSystemComponent>())
		{
			Death->OnDeathStateChanged.RemoveDynamic(this, &ADBDPlayerController::HandleDeathStateChanged);
		}
	}

	Super::OnUnPossess();
}

void ADBDPlayerController::HandleDeathStateChanged(EDeathState NewState)
{
	APawn* ControlledPawn = GetPawn();

	switch (NewState)
	{
	case EDeathState::Liminal:
	{
		bInLiminal = true;
		if (ControlledPawn) ControlledPawn->DisableInput(this);

		float Window = 8.0f;
		if (ControlledPawn)
		{
			if (UDeathSystemComponent* Death = ControlledPawn->FindComponentByClass<UDeathSystemComponent>())
			{
				Window = Death->LiminalWindowSeconds;
			}
		}
		OnEnterLiminalState(Window);
		break;
	}

	case EDeathState::Returning:
		bInLiminal = false;
		if (ControlledPawn) ControlledPawn->EnableInput(this);
		OnExitLiminalState(true);
		break;

	case EDeathState::Departed:
		bInLiminal = false;
		if (ControlledPawn) ControlledPawn->EnableInput(this);
		OnExitLiminalState(false);
		OnPlayerDeparted();
		break;

	case EDeathState::Alive:
		if (ControlledPawn) ControlledPawn->EnableInput(this);
		break;

	default:
		break;
	}
}

void ADBDPlayerController::AcceptGrace()
{
	if (!bInLiminal) return;

	APawn* ControlledPawn = GetPawn();
	if (!ControlledPawn) return;

	UDeathSystemComponent* Death = ControlledPawn->FindComponentByClass<UDeathSystemComponent>();
	UGraceComponent*       Grace = ControlledPawn->FindComponentByClass<UGraceComponent>();

	if (!Death || !Grace) return;

	// Spend grace first — if insufficient the window keeps ticking toward Departure
	if (Grace->AttemptResurrection())
	{
		Death->AcceptGrace();
	}
}
