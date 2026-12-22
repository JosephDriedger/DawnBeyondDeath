#include "Game/DBDGameInstance.h"
#include "Game/DBDAudio.h"

#include "Characters/DBDCharacterBase.h"
#include "Components/DeathSystemComponent.h"
#include "Components/GraceComponent.h"
#include "Components/RepentanceComponent.h"
#include "Game/DBDSaveGame.h"
#include "Game/DBDTravel.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/CommandLine.h"

namespace
{
	constexpr int32 DBDSaveUserIndex = 0;

	/** A scripted run (-DBDTest=...). It keeps its own slots, so that nothing it does can touch a player's journey. */
	bool DBDIsTestRun()
	{
#if UE_BUILD_SHIPPING
		return false;
#else
		static const bool bTestRun = FCString::Stristr(FCommandLine::Get(), TEXT("-DBDTest=")) != nullptr;
		return bTestRun;
#endif
	}

	/** The first slot keeps the name the single save always had, so a journey saved before slots existed is still there. */
	FString DBDSaveSlotName(int32 Slot)
	{
		if (DBDIsTestRun()) return FString::Printf(TEXT("DawnBeyondDeath_Test_%d"), Slot + 1);
		return Slot <= 0 ? FString(TEXT("DawnBeyondDeath")) : FString::Printf(TEXT("DawnBeyondDeath_%d"), Slot + 1);
	}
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
	// One line per beat, so a test walk shows which parts of the story it played (STORYPATH.md section 6).
	UE_LOG(LogTemp, Display, TEXT("DBDStory: beat %s"), *BeatId.ToString());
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

void UDBDGameInstance::ResetForNewGame(int32 Slot)
{
	if (Slot < 0 || Slot >= SaveSlotCount)
	{
		Slot = FirstEmptySaveSlot();
		if (Slot < 0) Slot = FMath::Max(0, OldestSaveSlot());
	}
	ActiveSaveSlot       = Slot;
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
	Save->SavedAt = FDateTime::UtcNow();

	// Only the menu may replace a journey: it asks first. A run that did not start there (Play in the editor on a region's
	// map) takes an empty slot, and when every slot holds a journey it is not kept. Test slots are the tests' own to reuse.
	if (ActiveSaveSlot < 0 || ActiveSaveSlot >= SaveSlotCount)
	{
		ActiveSaveSlot = FirstEmptySaveSlot();
		if (ActiveSaveSlot < 0 && DBDIsTestRun()) ActiveSaveSlot = FMath::Max(0, OldestSaveSlot());
	}
	if (ActiveSaveSlot < 0)
	{
		UE_LOG(LogTemp, Display, TEXT("DBDSave: not saved - every slot holds a journey and this run did not start from the main menu"));
	}
	else if (UGameplayStatics::SaveGameToSlot(Save, DBDSaveSlotName(ActiveSaveSlot), DBDSaveUserIndex))
	{
		UE_LOG(LogTemp, Display, TEXT("DBDSave: %s"), *DBDSaveSlotName(ActiveSaveSlot));
		++SaveWriteCount;
	}

	// Keep the in-memory snapshot current too, in case a region gate reads it before anything
	// else triggers another write.
	TotalDeathCount = Deaths;
	RepentanceNormalized = Rep;
	GraceNormalized = Grace;
	bHasSnapshot = true;
}

bool UDBDGameInstance::HasSaveGame() const
{
	return NewestSaveSlot() >= 0;
}

FDBDSaveSlotInfo UDBDGameInstance::GetSaveSlotInfo(int32 Slot) const
{
	FDBDSaveSlotInfo Info;
	if (Slot < 0 || Slot >= SaveSlotCount || !UGameplayStatics::DoesSaveGameExist(DBDSaveSlotName(Slot), DBDSaveUserIndex)) return Info;

	const UDBDSaveGame* Save = Cast<UDBDSaveGame>(UGameplayStatics::LoadGameFromSlot(DBDSaveSlotName(Slot), DBDSaveUserIndex));
	if (!Save || Save->LastLevelName.IsEmpty()) return Info;

	Info.bExists = true;
	Info.LevelName = Save->LastLevelName;
	Info.TotalDeaths = Save->TotalDeathCount;
	Info.Purified = Save->PurifiedCount;
	Info.Destroyed = Save->DestroyedCount;
	Info.SavedAt = Save->SavedAt;
	return Info;
}

bool UDBDGameInstance::DeleteSaveSlot(int32 Slot)
{
	if (Slot < 0 || Slot >= SaveSlotCount || !UGameplayStatics::DoesSaveGameExist(DBDSaveSlotName(Slot), DBDSaveUserIndex)) return false;
	if (!UGameplayStatics::DeleteGameInSlot(DBDSaveSlotName(Slot), DBDSaveUserIndex)) return false;
	// the run that was kept there has nowhere to save to now: its next save goes to a free slot
	if (ActiveSaveSlot == Slot) ActiveSaveSlot = -1;
	return true;
}

int32 UDBDGameInstance::FirstEmptySaveSlot() const
{
	for (int32 Slot = 0; Slot < SaveSlotCount; ++Slot)
	{
		if (!GetSaveSlotInfo(Slot).bExists) return Slot;
	}
	return -1;
}

int32 UDBDGameInstance::NewestSaveSlot() const
{
	int32 Best = -1;
	FDateTime BestTime = FDateTime(0);
	for (int32 Slot = 0; Slot < SaveSlotCount; ++Slot)
	{
		const FDBDSaveSlotInfo Info = GetSaveSlotInfo(Slot);
		if (Info.bExists && (Best < 0 || Info.SavedAt > BestTime)) { Best = Slot; BestTime = Info.SavedAt; }
	}
	return Best;
}

int32 UDBDGameInstance::OldestSaveSlot() const
{
	int32 Best = -1;
	FDateTime BestTime = FDateTime(0);
	for (int32 Slot = 0; Slot < SaveSlotCount; ++Slot)
	{
		const FDBDSaveSlotInfo Info = GetSaveSlotInfo(Slot);
		if (Info.bExists && (Best < 0 || Info.SavedAt < BestTime)) { Best = Slot; BestTime = Info.SavedAt; }
	}
	return Best;
}

bool UDBDGameInstance::LoadSaveGameAndTravel(int32 Slot)
{
	if (Slot < 0) Slot = NewestSaveSlot();
	if (Slot < 0 || Slot >= SaveSlotCount) return false;

	UDBDSaveGame* Save = Cast<UDBDSaveGame>(UGameplayStatics::LoadGameFromSlot(DBDSaveSlotName(Slot), DBDSaveUserIndex));
	if (!Save || Save->LastLevelName.IsEmpty()) return false;

	ActiveSaveSlot = Slot;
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
