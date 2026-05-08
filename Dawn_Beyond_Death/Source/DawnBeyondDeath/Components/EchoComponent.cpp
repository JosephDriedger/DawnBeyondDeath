#include "Components/EchoComponent.h"
#include "Characters/EchoActor.h"
#include "GameFramework/Pawn.h"
#include "UObject/ConstructorHelpers.h"

UEchoComponent::UEchoComponent()
{
	// Tick is enabled in BeginPlay only for locally-controlled pawns
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = false;

	static ConstructorHelpers::FClassFinder<AActor> EchoActorBP(TEXT("/Game/Characters/Echo/BP_EchoActor"));
	if (EchoActorBP.Succeeded())
	{
		EchoActorClass = EchoActorBP.Class;
	}
}

void UEchoComponent::BeginPlay()
{
	Super::BeginPlay();

	// Only record movement for the local player — enemies don't need path history
	if (APawn* Pawn = Cast<APawn>(GetOwner()))
	{
		if (Pawn->IsLocallyControlled())
		{
			SetComponentTickEnabled(true);
		}
	}
}

void UEchoComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                    FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	TimeSinceLastRecord += DeltaTime;
	if (TimeSinceLastRecord < RecordInterval) return;
	TimeSinceLastRecord = 0.0f;

	AActor* Owner = GetOwner();
	if (!Owner) return;

	float Now = GetWorld()->GetTimeSeconds();

	FEchoFrame Frame;
	Frame.Location  = Owner->GetActorLocation();
	Frame.Rotation  = Owner->GetActorRotation();
	Frame.Timestamp = Now;
	MovementBuffer.Add(Frame);

	// Trim frames older than PlaybackDuration
	float Cutoff = Now - PlaybackDuration;
	while (MovementBuffer.Num() > 1 && MovementBuffer[0].Timestamp < Cutoff)
	{
		MovementBuffer.RemoveAt(0, 1, EAllowShrinking::No);
	}
}

void UEchoComponent::RecordDeathEcho(FVector Location, FRotator Rotation,
                                      int32 DeathIndex, const FString& Cause)
{
	UWorld* World = GetWorld();

	FEchoRecord Record;
	Record.WorldLocation = Location;
	Record.WorldRotation = Rotation;
	Record.Timestamp     = World ? World->GetTimeSeconds() : 0.0f;
	Record.DeathIndex    = DeathIndex;
	Record.Cause         = Cause;

	Echoes.Add(Record);
	while (Echoes.Num() > MaxEchoes)
	{
		Echoes.RemoveAt(0);
	}

	if (World)
	{
		SpawnEchoForRecord(Record, MovementBuffer);
	}
	OnEchoRecorded.Broadcast(Record);
}

bool UEchoComponent::GetLatestEcho(FEchoRecord& OutEcho) const
{
	if (Echoes.IsEmpty()) return false;
	OutEcho = Echoes.Last();
	return true;
}

void UEchoComponent::ClearEchoes()
{
	for (AEchoActor* Echo : SpawnedEchoes)
	{
		if (IsValid(Echo))
		{
			Echo->Destroy();
		}
	}
	SpawnedEchoes.Empty();
	Echoes.Empty();
}

AEchoActor* UEchoComponent::SpawnEchoForRecord(const FEchoRecord& Record,
                                                const TArray<FEchoFrame>& Frames)
{
	if (!EchoActorClass || !GetWorld()) return nullptr;

	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	AActor* SpawnedActor = GetWorld()->SpawnActor<AActor>(
		EchoActorClass, Record.WorldLocation, Record.WorldRotation, Params);

	if (!IsValid(SpawnedActor)) return nullptr;

	AEchoActor* Echo = Cast<AEchoActor>(SpawnedActor);
	if (!IsValid(Echo))
	{
		SpawnedActor->Destroy();
		return nullptr;
	}

	Echo->Initialize(Record, Frames);
	SpawnedEchoes.Add(Echo);
	return Echo;
}
