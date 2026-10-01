#include "World/DBDLightGraceEvent.h"

#include "Characters/AurenCharacter.h"
#include "Components/DawnLightComponent.h"
#include "Game/DBDDialogueSubsystem.h"
#include "Game/DBDGameInstance.h"
#include "GameFramework/PlayerController.h"

void ADBDLightGraceEvent::BeginPlay()
{
	Super::BeginPlay();
	OnGraceEventFired.AddDynamic(this, &ADBDLightGraceEvent::HandleFired);
}

void ADBDLightGraceEvent::HandleFired()
{
	UWorld* World = GetWorld();
	APlayerController* PC = World ? World->GetFirstPlayerController() : nullptr;
	if (AAurenCharacter* Auren = PC ? Cast<AAurenCharacter>(PC->GetPawn()) : nullptr)
	{
		if (Auren->DawnLight)
		{
			Auren->DawnLight->RestoreLight(LightRestoreNormalized);
			UE_LOG(LogTemp, Display, TEXT("DBDGrace: %s fired, restored %.2f light"), *GetName(), LightRestoreNormalized);
		}
	}

	if (UDBDGameInstance* DBDGI = Cast<UDBDGameInstance>(GetGameInstance()))
	{
		DBDGI->UnlockAbility(GrantsAbility);
	}

	if (!LineId.IsNone())
	{
		if (UGameInstance* GI = GetGameInstance())
		{
			if (UDBDDialogueSubsystem* Dialogue = GI->GetSubsystem<UDBDDialogueSubsystem>())
			{
				Dialogue->TriggerLine(LineId, -1.0f, this, /*bIgnoreCombatState=*/true);
			}
		}
	}
}
