#include "World/DBDRegionGate.h"

#include "Characters/AurenCharacter.h"
#include "Components/DeathSystemComponent.h"
#include "Components/GraceComponent.h"
#include "Components/RepentanceComponent.h"
#include "Components/SphereComponent.h"
#include "Components/DawnLightComponent.h"
#include "Game/DBDGameInstance.h"
#include "Game/DBDHUD.h"
#include "Game/DBDTravel.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"

ADBDRegionGate::ADBDRegionGate()
{
	PrimaryActorTick.bCanEverTick = false;
	Trigger = CreateDefaultSubobject<USphereComponent>(TEXT("Trigger"));
	SetRootComponent(Trigger);
	Trigger->SetSphereRadius(900.0f);
	Trigger->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	Trigger->SetGenerateOverlapEvents(true);
}

void ADBDRegionGate::Configure(FName InNextLevel, float Radius, FName InRequiresBeat, const FText& InShutTitle, const FText& InShutHint)
{
	NextLevel = InNextLevel;
	RequiresBeat = InRequiresBeat;
	ShutTitle = InShutTitle;
	ShutHint = InShutHint;
	Trigger->SetSphereRadius(Radius);
	CheckInside();
}

void ADBDRegionGate::CheckInside()
{
	// Auren may already be standing in the gate when it streams in (or when it is configured after spawning)
	if (!HasActorBegunPlay()) return;
	TArray<AActor*> Inside;
	Trigger->UpdateOverlaps();
	Trigger->GetOverlappingActors(Inside, AAurenCharacter::StaticClass());
	for (AActor* A : Inside)
	{
		OnOverlap(Trigger, A, nullptr, 0, false, FHitResult());
	}
}

bool ADBDRegionGate::IsOpen() const
{
	const UDBDGameInstance* GI = Cast<UDBDGameInstance>(GetGameInstance());
	return RequiresBeat.IsNone() || (GI && GI->HasStoryBeatFired(RequiresBeat));
}

void ADBDRegionGate::BeginPlay()
{
	Super::BeginPlay();
	Trigger->OnComponentBeginOverlap.AddDynamic(this, &ADBDRegionGate::OnOverlap);
	CheckInside();
}

void ADBDRegionGate::OnOverlap(UPrimitiveComponent* Comp, AActor* Other, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
                               const FHitResult& Sweep)
{
	AAurenCharacter* Auren = Cast<AAurenCharacter>(Other);
	if (!Auren || bFired || NextLevel.IsNone())
	{
		return;
	}
	if (!IsOpen())
	{
		// Shut: say where to go first. Shown each time he walks up to it (overlap begins once per approach).
		APlayerController* PC = Cast<APlayerController>(Auren->GetController());
		if (ADBDHUD* HUD = PC ? Cast<ADBDHUD>(PC->GetHUD()) : nullptr)
		{
			HUD->ShowHint(ShutTitle, ShutHint);
		}
		UE_LOG(LogTemp, Display, TEXT("DBDRegion: gate -> %s is shut until %s"), *NextLevel.ToString(), *RequiresBeat.ToString());
		return;
	}
	bFired = true;

	// carry the run across the load
	if (UDBDGameInstance* GI = Cast<UDBDGameInstance>(GetGameInstance()))
	{
		const int32 Deaths = Auren->GetDeathSystem() ? Auren->GetDeathSystem()->DeathCount : 0;
		const float Rep = Auren->GetRepentanceSystem() ? Auren->GetRepentanceSystem()->GetRepentanceNormalized() : 0.0f;
		const float Grace = Auren->GetGraceSystem() ? Auren->GetGraceSystem()->GetGraceNormalized() : 0.0f;
		GI->SaveSnapshot(Deaths, Rep, Grace);
		GI->LightThroughGate = Auren->DawnLight ? Auren->DawnLight->GetLightNormalized() : -1.0f;
	}
	DBDTravel::FadeAndOpen(this, NextLevel);
}
