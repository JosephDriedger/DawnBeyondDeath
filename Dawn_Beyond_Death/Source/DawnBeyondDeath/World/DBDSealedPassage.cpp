#include "World/DBDSealedPassage.h"

#include "Characters/AurenCharacter.h"
#include "Components/DeathSystemComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Game/DBDAssets.h"
#include "Game/DBDAudio.h"
#include "Game/DBDGameInstance.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "World/DBDImpactShake.h"

ADBDSealedPassage::ADBDSealedPassage()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.TickInterval = 0.25f;     // only watching for Auren until it opens

	Stones = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Stones"));
	SetRootComponent(Stones);
	Stones->SetMobility(EComponentMobility::Movable);
	Stones->SetCollisionProfileName(TEXT("BlockAll"));
}

void ADBDSealedPassage::Configure(FName InOpenedBeat, float InOpenRadius, const FVector& InExtent)
{
	OpenedBeat = InOpenedBeat;
	OpenRadius = InOpenRadius;
	Extent = InExtent;
}

void ADBDSealedPassage::SetStoneMaterial(UMaterialInterface* Material)
{
	if (Material) Stones->SetMaterial(0, Material);
}

void ADBDSealedPassage::BeginPlay()
{
	Super::BeginPlay();

	const UDBDGameInstance* GI = Cast<UDBDGameInstance>(GetGameInstance());
	if (GI && !OpenedBeat.IsNone() && GI->HasStoryBeatFired(OpenedBeat))
	{
		Destroy();      // opened before (this run, or the run a Continue resumed)
		return;
	}

	// The engine cube is 100 cm a side, centred: scale it to the stones and stand it on the ground.
	Stones->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube")));
	if (UMaterialInterface* Dark = LoadObject<UMaterialInterface>(nullptr, DBDAssets::DarkStoneMaterialPath))
	{
		Stones->SetMaterial(0, Dark);
	}
	Stones->SetWorldScale3D(Extent / 50.0f);
	ClosedAt = GetActorLocation() + FVector(0.0f, 0.0f, Extent.Z);
	SetActorLocation(ClosedAt);

	if (const AAurenCharacter* Auren = Cast<AAurenCharacter>(UGameplayStatics::GetPlayerPawn(this, 0)))
	{
		DeathsAtStart = Auren->GetDeathSystem() ? Auren->GetDeathSystem()->DeathCount : 0;
	}
}

void ADBDSealedPassage::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (Sinking >= 0.0f)
	{
		Sinking += DeltaSeconds;
		const float T = FMath::Clamp(Sinking / SinkSeconds, 0.0f, 1.0f);
		// down into the ground, grinding: a slow start, a little shudder
		const float Depth = (Extent.Z * 2.0f + 60.0f) * FMath::InterpEaseIn(0.0f, 1.0f, T, 2.0f);
		const FVector Shudder(FMath::FRandRange(-4.0f, 4.0f), FMath::FRandRange(-4.0f, 4.0f), 0.0f);
		SetActorLocation(ClosedAt - FVector(0.0f, 0.0f, Depth) + Shudder * (1.0f - T));
		if (T >= 1.0f)
		{
			Destroy();
		}
		return;
	}

	const AAurenCharacter* Auren = Cast<AAurenCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));
	if (!Auren) return;
	if (Auren->GetDeathSystem() && Auren->GetDeathSystem()->DeathCount > DeathsAtStart)
	{
		Open(TEXT("his first death here"));     // STORY.md Scene 4: he dies, and the way is open when he returns
	}
	else if (FVector::Dist2D(Auren->GetActorLocation(), GetActorLocation()) < OpenRadius)
	{
		Open(TEXT("he came to it"));
	}
}

void ADBDSealedPassage::Open(const TCHAR* Why)
{
	if (Sinking >= 0.0f) return;
	Sinking = 0.0f;
	PrimaryActorTick.TickInterval = 0.0f;
	UE_LOG(LogTemp, Display, TEXT("DBDSeal: %s opens (%s)"), *OpenedBeat.ToString(), Why);
	if (UDBDGameInstance* GI = Cast<UDBDGameInstance>(GetGameInstance()))
	{
		if (!OpenedBeat.IsNone()) GI->RegisterStoryBeatFired(OpenedBeat);
	}
	DBDAudio::Play(this, TEXT("Rumble"), 0.9f, 0.75f);
	DBDAudio::PlayAt(this, TEXT("Impact"), GetActorLocation(), 0.8f, 0.6f);
	if (APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0))
	{
		const APawn* Pawn = PC->GetPawn();
		if (Pawn && FVector::Dist(Pawn->GetActorLocation(), GetActorLocation()) < 6000.0f)
		{
			if (UDBDImpactShake* Shake = UDBDImpactShake::Get(PC)) Shake->Kick(0.5f);
		}
	}
}
