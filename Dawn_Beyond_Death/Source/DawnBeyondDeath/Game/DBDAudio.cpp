#include "Game/DBDAudio.h"

#include "Characters/AurenCharacter.h"
#include "Components/AudioComponent.h"
#include "Components/DawnLightComponent.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "Game/DBDGameUserSettings.h"
#include "Game/DBDUIStyle.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundAttenuation.h"
#include "Sound/SoundBase.h"

namespace
{
	UDBDAudioLibrary* Library(const UObject* WorldContext)
	{
		const UWorld* W = WorldContext && GEngine ? GEngine->GetWorldFromContextObject(WorldContext, EGetWorldErrorMode::ReturnNull) : nullptr;
		UGameInstance* GI = W ? W->GetGameInstance() : nullptr;
		return GI ? GI->GetSubsystem<UDBDAudioLibrary>() : nullptr;
	}
}

USoundBase* UDBDAudioLibrary::Get(const TCHAR* Cue)
{
	const FName Name(Cue);
	if (const TObjectPtr<USoundBase>* Found = Cache.Find(Name))
	{
		return *Found;
	}
	USoundBase* S = LoadObject<USoundBase>(nullptr, *FString::Printf(TEXT("/Game/Audio/%s.%s"), Cue, Cue), nullptr, LOAD_NoWarn | LOAD_Quiet);
	if (S)
	{
		Cache.Add(Name, S);
	}
	else if (!Missing.Contains(Name))
	{
		Missing.Add(Name);
		UE_LOG(LogTemp, Verbose, TEXT("Audio: no asset for %s"), Cue);
	}
	return S;
}

USoundAttenuation* UDBDAudioLibrary::WorldAttenuation()
{
	if (!Falloff)
	{
		Falloff = NewObject<USoundAttenuation>(this);
		Falloff->Attenuation.bAttenuate = true;
		Falloff->Attenuation.bSpatialize = true;
		Falloff->Attenuation.AttenuationShape = EAttenuationShape::Sphere;
		Falloff->Attenuation.AttenuationShapeExtents = FVector(600.0f);
		Falloff->Attenuation.FalloffDistance = 3000.0f;
		Falloff->Attenuation.DistanceAlgorithm = EAttenuationDistanceModel::Logarithmic;
	}
	return Falloff;
}

float DBDAudio::MasterVolume()
{
	const UDBDGameUserSettings* S = UDBDGameUserSettings::Get();
	return S ? FMath::Clamp(S->MasterVolume, 0.0f, 1.0f) : 1.0f;
}

void DBDAudio::Play(const UObject* WorldContext, const TCHAR* Cue, float Volume, float Pitch)
{
	UE_LOG(LogTemp, Display, TEXT("Audio: %s"), Cue);
	UDBDAudioLibrary* Lib = Library(WorldContext);
	if (USoundBase* S = Lib ? Lib->Get(Cue) : nullptr)
	{
		UGameplayStatics::PlaySound2D(WorldContext, S, Volume * MasterVolume(), Pitch);
	}
}

void DBDAudio::PlayUi(const TCHAR* Cue)
{
	if (UWorld* World = DBDUI::GameWorld())
	{
		Play(World, Cue, 0.7f);
	}
}

void DBDAudio::PlayAt(const UObject* WorldContext, const TCHAR* Cue, const FVector& Location, float Volume, float Pitch)
{
	UE_LOG(LogTemp, Display, TEXT("Audio: %s"), Cue);
	UDBDAudioLibrary* Lib = Library(WorldContext);
	if (USoundBase* S = Lib ? Lib->Get(Cue) : nullptr)
	{
		UGameplayStatics::PlaySoundAtLocation(WorldContext, S, Location, Volume * MasterVolume(), Pitch, 0.0f, Lib->WorldAttenuation());
	}
}

UAudioComponent* DBDAudio::StartLoop(const UObject* WorldContext, const TCHAR* Cue, float Volume)
{
	UE_LOG(LogTemp, Display, TEXT("Audio: loop %s"), Cue);
	UDBDAudioLibrary* Lib = Library(WorldContext);
	USoundBase* S = Lib ? Lib->Get(Cue) : nullptr;
	if (!S) return nullptr;
	UAudioComponent* C = UGameplayStatics::CreateSound2D(WorldContext, S, Volume * MasterVolume(), 1.0f, 0.0f, nullptr, /*bPersistAcrossLevelTransition=*/false, /*bAutoDestroy=*/false);
	if (C) C->Play();
	return C;
}

