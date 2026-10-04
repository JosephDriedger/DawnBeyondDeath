#pragma once

#include "CoreMinimal.h"
#include "InputCoreTypes.h"
#include "Game/DBDTestBot.h"
#include "Game/DBDTestWalker.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Subsystems/WorldSubsystem.h"
#include "DBDTestHarness.generated.h"

class AAurenCharacter;

/**
 * UDBDTestRun
 * What a scripted run remembers across level loads (the harness itself starts over in every level): whether this is a
 * playthrough, and how many regions it has been through - so the main menu after the ending ends the run instead of
 * starting a new game. Exists only with -DBDTest=.
 */
UCLASS()
class DAWNBEYONDDEATH_API UDBDTestRun : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual bool ShouldCreateSubsystem(UObject* Outer) const override;

	bool bPlaythrough = false;
	int32 RegionsWalked = 0;
	double StartSeconds = 0.0;
};

/**
 * UDBDTestHarness
 * A scripted-run driver for automated screenshots and smoke tests. Inactive unless the command line has -DBDTest=...
 *
 *   UnrealEditor.exe Project.uproject /Game/Maps/... -game -DBDTest="2:shot=a;3:move=1,0,2;6:pulse;7:shot=b;9:quit"
 *
 * Grammar: "<seconds>:<verb>[=<args>]" separated by ';'. Times are seconds since the player pawn first exists.
 * The script restarts on every level load. The verbs, with their usage, are the table in DBDTestHarness.cpp;
 * "0:help" prints them. A new verb is one entry in that table.
 */
UCLASS()
class DAWNBEYONDDEATH_API UDBDTestHarness : public UTickableWorldSubsystem
{
	GENERATED_BODY()

public:
	virtual bool ShouldCreateSubsystem(UObject* Outer) const override;
	virtual void Tick(float DeltaTime) override;
	virtual TStatId GetStatId() const override { return TStatId(); }
	virtual bool IsTickableWhenPaused() const override { return true; }

private:
	struct FStep
	{
		float Time = 0.0f;
		FString Verb;
		FString Args;
		bool bDone = false;
	};
	struct FHeldKey
	{
		FKey Key;
		float Remaining = 0.0f;
	};
	TArray<FHeldKey> HeldKeys;
	FVector2D MouseDelta = FVector2D::ZeroVector;
	int32 MouseFrames = 0;
	FKey AxisKey;
	float AxisValue = 0.0f;
	float AxisRemaining = 0.0f;

	struct FMove
	{
		FVector2D Axis = FVector2D::ZeroVector;
		float Remaining = 0.0f;
	};

	/** One script verb. Run gets Auren, or null on a map without him (only verbs with bNeedsAuren = false run there). */
	struct FVerb
	{
		const TCHAR* Name;
		bool bNeedsAuren;
		const TCHAR* Usage;
		void (*Run)(UDBDTestHarness& H, const FStep& Step, AAurenCharacter* Auren);
	};
	static TConstArrayView<FVerb> Verbs();

	TArray<FStep> Steps;
	TArray<FMove> Moves;
	bool bParsed = false;
	float Clock = -1.0f;
	TWeakObjectPtr<AActor> Spawned;
	TWeakObjectPtr<AActor> DebugCam;
	double LastLogTime = 0.0;
	uint64 LastLogFrame = 0;
	FDBDTestBot Bot;
	FDBDTestWalker Walker;
	/** playthrough: the walk ended where the fight is, so the bot is fighting it. */
	bool bPlaythroughFight = false;
	float QuitAt = -1.0f;

	void StartWalk(AAurenCharacter* Auren, const FString& Args);
	/** The main menu again after a playthrough: the run is over. */
	void FinishPlaythrough();

	void Parse();
	void Run(const FStep& Step);
	AAurenCharacter* GetAuren() const;

	// The larger verbs.
	void LogBoss(const FString& Tag, AAurenCharacter* Auren);
	void LogAct(const FString& Tag, AAurenCharacter* Auren);
	void PlayMemory(const FString& MemoryId, AAurenCharacter* Auren);
	void FrameCutsceneFigures(float BehindCm, AAurenCharacter* Auren);
	void FreeCamera(const FString& Args, bool bAboveGround, AAurenCharacter* Auren);
	void LogState(const FString& Tag, AAurenCharacter* Auren);
	void Spawn(const FString& Args);
	void Enemy(const FString& Verb);

	/** Moves the debug camera (spawning it the first time) and views through it. */
	void ViewFrom(const FVector& Location, const FRotator& Rotation, float Fov);
	/** Height of the region's ground at (X, Y) in cm, streaming it in first if bEnsure. 0 without a region. */
	float GroundAt(float X, float Y, bool bEnsure = false) const;
};
