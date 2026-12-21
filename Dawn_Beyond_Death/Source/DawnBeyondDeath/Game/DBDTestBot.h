#pragma once

#include "CoreMinimal.h"

class AAurenCharacter;

/**
 * FDBDTestBot
 * A scripted player for the test harness (bot=<seconds>, botduel=<seconds>). It Pulses whatever comes near and Beams
 * Corrupts; in a duel it keeps 7-10 m from Soren, Light Steps away when he closes in, and falls back to a lit pillar
 * when its Light runs low. In phase 3 it holds a pillar, steps out of his Wrath ring, and relights the pillar he puts out
 * when it has the Light to. It logs a line every 5 s and a summary at the end.
 * Not part of the game: only UDBDTestHarness creates one.
 */
struct FDBDTestBot
{
	void Start(AAurenCharacter* Auren, float Now, float Seconds, bool bDuel);

	/** Drives Auren for one frame; logs the summary and stops when its time is up. */
	void Tick(AAurenCharacter* Auren, float Now, float DeltaTime);

	bool IsRunning() const { return Until >= 0.0f; }

private:
	float Until = -1.0f;
	bool bDuel = false;
	bool bRecharging = false;
	float StepCooldown = 0.0f;
	float StartTime = 0.0f;
	float NextLog = 0.0f;
	float LightStart = 0.0f;
	float MinLight = 1e9f;
	int32 Deaths0 = 0;
	int32 Pulses = 0;
	int32 Kills = 0;
	int32 EnemiesSeen = 0;
	int32 Relights = 0;        // dark pillars it lit again in the duel...
	int32 RelightTries = 0;    // ...of the ones it turned the Beam on
	TWeakObjectPtr<class ADBDArenaPillar> RelightTarget;
	TSet<TWeakObjectPtr<AActor>> Seen;
	TSet<TWeakObjectPtr<AActor>> Dead;

	void Duel(AAurenCharacter* Auren, class ASorenCharacter* Soren, class ADBDCharacterBase* Nearest, float NearestD);
	void Defend(AAurenCharacter* Auren, class ADBDCharacterBase* Nearest, float NearestD, class ACorruptCharacter* NearCorrupt, float NearCorruptD);
	void Finish(AAurenCharacter* Auren, float Now);
};