// -------------------------------------------------------------------------------------------------------------------
UDBDAudioDirector* UDBDAudioDirector::Get(const UObject* WorldContext)
{
	const UWorld* W = WorldContext ? GEngine->GetWorldFromContextObject(WorldContext, EGetWorldErrorMode::ReturnNull) : nullptr;
	return W ? W->GetSubsystem<UDBDAudioDirector>() : nullptr;
}

bool UDBDAudioDirector::ShouldCreateSubsystem(UObject* Outer) const
{
	const UWorld* W = Cast<UWorld>(Outer);
	return W && W->IsGameWorld();
}

TStatId UDBDAudioDirector::GetStatId() const
{
	RETURN_QUICK_DECLARE_CYCLE_STAT(UDBDAudioDirector, STATGROUP_Tickables);
}

void UDBDAudioDirector::OnWorldBeginPlay(UWorld& InWorld)
{
	Super::OnWorldBeginPlay(InWorld);

	const FString Map = InWorld.GetMapName();
	const TCHAR* BedCue = nullptr;
	float Level = 0.35f;
	if (Map.Contains(TEXT("AshenRise")))         { BedCue = TEXT("Amb_Ash"); }
	else if (Map.Contains(TEXT("Veilwood")))     { BedCue = TEXT("Amb_Veil"); }
	else if (Map.Contains(TEXT("Cathedral")))    { BedCue = TEXT("Amb_Cath"); Level = 0.30f; }
	else if (Map.Contains(TEXT("BreakingDawn"))) { BedCue = TEXT("Amb_Dawn"); }
	else if (Map.Contains(TEXT("MainMenu")))     { BedCue = TEXT("Amb_Menu"); Level = 0.40f; }
	BedLevel = Level;
	if (BedCue)
	{
		Bed = DBDAudio::StartLoop(&InWorld, BedCue, BedLevel);
	}
	if (!Map.Contains(TEXT("MainMenu")))
	{
		Shimmer = DBDAudio::StartLoop(&InWorld, TEXT("Light_Shimmer"), 0.0f);
	}
}

void UDBDAudioDirector::SetFightMusic(bool bOn)
{
	if (bOn && !Fight)
	{
		Fight = DBDAudio::StartLoop(this, TEXT("Mus_Soren"), 0.0f);
	}
	bFight = bOn;
}

void UDBDAudioDirector::SetDuck(float Amount)
{
	DuckTarget = FMath::Clamp(Amount, 0.0f, 1.0f);
}

void UDBDAudioDirector::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	Duck = FMath::FInterpTo(Duck, DuckTarget, DeltaTime, 1.5f);
	const float Master = DBDAudio::MasterVolume();
	const float Open = 1.0f - 0.85f * Duck;

	if (Bed)
	{
		// the bed steps back while Soren's fight music is up
		const float Under = bFight ? 0.35f : 1.0f;
		Bed->SetVolumeMultiplier(BedLevel * Open * Under * Master);
	}
	if (Shimmer)
	{
		float Target = 0.0f;
		if (const AAurenCharacter* Auren = Cast<AAurenCharacter>(UGameplayStatics::GetPlayerPawn(this, 0)))
		{
			if (Auren->DawnLight) Target = 0.30f * FMath::Clamp(Auren->DawnLight->GetLightNormalized(), 0.0f, 1.0f);
		}
		ShimmerLevel = FMath::FInterpTo(ShimmerLevel, Target, DeltaTime, 1.0f);
		Shimmer->SetVolumeMultiplier(ShimmerLevel * Open * Master);
	}
	if (Fight)
	{
		FightLevel = FMath::FInterpTo(FightLevel, bFight ? 0.55f : 0.0f, DeltaTime, bFight ? 0.8f : 0.5f);
		Fight->SetVolumeMultiplier(FightLevel * Master);
		if (!bFight && FightLevel < 0.01f)
		{
			Fight->Stop();
			Fight = nullptr;
		}
	}
}
