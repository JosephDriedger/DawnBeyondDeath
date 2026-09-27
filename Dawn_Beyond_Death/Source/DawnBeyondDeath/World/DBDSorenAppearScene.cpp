#include "World/DBDSorenWatchScene.h"

#include "Characters/AurenCharacter.h"
#include "Characters/SorenCharacter.h"
#include "Components/SphereComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Game/DBDStoryDirector.h"

ADBDSorenWatchScene::ADBDSorenWatchScene()
{
	PrimaryActorTick.bCanEverTick = true;
	Trigger = CreateDefaultSubobject<USphereComponent>(TEXT("Trigger"));
	SetRootComponent(Trigger);
	Trigger->SetSphereRadius(TriggerRadius);
	Trigger->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	Trigger->SetGenerateOverlapEvents(true);
}

void ADBDSorenWatchScene::BeginPlay()
{
	Super::BeginPlay();

	Trigger->SetSphereRadius(TriggerRadius);

	static UClass* SorenClass = LoadClass<AActor>(nullptr, TEXT("/Game/Characters/Soren/BP_Soren.BP_Soren_C"));
	if (SorenClass)
	{
		const FVector SpawnLoc = SorenSpawnLocation.IsZero() ? GetActorLocation() : SorenSpawnLocation;
		FActorSpawnParameters Params;
		Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
		if (AActor* A = GetWorld()->SpawnActor<AActor>(SorenClass, SpawnLoc, SorenSpawnRotation, Params))
		{
			Soren = Cast<ASorenCharacter>(A);
		}
	}

	Trigger->OnComponentBeginOverlap.AddDynamic(this, &ADBDSorenWatchScene::OnOverlapBegin);
	CheckInside();
}

void ADBDSorenWatchScene::CheckInside()
{
	TArray<AActor*> Inside;
	Trigger->UpdateOverlaps();
	Trigger->GetOverlappingActors(Inside, AAurenCharacter::StaticClass());
	for (AActor* A : Inside)
	{
		OnOverlapBegin(Trigger, A, nullptr, 0, false, FHitResult());
	}
}

void ADBDSorenWatchScene::OnOverlapBegin(UPrimitiveComponent* Comp, AActor* Other, UPrimitiveComponent* OtherComp,
                                          int32 OtherBodyIndex, bool bFromSweep, const FHitResult& Sweep)
{
	if (bFired || !Soren || !Cast<AAurenCharacter>(Other)) return;

	UGameInstance* GI = GetGameInstance();
	UDBDStoryDirector* Director = GI ? GI->GetSubsystem<UDBDStoryDirector>() : nullptr;
	if (!Director || !Director->TryFireBeat(BeatId)) return;

	bFired = true;
	Director->SetEnemiesFrozen(true);
	Director->CutTo(Soren, HoldSeconds);

	GetWorldTimerManager().SetTimer(WalkTimer, this, &ADBDSorenWatchScene::BeginWalkAway, StandSeconds, false);
}

void ADBDSorenWatchScene::BeginWalkAway()
{
	if (!Soren)
	{
		VanishSoren();
		return;
	}

	WalkTarget = Soren->GetActorLocation() + Soren->GetActorForwardVector() * WalkAwayDistance;
	Soren->SetActorRotation((WalkTarget - Soren->GetActorLocation()).Rotation());
	bWalking = true;

	const float WalkSpeed = FMath::Max(Soren->GetCharacterMovement()->MaxWalkSpeed, 1.0f);
	const float VanishDelay = FMath::Max(HoldSeconds - StandSeconds, WalkAwayDistance / WalkSpeed);
	GetWorldTimerManager().SetTimer(VanishTimer, this, &ADBDSorenWatchScene::VanishSoren, VanishDelay, false);
}

void ADBDSorenWatchScene::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!bWalking || !Soren) return;

	const FVector Dir = (WalkTarget - Soren->GetActorLocation()).GetSafeNormal();
	Soren->AddMovementInput(Dir);
}

void ADBDSorenWatchScene::VanishSoren()
{
	bWalking = false;

	if (Soren)
	{
		Soren->Destroy();
		Soren = nullptr;
	}

	if (UGameInstance* GI = GetGameInstance())
	{
		if (UDBDStoryDirector* Director = GI->GetSubsystem<UDBDStoryDirector>())
		{
			Director->SetEnemiesFrozen(false);
		}
	}
}
