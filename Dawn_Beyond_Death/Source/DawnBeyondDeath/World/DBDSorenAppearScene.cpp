#include "World/DBDSorenAppearScene.h"

#include "Characters/AurenCharacter.h"
#include "Characters/SorenCharacter.h"
#include "Components/CapsuleComponent.h"
#include "Components/SphereComponent.h"
#include "EngineUtils.h"
#include "World/DBDRegionActor.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Game/DBDDialogueSubsystem.h"
#include "Game/DBDFinale.h"
#include "Game/DBDStoryDirector.h"

ADBDSorenAppearScene::ADBDSorenAppearScene()
{
	PrimaryActorTick.bCanEverTick = true;
	Trigger = CreateDefaultSubobject<USphereComponent>(TEXT("Trigger"));
	SetRootComponent(Trigger);
	Trigger->SetSphereRadius(TriggerRadius);
	Trigger->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	Trigger->SetGenerateOverlapEvents(true);
}

void ADBDSorenAppearScene::BeginPlay()
{
	Super::BeginPlay();

	Trigger->SetSphereRadius(TriggerRadius);

	UClass* SorenClass = LoadClass<AActor>(nullptr, TEXT("/Game/Characters/Soren/BP_Soren.BP_Soren_C"));
	if (SorenClass)
	{
		const FVector SpawnLoc = SorenSpawnLocation.IsZero() ? GetActorLocation() : SorenSpawnLocation;
		FActorSpawnParameters Params;
		Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
		if (AActor* A = GetWorld()->SpawnActor<AActor>(SorenClass, SpawnLoc, SorenSpawnRotation, Params))
		{
			Soren = Cast<ASorenCharacter>(A);
			if (Soren)
			{
				// He waits where he is, unseen and still, until the scene begins: his ground (a far ridge) may not be
				// built yet, and he used to fall through the world and play his scene 4 km below it.
				Soren->GetCharacterMovement()->DisableMovement();
				Soren->SetActorHiddenInGame(true);
			}
		}
	}

	Trigger->OnComponentBeginOverlap.AddDynamic(this, &ADBDSorenAppearScene::OnOverlapBegin);
	CheckInside();
}

void ADBDSorenAppearScene::CheckInside()
{
	TArray<AActor*> Inside;
	Trigger->UpdateOverlaps();
	Trigger->GetOverlappingActors(Inside, AAurenCharacter::StaticClass());
	for (AActor* A : Inside)
	{
		OnOverlapBegin(Trigger, A, nullptr, 0, false, FHitResult());
	}
}

void ADBDSorenAppearScene::OnOverlapBegin(UPrimitiveComponent* Comp, AActor* Other, UPrimitiveComponent* OtherComp,
                                           int32 OtherBodyIndex, bool bFromSweep, const FHitResult& Sweep)
{
	if (Cast<AAurenCharacter>(Other))
	{
		UE_LOG(LogTemp, Display, TEXT("DBDScene: Auren is in %s (fired %d, Soren %s)"), *BeatId.ToString(), bFired ? 1 : 0, Soren ? TEXT("there") : TEXT("MISSING"));
	}
	if (bFired || !Soren || !Cast<AAurenCharacter>(Other)) return;

	UGameInstance* GI = GetGameInstance();
	UDBDStoryDirector* Director = GI ? GI->GetSubsystem<UDBDStoryDirector>() : nullptr;
	if (!Director) return;
	// The confrontation must play every time Auren arrives: once fired, the beat is written into the
	// save, and a run saved mid-fight would come back to a Soren who never fights.
	if (!bBeginBossFightAfterLines && !Director->TryFireBeat(BeatId)) return;

	bFired = true;
	// Now he is put on the ground there (built first if it is not yet) and shown.
	for (TActorIterator<ADBDRegionActor> It(GetWorld()); It; ++It)
	{
		const FVector At = SorenSpawnLocation.IsZero() ? GetActorLocation() : SorenSpawnLocation;
		// (kept while he is on it: the ridge in Ashen Rise is further off than the world is loaded, and he fell out of the shot)
		It->HoldGroundAt(At, HoldSeconds + 20.0f);
		float Ground = It->GetGroundHeight(At.X, At.Y);
		// Stand on what is built there, not in it: the Dawn Terrace's floor lies over the land, and he stood in it to the waist.
		FHitResult Floor;
		FCollisionQueryParams Params(SCENE_QUERY_STAT(DBDSorenStand), false, Soren);
		Params.AddIgnoredActor(Other);
		if (GetWorld()->LineTraceSingleByObjectType(Floor, FVector(At.X, At.Y, Ground + 200.0f), FVector(At.X, At.Y, Ground), FCollisionObjectQueryParams(ECC_WorldStatic), Params)
			&& !Floor.bStartPenetrating)
		{
			Ground = Floor.ImpactPoint.Z;
		}
		const float Z = Ground + Soren->GetCapsuleComponent()->GetScaledCapsuleHalfHeight() + 10.0f;
		Soren->SetActorLocation(FVector(At.X, At.Y, Z), false, nullptr, ETeleportType::TeleportPhysics);
		break;
	}
	Soren->GetCharacterMovement()->SetMovementMode(MOVE_Walking);
	Soren->SetActorHiddenInGame(false);
	UE_LOG(LogTemp, Display, TEXT("DBDScene: %s begins (Soren at %s, %d line(s))"), *BeatId.ToString(), *Soren->GetActorLocation().ToCompactString(), (LineId.IsNone() ? 0 : 1) + ExtraLineIds.Num());
	Director->SetEnemiesFrozen(true);
	Director->CutTo(Soren, HoldSeconds);

	LineSequence.Reset();
	if (!LineId.IsNone()) LineSequence.Add(LineId);
	LineSequence.Append(ExtraLineIds);
	LineSeqIndex = 0;
	if (LineSequence.Num() > 0)
	{
		GetWorldTimerManager().SetTimer(SpeakTimer, this, &ADBDSorenAppearScene::SpeakNextLine, 0.5f, false);
	}
	if (bBeginBossFightAfterLines)
	{
		GetWorldTimerManager().SetTimer(WalkTimer, this, &ADBDSorenAppearScene::BeginCombat, StandSeconds, false);
	}
	else
	{
		GetWorldTimerManager().SetTimer(WalkTimer, this, &ADBDSorenAppearScene::BeginWalkAway, StandSeconds, false);
	}
}

