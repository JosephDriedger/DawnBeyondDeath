#pragma once

#include "Game/DBDKeepsakeTypes.h"

#include "CoreMinimal.h"
#include "Abilities/DBDAbilityTypes.h"
#include "Actors/GraceEventActor.h"
#include "World/DBDMeshBuilder.h"
#include "DBDRegionDef.generated.h"

/** The four regions (matches WORLDS.md). */
UENUM(BlueprintType)
enum class EDBDRegion : uint8
{
	AshenRise,
	Veilwood,
	Cathedral,
	BreakingDawn,
};

namespace DBDWorld
{
	/** Chunk edge length (cm): 128 m. */
	constexpr float ChunkSize = 12800.0f;
	/** Terrain resolution: cells per chunk edge (4 m cells). */
	constexpr int32 ChunkRes = 32;
	FORCEINLINE float M(float Metres) { return Metres * 100.0f; }
	FORCEINLINE FVector2D M2(float X, float Y) { return FVector2D(X * 100.0f, Y * 100.0f); }
}

/** A permanent grace: recharges Light, holy ground, resurrection anchor. Positions in centimetres (XY). */
struct FDBDShrineSpawn
{
	FName Id;
	FVector2D Pos;
};

/** A nest of Lurkers: a small pack that patrols its surroundings. */
struct FDBDNestSpawn
{
	FVector2D Pos;
	int32 Count = 3;
};

/** An authored Corrupt scene. */
struct FDBDCorruptSpawn
{
	FName Scene;
	FVector2D Pos;
	float Yaw = 0.0f;
	bool bKneeling = true;
};

/** Where the region ends and the next level begins. */
struct FDBDGateSpawn
{
	FVector2D Pos;
	float Yaw = 0.0f;
	FName NextLevel;
	float Radius = 900.0f;
	/** The gate stays shut (and its pillar of light dark) until this story beat has fired. None = always open. */
	FName RequiresBeat;
	/** What Auren is told at a shut gate: where to go first. */
	FText ShutTitle;
	FText ShutHint;
};

/** Stones sealing an arch on the way, that open on their own (ADBDSealedPassage). Pos is the ground at the arch's centre. */
struct FDBDSealSpawn
{
	FVector2D Pos;
	float Yaw = 0.0f;
	/** Half size of the stones (cm): across the arch, through it, up. */
	FVector Extent = FVector(760.0f, 180.0f, 560.0f);
	/** Recorded when it opens. */
	FName OpenedBeat;
	/** Auren this close (cm) opens it. */
	float OpenRadius = 2500.0f;
};

/** A silent two-figure memory vignette (STORY.md Scene 8 / Scene 13). See ADBDMemoryEchoScene. */
struct FDBDMemoryEchoSceneSpawn
{
	FName BeatId;
	FVector2D TriggerPos;
	float TriggerRadius = 800.0f;
	FVector2D StartPos;
	FVector2D EndPos;
	float SorenSideOffset = 120.0f;
	float WalkSeconds = 6.0f;
	float LingerSeconds = 1.5f;
};

/** Where an ambient Soren line (DIALOGUE.md) fires as Auren walks through. See ADBDDialogueTrigger. */
struct FDBDDialogueTriggerSpawn
{
	FName LineId;
	FVector2D Pos;
	float Radius = 500.0f;
	bool bRearmOnExit = false;
	/** Silent until this story beat has fired (a line that only makes sense afterwards). */
	FName RequiresBeat;
};

/** A "Soren appears" cinematic (STORY.md Scene 3/9-style). See ADBDSorenAppearScene. */
struct FDBDSorenSceneSpawn
{
	FName BeatId;
	/** Where the trigger volume sits - the point Auren crosses to sight him. */
	FVector2D TriggerPos;
	float TriggerRadius = 1500.0f;
	/** Where Soren actually stands - not necessarily the trigger position. */
	FVector2D SorenPos;
	float SorenYaw = 0.0f;
	float StandSeconds = 1.5f;
	float HoldSeconds = 4.0f;
	float WalkAwayDistance = 1200.0f;
	/** If set, Soren speaks this UDBDDialogueSubsystem line partway through the hold. NAME_None = silent. */
	FName LineId = NAME_None;
	/** Further lines spoken one after another (LineId, then each of these) - STORY.md Scene 14's four-line revelation. */
	TArray<FName> ExtraLineIds;
	/** Seconds between each line in LineId + ExtraLineIds. HoldSeconds must cover the full sequence. */
	float LineIntervalSeconds = 4.5f;
	/** STORY.md Scene 18: Soren stays and ASorenCharacter::BeginBossFight() fires instead of him walking off. */
	bool bBeginBossFightAfterLines = false;
};

