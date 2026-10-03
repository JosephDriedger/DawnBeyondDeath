#include "World/DBDDialogueTrigger.h"

#include "Characters/AurenCharacter.h"
#include "Components/RepentanceComponent.h"
#include "Components/SphereComponent.h"
#include "Game/DBDDialogueSubsystem.h"
#include "Game/DBDGameInstance.h"

ADBDDialogueTrigger::ADBDDialogueTrigger()
{
	PrimaryActorTick.bCanEverTick = false;
	Trigger = CreateDefaultSubobject<USphereComponent>(TEXT("Trigger"));
	SetRootComponent(Trigger);
	Trigger->SetSphereRadius(Radius);
	Trigger->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	Trigger->SetGenerateOverlapEvents(true);
}

void ADBDDialogueTrigger::BeginPlay()
{
	Super::BeginPlay();

	Trigger->SetSphereRadius(Radius);
	Trigger->OnComponentBeginOverlap.AddDynamic(this, &ADBDDialogueTrigger::OnOverlapBegin);
	if (bRearmOnExit)
	{
		Trigger->OnComponentEndOverlap.AddDynamic(this, &ADBDDialogueTrigger::OnOverlapEnd);
	}
	CheckInside();
}

void ADBDDialogueTrigger::CheckInside()
{
	TArray<AActor*> Inside;
	Trigger->UpdateOverlaps();
	Trigger->GetOverlappingActors(Inside, AAurenCharacter::StaticClass());
	for (AActor* A : Inside)
	{
		OnOverlapBegin(Trigger, A, nullptr, 0, false, FHitResult());
	}
}

void ADBDDialogueTrigger::OnOverlapBegin(UPrimitiveComponent* Comp, AActor* Other, UPrimitiveComponent* OtherComp,
                                          int32 OtherBodyIndex, bool bFromSweep, const FHitResult& Sweep)
{
	if (bFired || LineId.IsNone()) return;

	AAurenCharacter* Auren = Cast<AAurenCharacter>(Other);
	if (!Auren) return;

	UGameInstance* GI = GetGameInstance();
	const UDBDGameInstance* DBDGI = Cast<UDBDGameInstance>(GI);
	if (!RequiresBeat.IsNone() && (!DBDGI || !DBDGI->HasStoryBeatFired(RequiresBeat))) return;   // not yet: walking in again later still works
	UDBDDialogueSubsystem* Dialogue = GI ? GI->GetSubsystem<UDBDDialogueSubsystem>() : nullptr;
	if (!Dialogue) return;

	const float Rep = Auren->GetRepentanceSystem() ? Auren->GetRepentanceSystem()->GetRepentanceNormalized() : -1.0f;
	if (Dialogue->TriggerLine(LineId, Rep, Auren))
	{
		bFired = true;
	}
}

void ADBDDialogueTrigger::OnOverlapEnd(UPrimitiveComponent* Comp, AActor* Other, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (Cast<AAurenCharacter>(Other))
	{
		bFired = false;
	}
}
