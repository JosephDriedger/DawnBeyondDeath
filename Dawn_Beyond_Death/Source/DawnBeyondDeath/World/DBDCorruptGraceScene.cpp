#include "World/DBDCorruptGraceScene.h"

#include "Anim/DBDAnimInstance.h"
#include "Characters/AurenCharacter.h"
#include "Characters/CorruptCharacter.h"
#include "Characters/LurkerCharacter.h"
#include "Components/SphereComponent.h"
#include "EngineUtils.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Game/DBDGameInstance.h"
#include "Game/DBDStoryDirector.h"

ADBDCorruptGraceScene::ADBDCorruptGraceScene()
{
	PrimaryActorTick.bCanEverTick = true;
	Trigger = CreateDefaultSubobject<USphereComponent>(TEXT("Trigger"));
	SetRootComponent(Trigger);
	Trigger->SetSphereRadius(TriggerRadius);
	Trigger->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	Trigger->SetGenerateOverlapEvents(true);
}

void ADBDCorruptGraceScene::BeginPlay()
{
	Super::BeginPlay();

	Trigger->SetSphereRadius(TriggerRadius);
	Trigger->OnComponentBeginOverlap.AddDynamic(this, &ADBDCorruptGraceScene::OnOverlapBegin);
	CheckInside();
}

void ADBDCorruptGraceScene::CheckInside()
{
	TArray<AActor*> Inside;
	Trigger->UpdateOverlaps();
	Trigger->GetOverlappingActors(Inside, AAurenCharacter::StaticClass());
	for (AActor* A : Inside)
	{
		OnOverlapBegin(Trigger, A, nullptr, 0, false, FHitResult());
	}
}

ACorruptCharacter* ADBDCorruptGraceScene::FindNearbyCorrupt() const
{
	ACorruptCharacter* Best = nullptr;
	float BestDist = CorruptSearchRadius;
	for (TActorIterator<ACorruptCharacter> It(GetWorld()); It; ++It)
	{
		if (!It->IsAlive()) continue;
		const float Dist = FVector::Dist(It->GetActorLocation(), GetActorLocation());
		if (Dist <= BestDist)
		{
			Best = *It;
			BestDist = Dist;
		}
	}
	return Best;
}

void ADBDCorruptGraceScene::FreezeBlockedLurkers() const
{
	const FVector Center = StepToLocation.IsZero() && Corrupt ? Corrupt->GetActorLocation() : StepToLocation;
	for (TActorIterator<ALurkerCharacter> It(GetWorld()); It; ++It)
	{
		if (FVector::Dist(It->GetActorLocation(), Center) <= FreezeLurkerRadius)
		{
			It->SetFrozen(true);
		}
	}
}

void ADBDCorruptGraceScene::OnOverlapBegin(UPrimitiveComponent* Comp, AActor* Other, UPrimitiveComponent* OtherComp,
                                            int32 OtherBodyIndex, bool bFromSweep, const FHitResult& Sweep)
{
	if (bFired || !Cast<AAurenCharacter>(Other)) return;

	ACorruptCharacter* Found = FindNearbyCorrupt();

	UGameInstance* GI = GetGameInstance();
	UDBDStoryDirector* Director = GI ? GI->GetSubsystem<UDBDStoryDirector>() : nullptr;
	if (!Director || !Director->TryFireBeat(BeatId)) return;

	bFired = true;
	Corrupt = Found;

	// The gift does not depend on the one who was meant to rise: freed or ended before Auren reached the fork (a Beam
	// reaches further than this trigger), the light still comes, and the road past the Fork is fought with Light Step.
	if (UDBDGameInstance* DBDGI = Cast<UDBDGameInstance>(GI))
	{
		DBDGI->UnlockAbility(GrantsAbility);
	}
	if (!Corrupt)
	{
		FreezeBlockedLurkers();
		return;
	}

	// The Corrupt rises: stop its own AI so this scene alone drives it, undo the kneel-pose
	// movement lock (bStartKneeling set GetCharacterMovement()->DisableMovement() in BeginPlay),
	// and fade out the kneeling loop so normal locomotion blending takes over.
	Corrupt->SetFrozen(true);
	Corrupt->GetCharacterMovement()->SetMovementMode(MOVE_Walking);
	if (Corrupt->NativeAnim)
	{
		Corrupt->NativeAnim->StopClip(TEXT("KneelLoop"), 0.3f);
	}

	if (!StepToLocation.IsZero())
	{
		Corrupt->SetActorRotation((StepToLocation - Corrupt->GetActorLocation()).Rotation());
		bWalking = true;
	}

	// The path clears (WORLDS.md: "they turn toward him") - the Lurkers it's stepping in front of
	// stop hunting Auren. Frozen for good: the Corrupt neither attacks nor is destroyed on screen.
	FreezeBlockedLurkers();

	Director->CutTo(Corrupt, HoldSeconds);
}

void ADBDCorruptGraceScene::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!bWalking || !Corrupt) return;

	const FVector ToTarget = StepToLocation - Corrupt->GetActorLocation();
	if (ToTarget.SizeSquared2D() <= FMath::Square(40.0f))
	{
		bWalking = false;
		return;
	}
	Corrupt->AddMovementInput(ToTarget.GetSafeNormal());
}
