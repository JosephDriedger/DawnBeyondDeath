#include "World/DBDMemoryEchoScene.h"

#include "Characters/AurenCharacter.h"
#include "Characters/SorenCharacter.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/SphereComponent.h"
#include "Game/DBDStoryDirector.h"
#include "Materials/MaterialInterface.h"

ADBDMemoryEchoScene::ADBDMemoryEchoScene()
{
	PrimaryActorTick.bCanEverTick = true;
	Trigger = CreateDefaultSubobject<USphereComponent>(TEXT("Trigger"));
	SetRootComponent(Trigger);
	Trigger->SetSphereRadius(TriggerRadius);
	Trigger->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	Trigger->SetGenerateOverlapEvents(true);
}

void ADBDMemoryEchoScene::BeginPlay()
{
	Super::BeginPlay();

	Trigger->SetSphereRadius(TriggerRadius);
	Trigger->OnComponentBeginOverlap.AddDynamic(this, &ADBDMemoryEchoScene::OnOverlapBegin);
	CheckInside();
}

void ADBDMemoryEchoScene::CheckInside()
{
	TArray<AActor*> Inside;
	Trigger->UpdateOverlaps();
	Trigger->GetOverlappingActors(Inside, AAurenCharacter::StaticClass());
	for (AActor* A : Inside)
	{
		OnOverlapBegin(Trigger, A, nullptr, 0, false, FHitResult());
	}
}

void ADBDMemoryEchoScene::OnOverlapBegin(UPrimitiveComponent* Comp, AActor* Other, UPrimitiveComponent* OtherComp,
                                          int32 OtherBodyIndex, bool bFromSweep, const FHitResult& Sweep)
{
	if (bFired || !Cast<AAurenCharacter>(Other)) return;

	UGameInstance* GI = GetGameInstance();
	UDBDStoryDirector* Director = GI ? GI->GetSubsystem<UDBDStoryDirector>() : nullptr;
	if (!Director || !Director->TryFireBeat(BeatId)) return;

	bFired = true;

	const FVector Dir = (EndLocation - StartLocation).GetSafeNormal();
	const FVector Side = FVector::CrossProduct(Dir, FVector::UpVector).GetSafeNormal();
	const FRotator FacingRot = Dir.Rotation();

	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	static UClass* AurenEchoClass = LoadClass<AActor>(nullptr, TEXT("/Game/Characters/Echo/BP_EchoActor.BP_EchoActor_C"));
	if (AurenEchoClass)
	{
		AurenGhost = GetWorld()->SpawnActor<AActor>(AurenEchoClass, StartLocation, FacingRot, Params);
		if (AurenGhost)
		{
			AurenGhost->SetActorEnableCollision(false);
		}
	}

	static UClass* SorenClass = LoadClass<AActor>(nullptr, TEXT("/Game/Characters/Soren/BP_Soren.BP_Soren_C"));
	if (SorenClass)
	{
		if (AActor* A = GetWorld()->SpawnActor<AActor>(SorenClass, StartLocation + Side * SorenSideOffset, FacingRot, Params))
		{
			SorenGhost = Cast<ASorenCharacter>(A);
		}
	}

	if (SorenGhost)
	{
		SorenGhost->SetActorEnableCollision(false);
		if (UMaterialInterface* GhostMat = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Characters/Echo/MI_EchoGhost.MI_EchoGhost")))
		{
			if (USkeletalMeshComponent* Mesh = SorenGhost->GetMesh())
			{
				for (int32 i = 0; i < Mesh->GetNumMaterials(); ++i)
				{
					Mesh->SetMaterial(i, GhostMat);
				}
			}
		}
	}

	bPlaying = true;
	PlaybackSeconds = 0.0f;

	GetWorldTimerManager().SetTimer(EndTimer, this, &ADBDMemoryEchoScene::EndScene, WalkSeconds + LingerSeconds, false);
}

void ADBDMemoryEchoScene::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!bPlaying || (!AurenGhost && !SorenGhost)) return;

	PlaybackSeconds += DeltaTime;
	const float Alpha = FMath::Clamp(PlaybackSeconds / FMath::Max(WalkSeconds, 0.01f), 0.0f, 1.0f);

	const FVector Dir = (EndLocation - StartLocation).GetSafeNormal();
	const FVector Side = FVector::CrossProduct(Dir, FVector::UpVector).GetSafeNormal();
	const FRotator FacingRot = Dir.Rotation();
	const FVector Base = FMath::Lerp(StartLocation, EndLocation, Alpha);

	if (AurenGhost)
	{
		AurenGhost->SetActorLocationAndRotation(Base, FacingRot);
	}
	if (SorenGhost)
	{
		SorenGhost->SetActorLocationAndRotation(Base + Side * SorenSideOffset, FacingRot);
	}
}

void ADBDMemoryEchoScene::EndScene()
{
	bPlaying = false;

	if (AurenGhost)
	{
		AurenGhost->Destroy();
		AurenGhost = nullptr;
	}
	if (SorenGhost)
	{
		SorenGhost->Destroy();
		SorenGhost = nullptr;
	}
}
