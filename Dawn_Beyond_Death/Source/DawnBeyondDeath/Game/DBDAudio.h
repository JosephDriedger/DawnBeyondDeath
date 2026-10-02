#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "DBDAudio.generated.h"

class UAudioComponent;
class USoundBase;

/**
 * Sound for the whole game (AUDIO.md). Every cue is a synthesised asset under /Game/Audio/ (Tools/audio) looked up by
 * name, so a missing asset only logs and is skipped. Headless runs use -nosound; each cue logs "Audio: <cue>".
 */
namespace DBDAudio
{
	/** A 2D cue (UI, Auren, abilities). Volume is multiplied by the master volume setting. */
	DAWNBEYONDDEATH_API void Play(const UObject* WorldContext, const TCHAR* Cue, float Volume = 1.0f, float Pitch = 1.0f);

	/** A cue in the world: quieter with distance (6 m at full volume, gone by about 36 m). */
	DAWNBEYONDDEATH_API void PlayAt(const UObject* WorldContext, const TCHAR* Cue, const FVector& Location, float Volume = 1.0f, float Pitch = 1.0f);

	/** A looping cue the caller owns (fade it, stop it). Null if the asset is missing. */
	DAWNBEYONDDEATH_API UAudioComponent* StartLoop(const UObject* WorldContext, const TCHAR* Cue, float Volume);

	/** A menu sound from Slate code that has no world pointer (uses the running game world). */
	DAWNBEYONDDEATH_API void PlayUi(const TCHAR* Cue);

	/** 0..1 from the settings menu. */
	DAWNBEYONDDEATH_API float MasterVolume();
}

/**
 * UDBDAudioDirector
 * The ambience of a world: the region's bed, the Light shimmer that follows Auren's Light, the Soren fight loop, and
 * ducking while a cutscene or memory plays.
 */
UCLASS()
class DAWNBEYONDDEATH_API UDBDAudioDirector : public UTickableWorldSubsystem
{
	GENERATED_BODY()

public:
	static UDBDAudioDirector* Get(const UObject* WorldContext);

	/** The Soren fight loop fades in and out. */
	void SetFightMusic(bool bOn);
	/** 0 = full ambience, 1 = nearly silent (a cutscene or the end card). */
	void SetDuck(float Amount);

	virtual void OnWorldBeginPlay(UWorld& InWorld) override;
	virtual void Tick(float DeltaTime) override;
	virtual TStatId GetStatId() const override;
	virtual bool ShouldCreateSubsystem(UObject* Outer) const override;

private:
	UPROPERTY(Transient) TObjectPtr<UAudioComponent> Bed;
	UPROPERTY(Transient) TObjectPtr<UAudioComponent> Shimmer;
	UPROPERTY(Transient) TObjectPtr<UAudioComponent> Fight;

	float BedLevel = 0.35f;
	float ShimmerLevel = 0.0f;
	float DuckTarget = 0.0f;
	float Duck = 0.0f;
	bool bFight = false;
	float FightLevel = 0.0f;
};
