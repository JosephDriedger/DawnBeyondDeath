#include "Game/DBDGameInstance.h"
#include "Game/DBDAudio.h"

#include "Characters/DBDCharacterBase.h"
#include "Components/DeathSystemComponent.h"
#include "Components/GraceComponent.h"
#include "Components/RepentanceComponent.h"
#include "Game/DBDSaveGame.h"
#include "Game/DBDTravel.h"
#include "Kismet/GameplayStatics.h"

namespace
{
	const FString DBDSaveSlotName = TEXT("DawnBeyondDeath");
	constexpr int32 DBDSaveUserIndex = 0;
}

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
	LastShrineId = ShrineId;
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
	if (BeatId.IsNone() || FiredStoryBeats.Contains(BeatId)) return;
	FiredStoryBeats.Add(BeatId);
	OnStoryBeatFired.Broadcast(BeatId);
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
	LastShrineId         = NAME_None;
	bShouldResumeAtLastShrine = false;
	UnlockedAbilityMask  = 1 << int32(EDBDAbility::Pulse);
	PurifiedCount        = 0;
	DestroyedCount       = 0;
	ClearShrineProgress();
	FiredStoryBeats.Empty();
}

bool UDBDGameInstance::HasAbility(EDBDAbility Ability) const
{
	return Ability != EDBDAbility::None && (UnlockedAbilityMask & (1 << int32(Ability))) != 0;
}

void UDBDGameInstance::UnlockAbility(EDBDAbility Ability, bool bAnnounce)
{
	if (Ability == EDBDAbility::None || HasAbility(Ability)) return;
	UnlockedAbilityMask |= 1 << int32(Ability);
	UE_LOG(LogTemp, Display, TEXT("DBDAbility: unlocked %s"), *DBDAbility::DisplayName(Ability).ToString());
	if (bAnnounce)
	{
		AnnounceAbility(Ability);
	}
}

void UDBDGameInstance::AnnounceAbility(EDBDAbility Ability)
{
	DBDAudio::Play(this, TEXT("Unlock"));
	OnAbilityUnlocked.Broadcast(Ability);
}

void UDBDGameInstance::WriteSaveGame()
{
	UDBDSaveGame* Save = Cast<UDBDSaveGame>(UGameplayStatics::CreateSaveGameObject(UDBDSaveGame::StaticClass()));
	if (!Save) return;

	UWorld* World = GetWorld();

	// Read live values off the current pawn when there is one, so this is safe to call mid-region
	// (a shrine touch) and not just at a region-transition gate, where the GameInstance's own
	// RepentanceNormalized/GraceNormalized/TotalDeathCount were last written.
	int32 Deaths = TotalDeathCount;
	float Rep = RepentanceNormalized;
	float Grace = GraceNormalized;
	if (APawn* Pawn = World ? UGameplayStatics::GetPlayerPawn(World, 0) : nullptr)
	{
		if (ADBDCharacterBase* Char = Cast<ADBDCharacterBase>(Pawn))
		{
			if (UDeathSystemComponent* Death = Char->GetDeathSystem()) Deaths = Death->DeathCount;
			if (URepentanceComponent* RepComp = Char->GetRepentanceSystem()) Rep = RepComp->GetRepentanceNormalized();
			if (UGraceComponent* GraceComp = Char->GetGraceSystem()) Grace = GraceComp->GetGraceNormalized();
		}
	}

	if (World)
	{
		// All region maps live under /Game/Maps/Regions/ (see each FDBDRegionDef's Gates); storing
		// the full path avoids any ambiguity with the project's older, unused map copies that share
		// the same short names.
		Save->LastLevelName = TEXT("/Game/Maps/Regions/") + UGameplayStatics::GetCurrentLevelName(World, true);
	}
	Save->LastShrineId = LastShrineId;
	Save->TotalDeathCount = Deaths;
	Save->RepentanceNormalized = Rep;
	Save->GraceNormalized = Grace;
	Save->TouchedShrineIds = TouchedShrineIds.Array();
	Save->FiredStoryBeats = FiredStoryBeats.Array();
	Save->UnlockedAbilityMask = UnlockedAbilityMask;
	Save->PurifiedCount = PurifiedCount;
	Save->DestroyedCount = DestroyedCount;

	UGameplayStatics::SaveGameToSlot(Save, DBDSaveSlotName, DBDSaveUserIndex);

	// Keep the in-memory snapshot current too, in case a region gate reads it before anything
	// else triggers another write.
	TotalDeathCount = Deaths;
	RepentanceNormalized = Rep;
	GraceNormalized = Grace;
	bHasSnapshot = true;
}

bool UDBDGameInstance::HasSaveGame() const
{
	return UGameplayStatics::DoesSaveGameExist(DBDSaveSlotName, DBDSaveUserIndex);
}

bool UDBDGameInstance::LoadSaveGameAndTravel()
{
	if (!HasSaveGame()) return false;

	UDBDSaveGame* Save = Cast<UDBDSaveGame>(UGameplayStatics::LoadGameFromSlot(DBDSaveSlotName, DBDSaveUserIndex));
	if (!Save || Save->LastLevelName.IsEmpty()) return false;

	TotalDeathCount      = Save->TotalDeathCount;
	RepentanceNormalized = Save->RepentanceNormalized;
	GraceNormalized      = Save->GraceNormalized;
	TouchedShrineIds     = TSet<FName>(Save->TouchedShrineIds);
	FiredStoryBeats      = TSet<FName>(Save->FiredStoryBeats);
	LastShrineId         = Save->LastShrineId;
	UnlockedAbilityMask  = Save->UnlockedAbilityMask | (1 << int32(EDBDAbility::Pulse));
	PurifiedCount        = Save->PurifiedCount;
	DestroyedCount       = Save->DestroyedCount;
	bHasSnapshot         = true;
	bShouldResumeAtLastShrine = true;

	DBDTravel::FadeAndOpen(this, FName(*Save->LastLevelName));
	return true;
}
