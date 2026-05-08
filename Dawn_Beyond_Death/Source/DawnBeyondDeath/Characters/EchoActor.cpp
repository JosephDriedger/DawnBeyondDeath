#include "Characters/EchoActor.h"
#include "Components/SkeletalMeshComponent.h"
#include "Kismet/GameplayStatics.h"

AEchoActor::AEchoActor()
{
	PrimaryActorTick.bCanEverTick = true;

	GhostMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("GhostMesh"));
	SetRootComponent(GhostMesh);
}

void AEchoActor::BeginPlay()
{
	Super::BeginPlay();
}

void AEchoActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	ElapsedSeconds += DeltaTime;

	if (LifespanSeconds > 0.0f && ElapsedSeconds >= LifespanSeconds)
	{
		Destroy();
		return;
	}

	// ── Movement playback ──────────────────────────────────────────────────────
	if (PlaybackFrames.Num() > 1)
	{
		float TotalDuration = PlaybackFrames.Last().Timestamp;
		if (TotalDuration > 0.0f)
		{
			// Loop the playback
			float PlaybackTime = FMath::Fmod(ElapsedSeconds * PlaybackSpeed, TotalDuration);

			// Find the two frames bracketing PlaybackTime
			for (int32 i = 0; i < PlaybackFrames.Num() - 1; ++i)
			{
				if (PlaybackTime >= PlaybackFrames[i].Timestamp &&
				    PlaybackTime <  PlaybackFrames[i + 1].Timestamp)
				{
					float SegDuration = PlaybackFrames[i + 1].Timestamp - PlaybackFrames[i].Timestamp;
					float Alpha = SegDuration > KINDA_SMALL_NUMBER
						? (PlaybackTime - PlaybackFrames[i].Timestamp) / SegDuration
						: 0.0f;

					FVector  NewLoc = FMath::Lerp(PlaybackFrames[i].Location, PlaybackFrames[i + 1].Location, Alpha);
					FRotator NewRot = FMath::Lerp(PlaybackFrames[i].Rotation, PlaybackFrames[i + 1].Rotation, Alpha);
					SetActorLocationAndRotation(NewLoc, NewRot);
					break;
				}
			}
		}
	}

	if (ProximityRadius > 0.0f)
	{
		CheckPlayerProximity();
	}
}

void AEchoActor::Initialize(const FEchoRecord& Record, const TArray<FEchoFrame>& Frames)
{
	SourceRecord = Record;
	SetActorLocation(Record.WorldLocation);
	SetActorRotation(Record.WorldRotation);

	PlaybackFrames = Frames;

	// Normalize timestamps so playback always starts at t=0
	if (PlaybackFrames.Num() > 0)
	{
		float FirstTimestamp = PlaybackFrames[0].Timestamp;
		for (FEchoFrame& Frame : PlaybackFrames)
		{
			Frame.Timestamp -= FirstTimestamp;
		}
	}
}

float AEchoActor::TakeDamage(float DamageAmount, const FDamageEvent& DamageEvent,
	AController* EventInstigator, AActor* DamageCauser)
{
	// Echoes absorb all damage — they are memory, not matter
	return 0.0f;
}

void AEchoActor::CheckPlayerProximity()
{
	APawn* Player = UGameplayStatics::GetPlayerPawn(this, 0);
	if (!Player) return;

	float Distance = FVector::Dist(GetActorLocation(), Player->GetActorLocation());
	bool bNearNow = Distance <= ProximityRadius;

	if (bNearNow && !bPlayerInProximity)
	{
		bPlayerInProximity = true;
		OnPlayerApproached.Broadcast(Distance);
	}
	else if (!bNearNow && bPlayerInProximity)
	{
		bPlayerInProximity = false;
		OnPlayerLeft.Broadcast(Distance);
	}
}