/** A short silent memory of Soren and Auren the player can walk into (SOREN.md). See ADBDMemoryVignette. */
struct FDBDMemoryVignetteSpawn
{
	FName BeatId;
	/** Which script in DBDMemories::Build. */
	FName MemoryId;
	FVector2D Pos;
	float TriggerRadius = 1200.0f;
	/** Which way the figures face, degrees. */
	float Yaw = 0.0f;
	/** Where the figures stand relative to Pos (cm). */
	FVector2D StageOffset = FVector2D::ZeroVector;
};

/** A shore where Auren's Echoes walk, one for each of his falls (WORLDS.md 4.3, Memory Lake). See ADBDEchoShore. */
struct FDBDEchoShoreSpawn
{
	/** The line they walk, start to end (cm, XY). It is loaded with the chunk its middle point is in. */
	TArray<FVector2D> Path;
};

/** The vigil-lantern as a thing in the world (SOREN.md section 1). See ADBDKeepsakeLantern. */
struct FDBDKeepsakeLanternSpawn
{
	FVector2D Pos;
	bool bLit = false;
	float Yaw = 0.0f;
	EDBDKeepsake Kind = EDBDKeepsake::Lantern;
};

/** A quiet, unearned Light restore (STORY.md's Grace events). See ADBDLightGraceEvent. */
struct FDBDGraceSpawn
{
	FName Id;
	FVector2D Pos;
	EGraceTriggerCondition Condition = EGraceTriggerCondition::DeathCountThreshold;
	float Threshold = 1.0f;
	float LightRestore = 0.25f;
	/** If set, fires this UDBDDialogueSubsystem line alongside the restore. NAME_None = silent. */
	FName LineId = NAME_None;
	/** Ability this Grace gives Auren (FINALE.md §2). None = Light only. */
	EDBDAbility GrantsAbility = EDBDAbility::None;
};

/** A placed Corrupt rises and steps into a Lurker pack blocking the path (STORY.md Scene 10 / WORLDS.md "Grace 3"). See ADBDCorruptGraceScene. */
struct FDBDCorruptGraceSceneSpawn
{
	FName BeatId;
	/** Where Auren crosses to trigger the scene. */
	FVector2D TriggerPos;
	float TriggerRadius = 700.0f;
	/** Search radius (from TriggerPos) for the region's already-placed Corrupt this scene moves. */
	float CorruptSearchRadius = 800.0f;
	/** Where the Corrupt steps to, blocking the Lurkers' path to Auren. */
	FVector2D StepToPos;
	/** Lurkers within this radius of StepToPos are frozen when the scene fires - the path clears. */
	float FreezeLurkerRadius = 900.0f;
	float HoldSeconds = 4.0f;
	/** Ability this Grace gives Auren (FINALE.md §2). */
	EDBDAbility GrantsAbility = EDBDAbility::None;
};

/**
 * A step of the way through a region: the objective in the HUD's top-right corner and the waymarker that leads to it
 * (DBDObjectives). A region's list is in story order; the current one is the first not yet done. One is done when its
 * DoneBeat has fired, or the DoneBeat of any later one has (a step taken out of order does not hold the list back). The
 * last usually has none: it stands until Auren leaves the region.
 */
struct FDBDObjectiveSpawn
{
	FText Title;
	/** A short line under the title: which way, or what to look for. */
	FText Detail;
	/** Where the waymarker leads (cm, XY). It is reached along Route: the marker walks the road ahead of Auren toward it. */
	FVector2D Target;
	FName DoneBeat;
	/**
	 * A step the story wants seen but that must never hold Auren back (a memory on the road): once he is this far (cm)
	 * further along the Route than its Target, it counts as done, so the marker never points back at what he walked past.
	 * 0 = only its beat (or a later one's) ends it.
	 */
	float PassBy = 0.0f;
};

/** One wave of an ambush: what claws up out of the ground at once. */
struct FDBDAmbushWave
{
	int32 Lurkers = 0;
	int32 Spitters = 0;
	int32 Corrupts = 0;
};

