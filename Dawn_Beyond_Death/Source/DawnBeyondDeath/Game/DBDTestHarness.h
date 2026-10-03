#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "DBDTestHarness.generated.h"

class AAurenCharacter;

/**
 * UDBDTestHarness
 * A scripted-run driver for automated screenshots and smoke tests. Inactive unless the command line has -DBDTest=...
 *
 *   UnrealEditor.exe Project.uproject /Game/Maps/... -game -DBDTest="2:shot=a;3:move=1,0,2;6:pulse;7:shot=b;9:quit"
 *
 * Grammar: "<seconds>:<verb>[=<args>]" separated by ';'. Times are seconds since the player pawn first exists.
 *   shot=<name>            screenshot to Saved/Screenshots/DBD_<name>.png
 *   quit                   exit
 *   look=<yaw>,<pitch>[,<armLength>]   aim the camera (orbits Auren)
 *   move=<fwd>,<right>,<seconds>       walk in camera space
 *   sprint=<0|1>  pulse  beam=<0|1>  jump  hit=<amount>  kneel  stand
 *   speed=<cm/s>           clamp Auren's max walk speed (animation tests)
 *   spawn=<Lurker|Corrupt|KneelCorrupt|Soren>@<distance>[,<sideOffset>]   the spawned actor becomes "e"
 *   e=attack|hit|kill|purify|strike|wrath|finish|kneel|watch|idle
 *   tp=<x>,<y>[,<yaw>]     teleport Auren (metres) onto the region ground
 *   cam=<x>,<y>,<z>,<yaw>,<pitch>[,<fov>]   free debug camera (metres; z absolute); cam=off returns to Auren
 *   log=<label>            print position, speed, loaded chunk count, fps since the previous log
 *   exec=<console command>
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
	struct FMove
	{
		FVector2D Axis = FVector2D::ZeroVector;
		float Remaining = 0.0f;
	};

	TArray<FStep> Steps;
	TArray<FMove> Moves;
	bool bParsed = false;
	float Clock = -1.0f;
	TWeakObjectPtr<AActor> Spawned;
	TWeakObjectPtr<AActor> DebugCam;
	double LastLogTime = 0.0;
	uint64 LastLogFrame = 0;

	// bot=<seconds>: a scripted defender (stands still, Pulses what is near, Beams Corrupts) and a tally of the fight.
	float BotUntil = -1.0f;
	/** botduel: the defender also fights Soren (keeps 3-5 m from him, Pulses, Light Steps away when he closes in). */
	bool bBotDuel = false;
	float BotStepCooldown = 0.0f;
	bool bBotRecharging = false;
	float BotStart = 0.0f;
	float BotNextLog = 0.0f;
	float BotMinHealth = 1e9f;
	float BotMinLight = 1e9f;
	float BotLightStart = 0.0f;
	float BotHealthStart = 0.0f;
	float BotDamageTaken = 0.0f;
	float BotLastHealth = 0.0f;
	int32 BotDeaths0 = 0;
	int32 BotPulses = 0;
	int32 BotKills = 0;
	int32 BotEnemiesSeen = 0;
	TSet<TWeakObjectPtr<AActor>> BotSeen;
	TSet<TWeakObjectPtr<AActor>> BotDead;
	void BotTick(AAurenCharacter* Auren, float DeltaTime);
	void BotFinish(AAurenCharacter* Auren);

	void Parse();
	void Run(const FStep& Step);
	AAurenCharacter* GetAuren() const;
	void Spawn(const FString& Args);
	void Enemy(const FString& Verb);
};