void ADBDSorenAppearScene::SpeakNextLine()
{
	if (!LineSequence.IsValidIndex(LineSeqIndex)) return;

	if (UGameInstance* GI = GetGameInstance())
	{
		if (UDBDDialogueSubsystem* Dialogue = GI->GetSubsystem<UDBDDialogueSubsystem>())
		{
			if (!Dialogue->TriggerLine(LineSequence[LineSeqIndex], -1.0f, Soren, /*bIgnoreCombatState=*/true))
			{
				UE_LOG(LogTemp, Warning, TEXT("DBDScene: line %s was not shown (already said, or a more important line was up)"), *LineSequence[LineSeqIndex].ToString());
			}
		}
	}

	++LineSeqIndex;
	if (LineSequence.IsValidIndex(LineSeqIndex))
	{
		GetWorldTimerManager().SetTimer(SpeakTimer, this, &ADBDSorenAppearScene::SpeakNextLine, LineIntervalSeconds, false);
	}
}

void ADBDSorenAppearScene::BeginWalkAway()
{
	if (!Soren)
	{
		VanishSoren();
		return;
	}

	WalkTarget = Soren->GetActorLocation() + ChooseWalkAwayDirection() * WalkAwayDistance;
	Soren->SetActorRotation((WalkTarget - Soren->GetActorLocation()).GetSafeNormal2D().Rotation());
	bWalking = true;
	StuckSeconds = 0.0f;

	const float WalkSpeed = FMath::Max(Soren->GetCharacterMovement()->MaxWalkSpeed, 1.0f);
	const float VanishDelay = FMath::Max(HoldSeconds - StandSeconds, WalkAwayDistance / WalkSpeed);
	GetWorldTimerManager().SetTimer(VanishTimer, this, &ADBDSorenAppearScene::VanishSoren, VanishDelay, false);
}

FVector ADBDSorenAppearScene::ChooseWalkAwayDirection() const
{
	const FVector From = Soren->GetActorLocation();
	const APawn* Auren = GetWorld()->GetFirstPlayerController() ? GetWorld()->GetFirstPlayerController()->GetPawn() : nullptr;
	FVector Away = Auren ? (From - Auren->GetActorLocation()).GetSafeNormal2D() : Soren->GetActorForwardVector().GetSafeNormal2D();
	if (Away.IsNearlyZero()) Away = Soren->GetActorForwardVector().GetSafeNormal2D();

	FCollisionQueryParams Params(SCENE_QUERY_STAT(DBDSorenWalkAway), false, Soren);
	if (Auren) Params.AddIgnoredActor(Auren);
	const FCollisionObjectQueryParams Objects(ECC_WorldStatic);
	FVector Best = Away;
	float BestClear = -1.0f;
	for (const float Turn : {0.0f, 30.0f, -30.0f, 60.0f, -60.0f, 90.0f, -90.0f, 135.0f, -135.0f})
	{
		const FVector Dir = Away.RotateAngleAxis(Turn, FVector::UpVector);
		FHitResult Hit;
		const FVector Chest = From + FVector(0.0f, 0.0f, 40.0f);
		const float Clear = GetWorld()->LineTraceSingleByObjectType(Hit, Chest, Chest + Dir * WalkAwayDistance, Objects, Params)
			? Hit.Distance : WalkAwayDistance;
		if (Clear >= WalkAwayDistance - 1.0f) return Dir;   // open the whole way: the least turn wins
		if (Clear > BestClear) { BestClear = Clear; Best = Dir; }
	}
	return Best;
}

void ADBDSorenAppearScene::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!bWalking || !Soren) return;

	const FVector Dir = (WalkTarget - Soren->GetActorLocation()).GetSafeNormal();
	Soren->AddMovementInput(Dir);

	// If something still stops him (a step, a fallen block), he does not walk on the spot: he fades.
	StuckSeconds = Soren->GetVelocity().Size2D() < 20.0f ? StuckSeconds + DeltaTime : 0.0f;
	if (StuckSeconds > 0.75f)
	{
		VanishSoren();
	}
}

void ADBDSorenAppearScene::BeginCombat()
{
	if (Soren)
	{
		// The memories between phases and the ending (FINALE.md §4-6).
		if (ADBDFinaleDirector* Finale = GetWorld()->SpawnActor<ADBDFinaleDirector>(ADBDFinaleDirector::StaticClass(), Soren->GetActorTransform()))
		{
			Finale->Begin(Soren);
		}
		Soren->BeginBossFight();
	}

	if (UGameInstance* GI = GetGameInstance())
	{
		if (UDBDStoryDirector* Director = GI->GetSubsystem<UDBDStoryDirector>())
		{
			Director->SetEnemiesFrozen(false);
			Director->ReturnToPlayer();
		}
	}
}

void ADBDSorenAppearScene::VanishSoren()
{
	bWalking = false;
	GetWorldTimerManager().ClearTimer(VanishTimer);   // he may fade early (stuck) before the timer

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