/**
 * A place on the road where the dark rises to stop Auren (AMBUSHES.md; ADBDAmbush): a ring of thorns closes round him and
 * the waves rise one after another; when the last is gone the ring sinks and the road goes on. Pos is on the road.
 */
struct FDBDAmbushSpawn
{
	FName Id;
	/** Where it is, for the objective line while it lasts ("The Ash Steps"). */
	FText Name;
	FVector2D Pos;
	TArray<FDBDAmbushWave> Waves;
	/** The ring's radius (cm). */
	float Radius = 1100.0f;
};

/** Everything the region actor needs to dress the sky, fog and light of a region. */
struct FDBDAtmosphere
{
	FLinearColor SkyZenith = FLinearColor(0.004f, 0.004f, 0.008f);
	FLinearColor SkyHorizon = FLinearColor(0.02f, 0.018f, 0.025f);
	FLinearColor SkyGround = FLinearColor(0.004f, 0.004f, 0.006f);
	FLinearColor GlowColor = FLinearColor(1.0f, 0.3f, 0.08f);
	FVector GlowDirection = FVector(0, 1, 0.05f);
	float GlowPower = 3.0f;
	float GlowStrength = 2.0f;

	FLinearColor FogColor = FLinearColor(0.06f, 0.055f, 0.07f);
	float FogDensity = 0.004f;           // per cm * 0.01
	float FogHeightFalloff = 0.008f;
	float FogStartDistance = 500.0f;
	float FogMaxOpacity = 0.98f;
	float FogFalloffDistance = 0.0f;

	FLinearColor SunColor = FLinearColor(0.55f, 0.65f, 1.0f);
	float SunIntensity = 0.6f;
	FRotator SunRotation = FRotator(-40.0f, 30.0f, 0.0f);
	FLinearColor SkyLightColor = FLinearColor(0.2f, 0.22f, 0.32f);
	float SkyLightIntensity = 0.4f;

	/** A second, shadowless directional light: stands in for the indirect light procedural meshes do not get from Lumen */
	FLinearColor FillColor = FLinearColor(0.9f, 0.5f, 0.3f);
	float FillIntensity = 1.2f;
	FRotator FillRotation = FRotator(-12.0f, 270.0f, 0.0f);

	float ExposureBias = 0.0f;
	/** Ambient particles around the player: colour, count, radius (cm), fall speed (cm/s, negative = rise) */
	FLinearColor ParticleColor = FLinearColor(0.7f, 0.65f, 0.6f);
	int32 ParticleCount = 600;
	float ParticleRadius = 2400.0f;
	float ParticleFall = 90.0f;
	float ParticleSize = 3.0f;
};

/**
 * FDBDRegionDef
 * A complete, immutable description of one region: its height field, ground colouring, per-chunk geometry,
 * landmarks and encounter lists.  Instances are shared with worker threads, so every const method must be pure.
 * Authoring is in metres (see DBDWorld::M); the engine-facing values are centimetres.
 */
class FDBDRegionDef
{
public:
	virtual ~FDBDRegionDef() = default;

	FName Id;
	/** What the player is told the place is called (the title on arrival). */
	FText DisplayName;
	int32 Seed = 1;
	/** Half extents of the playable footprint (cm). */
	FVector2D HalfExtent = FVector2D(160000.0f, 160000.0f);
	/** Where Auren begins (cm, XY). Z is looked up from Height(). */
	FVector2D PlayerStart = FVector2D::ZeroVector;
	float PlayerStartYaw = 0.0f;
	FName ThisLevel;

	TArray<FDBDShrineSpawn> Shrines;
	TArray<FDBDNestSpawn> Nests;
	TArray<FDBDCorruptSpawn> Corrupts;
	TArray<FDBDGateSpawn> Gates;
	TArray<FDBDSealSpawn> Seals;
	TArray<FDBDDialogueTriggerSpawn> DialogueTriggers;
	TArray<FDBDSorenSceneSpawn> SorenScenes;
	TArray<FDBDGraceSpawn> GraceEvents;
	TArray<FDBDCorruptGraceSceneSpawn> CorruptGraceScenes;
	TArray<FDBDMemoryEchoSceneSpawn> MemoryEchoScenes;
	TArray<FDBDMemoryVignetteSpawn> MemoryVignettes;
	TArray<FDBDEchoShoreSpawn> EchoShores;
	TArray<FDBDKeepsakeLanternSpawn> KeepsakeLanterns;

