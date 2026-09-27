#include "Game/DBDGameInstance.h"

UDBDGameInstance::UDBDGameInstance()
{
}

void UDBDGameInstance::Init()
{
	Super::Init();
}

void UDBDGameInstance::RegisterShrineTouched(FName ShrineId)
{
	if (ShrineId.IsNone()) return;
	TouchedShrineIds.Add(ShrineId);
}

bool UDBDGameInstance::WasShrineAlreadyTouched(FName ShrineId) const
{
	return !ShrineId.IsNone() && TouchedShrineIds.Contains(ShrineId);
}

void UDBDGameInstance::ClearShrineProgress()
{
	TouchedShrineIds.Empty();
}

void UDBDGameInstance::RegisterStoryBeatFired(FName BeatId)
{
	if (BeatId.IsNone()) return;
	FiredStoryBeats.Add(BeatId);
}

bool UDBDGameInstance::HasStoryBeatFired(FName BeatId) const
{
	return !BeatId.IsNone() && FiredStoryBeats.Contains(BeatId);
}

void UDBDGameInstance::SaveSnapshot(int32 DeathCount, float InRepentanceNormalized, float InGraceNormalized)
{
	TotalDeathCount      = DeathCount;
	RepentanceNormalized = FMath::Clamp(InRepentanceNormalized, 0.0f, 1.0f);
	GraceNormalized      = FMath::Clamp(InGraceNormalized,      0.0f, 1.0f);
	bHasSnapshot         = true;
}

void UDBDGameInstance::GetSnapshot(int32& OutDeathCount, float& OutRepentanceNormalized, float& OutGraceNormalized) const
{
	OutDeathCount             = TotalDeathCount;
	OutRepentanceNormalized   = RepentanceNormalized;
	OutGraceNormalized        = GraceNormalized;
}

void UDBDGameInstance::ResetForNewGame()
{
	TotalDeathCount      = 0;
	RepentanceNormalized = 0.0f;
	GraceNormalized      = 0.0f;
	bHasSnapshot         = false;
	ClearShrineProgress();
	FiredStoryBeats.Empty();
}
