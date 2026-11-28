#pragma once

#include "CoreMinimal.h"
#include "InputCoreTypes.h"

class AAurenCharacter;
class ADBDCharacterBase;

/**
 * FDBDTestWalker
 * A scripted player that walks a region's Route (FDBDRegionDef::Route) start to gate with the keys a player would use:
 * W held, the camera turned toward where it is going, Pulse (left mouse) at anything that comes close, the Beam (right
 * mouse, held) on a Corrupt beside the way, E whenever a prompt appears, a rest at every shrine it passes. It waits while
 * a scene has the controls, and reports where it got stuck, where it could not get past at all, deaths and the time
 * each region took. Through a gate the next region's script starts it again (walk / playthrough verbs).
 * Not part of the game: only UDBDTestHarness creates one.
 */
struct FDBDTestWalker
{
	/** bCareful: a player who knows what shrines are for - turns off the way to any within 60 m, and to one within 300 m when Light runs low. Otherwise it rests only at shrines it walks past. */
	void Start(AAurenCharacter* Auren, const TArray<FVector2D>& InRoute, float Now, bool bInCareful);
	void Stop(AAurenCharacter* Auren, const TCHAR* Why);
	void Tick(AAurenCharacter* Auren, float Now, float DeltaTime);

	bool IsRunning() const { return bRunning; }
	/** True once, when the route ended somewhere with no gate to walk into (the Breaking Dawn: the fight is next). */
	bool ConsumeArrivedWithoutGate() { const bool b = bArrivedWithoutGate; bArrivedWithoutGate = false; return b; }

private:
	TArray<FVector2D> Route;
	int32 Next = 0;
	bool bRunning = false;
	bool bArrivedWithoutGate = false;
	bool bCareful = false;
	float Resting = 0.0f;                   // seconds spent kneeling at shrines while Light came back
	float RestUntil = -1.0f;
	bool bRelocate = false;

	float StartTime = 0.0f;
	float NextLog = 0.0f;
	double LastLogWall = 0.0;
	uint64 LastLogFrame = 0;
	float ArrivedAt = -1.0f;

	// progress and getting unstuck
	FVector LastCheckPos = FVector::ZeroVector;
	float NextCheck = 0.0f;
	float StuckOnThisWaypoint = 0.0f;
	float UnstickUntil = -1.0f;
	float UnstickSide = 1.0f;
	int32 BlockedInARow = 0;

	// what it did
	float Walked = 0.0f;
	FVector LastPos = FVector::ZeroVector;
	float WaitedForScenes = 0.0f;
	int32 StuckCount = 0;
	int32 BlockedCount = 0;
	int32 Deaths0 = 0;
	int32 LastDeaths = 0;
	int32 Pulses = 0;
	int32 Rests = 0;
	int32 Prompts = 0;
	int32 Purified = 0;
	float AmbushSince = -1.0f;              // in an ambush since (or -1)
	float FightTime = 0.0f;
	int32 AmbushCount = 0;

	// the keys it is holding
	bool bWHeld = false;
	bool bBeamHeld = false;
	float NextWRefresh = 0.0f;
	TArray<FKey> ReleaseNextFrame;

	float NextPulse = 0.0f;
	float NextDiag = 0.0f;
	TWeakObjectPtr<AActor> Shrine;          // the one it is walking up to
	float ShrineSince = 0.0f;
	float ShrineChosen = 0.0f;
	bool bShrineStraight = false;          // within 25 m of it: straight at it, and stay so
	TWeakObjectPtr<ADBDCharacterBase> BeamTarget;
	float BeamUntil = 0.0f;
	TSet<TWeakObjectPtr<AActor>> Used;      // prompts answered and shrines rested at
	TSet<TWeakObjectPtr<AActor>> Beamed;    // Corrupts it has tried to purify

	void Press(const FKey& Key);
	void Hold(const FKey& Key, bool bDown);
	/** Can Auren walk Dir from his feet: nothing in the way at shin and chest height, and ground (not a drop) ahead? */
	static bool IsClear(const AAurenCharacter* Auren, const FVector& Dir);
	void TurnTo(AAurenCharacter* Auren, const FVector& Dir, float DeltaTime);
	void Summary(AAurenCharacter* Auren, const TCHAR* How);
};