	/** The way a player is meant to go, start to gate (cm, XY): the road or the processional line, and the turns off it
	 *  the story needs (where an ability is given). Wayfinding is built along it, and the test walker follows it. */
	TArray<FVector2D> Route;

	/** What the player is asked to do here, in order (the HUD's objective and waymarker). */
	TArray<FDBDObjectiveSpawn> Objectives;

	/** Where the dark rises on the road (AMBUSHES.md). */
	TArray<FDBDAmbushSpawn> Ambushes;

	/** The world still coming down around Auren - falling debris, distant collapses (ADBDCatastrophe, WASTELAND.md §4). */
	bool bCatastrophe = false;

	/** Light pacing (fraction of full Light per second): open ground and dark zones. WORLDS.md §0.6 */
	float AmbientDrain = 0.0012f;
	float DarknessDrain = 0.003f;

	/** Ground height (cm) at (X, Y) in cm. */
	virtual float Height(float X, float Y) const = 0;

	/** Vertex colour of the terrain: R rock, G road/paving, B ember/moss/wet. */
	virtual FColor TerrainColour(float X, float Y, float Z, const FVector& Normal) const;

	/** Structures and scatter for the chunk covering Bounds (already set as the builder's clip). */
	virtual void BuildChunk(const FIntPoint& Coord, const FBox2D& Bounds, FDBDMeshBuilder& Builder) const = 0;

	/** Geometry that is always loaded (beacons visible from anywhere in the region). */
	virtual void BuildBeacon(FDBDMeshBuilder& Builder) const {}

	virtual FDBDAtmosphere Atmosphere() const { return FDBDAtmosphere(); }

	/** Asset paths for the material slots (index = DBDSection). Null entries use the engine default. */
	virtual void MaterialPaths(TArray<FString>& Out) const;

	/** Height of the low-detail horizon mesh under the streamed chunks (cm below the detail terrain). */
	float FarTerrainDrop = 350.0f;

	// helpers -----------------------------------------------------------------
	FVector GroundAt(float X, float Y, float Lift = 0.0f) const { return FVector(X, Y, Height(X, Y) + Lift); }
	bool InRegion(float X, float Y) const { return FMath::Abs(X) <= HalfExtent.X && FMath::Abs(Y) <= HalfExtent.Y; }

	/**
	 * True if (X, Y) (cm) is within Clear (cm) of anything authored - the start, a shrine, nest, Corrupt, gate, memory,
	 * keepsake, Soren scene or Grace event. Generated clutter (the wasteland's ruins) keeps off these, so nothing authored is
	 * buried and no Lurker spawns inside a wall.
	 */
	bool NearAuthored(float X, float Y, float Clear) const
	{
		const FVector2D P(X, Y);
		const float C2 = Clear * Clear;
		auto Near = [&](const FVector2D& Q) { return FVector2D::DistSquared(P, Q) < C2; };
		if (Near(PlayerStart)) return true;
		for (const FDBDShrineSpawn& S : Shrines) if (Near(S.Pos)) return true;
		for (const FDBDNestSpawn& S : Nests) if (Near(S.Pos)) return true;
		for (const FDBDCorruptSpawn& S : Corrupts) if (Near(S.Pos)) return true;
		for (const FDBDGateSpawn& S : Gates) if (Near(S.Pos)) return true;
		for (const FDBDSealSpawn& S : Seals) if (Near(S.Pos)) return true;
		for (const FDBDAmbushSpawn& S : Ambushes) if (Near(S.Pos)) return true;
		for (const FDBDMemoryVignetteSpawn& S : MemoryVignettes) if (Near(S.Pos)) return true;
		for (const FDBDKeepsakeLanternSpawn& S : KeepsakeLanterns) if (Near(S.Pos)) return true;
		for (const FDBDSorenSceneSpawn& S : SorenScenes) if (Near(S.TriggerPos) || Near(S.SorenPos)) return true;
		for (const FDBDGraceSpawn& S : GraceEvents) if (Near(S.Pos)) return true;
		for (const FDBDMemoryEchoSceneSpawn& S : MemoryEchoScenes) if (Near(S.TriggerPos)) return true;
		for (const FDBDCorruptGraceSceneSpawn& S : CorruptGraceScenes) if (Near(S.TriggerPos) || Near(S.StepToPos)) return true;
		return false;
	}
};

/** Factory. */
TSharedRef<FDBDRegionDef> DBDCreateRegion(EDBDRegion Region);
