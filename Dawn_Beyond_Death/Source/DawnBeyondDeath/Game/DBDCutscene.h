#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameFramework/Character.h"
#include "DBDCutscene.generated.h"

class ACameraActor;
class UDBDAnimInstance;
class UMaterialInstanceDynamic;
class UMaterialInterface;
class UPointLightComponent;
class UStaticMeshComponent;

/*
 * Cutscenes (FINALE.md §7, "a small sequence player") - authored in C++ data like the region defs.
 *
 * A cutscene is a list of acts. Each act has its own stage (an origin and a yaw: every position in the
 * act is in that stage's space, X forward), its figures and set dressing, a run of camera shots that
 * play back to back, and timed actions and Soren lines. Acts fade in and out of a colour, so a memory
 * can open out of white light and the endings can close on it.
 */

enum class EDBDCutFigure : uint8 { Auren, Soren, Corrupt, Lurker };

/** A figure: spawned for the act (memories), or an actor already in the world (the endings). */
struct FDBDCutFigureDef
{
	EDBDCutFigure Who = EDBDCutFigure::Auren;
	/** Use this actor instead of spawning one. It is placed at Location when the act opens. */
	TWeakObjectPtr<ACharacter> Existing;
	/** Translucent, like the Echoes (memories). */
	bool bGhost = true;
	FVector Location = FVector::ZeroVector;
	float Yaw = 0.0f;
	/** The idle loop (Soren: "Watch" = arms folded). None keeps the default. */
	FName Idle = NAME_None;
	/** A clip playing as the act opens (e.g. "KneelLoop"). */
	FName StartClip = NAME_None;
	/** Light on the figure (an overlay); alpha is the strength. Transparent = none. */
	FLinearColor Glow = FLinearColor::Transparent;
	bool bHidden = false;
	/** Soren as he was: the gold of the restoration over the ghost, before the dark (SOREN.md). */
	bool bYoung = false;
};

enum class EDBDCutShape : uint8 { Box, Sphere, Cylinder };

/** Set dressing: stone that can be stood on, or something that glows. */
struct FDBDCutPropDef
{
	EDBDCutShape Shape = EDBDCutShape::Box;
	FVector Location = FVector::ZeroVector;
	FRotator Rotation = FRotator::ZeroRotator;
	/** Full size in cm. */
	FVector Size = FVector(100.0f);
	bool bGlow = false;
	FLinearColor Color = FLinearColor::White;
	float Strength = 1.0f;
	/** > 0 adds a point light (lumens). */
	float Light = 0.0f;
	float LightRadius = 1500.0f;
	/** Held by a figure (e.g. the lantern), at that bone. */
	int32 Figure = INDEX_NONE;
	FName Bone = NAME_None;
	bool bHidden = false;
};

enum class EDBDCutAction : uint8
{
	Clip,        // Figure plays Name
	StopClip,    // Figure's clip fades out (stands up from a kneel)
	Idle,        // Figure's idle loop becomes Name
	WalkTo,      // Figure walks to Location at Amount cm/s
	Face,        // Figure turns to face figure Target (or Location if Target is none)
	Place,       // Figure is put at Location, facing Amount (yaw)
	Hide,        // Figure (or prop Target if Figure is none) disappears
	Show,
	Glow,        // Figure's light blends to Color (alpha = strength) over Duration
	PropGlow,    // prop Target's glow blends to Amount over Duration
	PropLight,   // prop Target's light blends to Amount over Duration
	HandProp,    // prop Target moves from wherever it is into Figure's Name bone over Duration
	Restore,     // Figure turns to gold from the feet up over Duration (ADBDCharacterBase::BeginRestoration)
	Beam,        // a beam of light from Figure to figure Target (Amount 0 = off)
	Burst,       // dark motes rise off Figure and fade
	Call,        // runs Call
};

struct FDBDCutActionDef
{
	float At = 0.0f;
	EDBDCutAction Kind = EDBDCutAction::Call;
	int32 Figure = INDEX_NONE;
	int32 Target = INDEX_NONE;
	FName Name = NAME_None;
	FVector Location = FVector::ZeroVector;
	FLinearColor Color = FLinearColor::White;
	float Amount = 0.0f;
	float Duration = 0.0f;
	TFunction<void()> Call;
};

/** One camera shot. The camera glides From->To while looking LookFrom->LookTo; shots cut. */
struct FDBDCutShotDef
{
	float Duration = 4.0f;
	FVector From = FVector::ZeroVector;
	FVector To = FVector::ZeroVector;
	FVector LookFrom = FVector::ZeroVector;
	FVector LookTo = FVector::ZeroVector;
	float Fov = 40.0f;
};

struct FDBDCutLineDef
{
	float At = 0.0f;
	FName Id = NAME_None;
	/** The figure who speaks (the subtitle doesn't need it, but the log does). */
	int32 Figure = INDEX_NONE;
};

/** How the act looks: memories are desaturated and tinted, the night memory has a night sky. */
struct FDBDCutGrade
{
	float Saturation = 1.0f;
	FLinearColor Tint = FLinearColor::White;
	/** Added to the region's exposure. */
	float Exposure = 0.0f;
	float Vignette = 0.45f;
	float Bloom = 1.0f;

	bool bSky = false;
	FLinearColor SkyZenith = FLinearColor::Black;
	FLinearColor SkyHorizon = FLinearColor::Black;
	float SkyGlow = 1.0f;
	float Sun = 1.0f;
};

struct FDBDCutActDef
{
	FName Id = NAME_None;
	FVector Origin = FVector::ZeroVector;
	float Yaw = 0.0f;

	TArray<FDBDCutFigureDef> Figures;
	TArray<FDBDCutPropDef> Props;
	TArray<FDBDCutShotDef> Shots;
	TArray<FDBDCutActionDef> Actions;
	TArray<FDBDCutLineDef> Lines;
	FDBDCutGrade Grade;

	/** Plays at least this long (a vignette has no camera shots to time it by). */
	float Duration = 0.0f;

	float FadeIn = 1.0f;
	FLinearColor FadeInColor = FLinearColor::Black;
	float FadeOut = 1.0f;
	FLinearColor FadeOutColor = FLinearColor::Black;

	float Length() const;
	FTransform Stage() const { return FTransform(FRotator(0.0f, Yaw, 0.0f), Origin); }
};

struct FDBDCutsceneDef
{
	FName Id = NAME_None;
	TArray<FDBDCutActDef> Acts;
	/** Stay on the last fade (the endings hand over to the end card). */
	bool bHoldAtEnd = false;

	/**
	 * True (default): the player's camera and input are taken, the picture is letterboxed and graded, acts fade.
	 * False: a vignette - the figures and props simply appear in the world around the player, who keeps walking.
	 */
	bool bLockPlayer = true;
};

/**
 * ADBDCutsceneFigure
 * A body for a cutscene: the character's mesh and native animation, nothing else (no abilities, no
 * health, no AI). Walks when told to.
 */
UCLASS(NotPlaceable)
class DAWNBEYONDDEATH_API ADBDCutsceneFigure : public ACharacter
{
	GENERATED_BODY()

public:
	ADBDCutsceneFigure();

	void Setup(EDBDCutFigure Who, bool bGhost);

	UPROPERTY(Transient)
	TObjectPtr<UDBDAnimInstance> Anim;
};

DECLARE_MULTICAST_DELEGATE(FDBDOnCutsceneFinished);

/**
 * ADBDCutscenePlayer
 * Plays an FDBDCutsceneDef: takes the camera and Auren's input, runs every act, and hands both back
 * (unless the cutscene holds at its end). Spawned figures and props are removed when their act ends.
 * Ticks with the game, so pausing pauses it.
 */
UCLASS(NotPlaceable)
class DAWNBEYONDDEATH_API ADBDCutscenePlayer : public AActor
{
	GENERATED_BODY()

public:
	ADBDCutscenePlayer();

	void Play(const FDBDCutsceneDef& InDef);

	bool IsPlaying() const { return bPlaying; }
	FName GetActId() const;

	/** Called once the last act is over (after the camera is back, unless held). */
	FDBDOnCutsceneFinished OnFinished;

	/** Where a figure of the current act is (for actions that need the world, e.g. the endings). */
	ACharacter* GetFigure(int32 Index) const;

protected:
	virtual void Tick(float DeltaSeconds) override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	struct FFigureState
	{
		TWeakObjectPtr<ACharacter> Char;
		bool bSpawned = false;
		bool bWalking = false;
		FVector WalkTarget = FVector::ZeroVector;
		float SavedWalkSpeed = 0.0f;
		bool bTurning = false;
		float TargetYaw = 0.0f;
		TWeakObjectPtr<UMaterialInstanceDynamic> GlowMID;
		FLinearColor GlowFrom = FLinearColor::Transparent;
		FLinearColor GlowTo = FLinearColor::Transparent;
		float GlowTime = 0.0f;
		float GlowDuration = 0.0f;
	};

	struct FPropState
	{
		TWeakObjectPtr<UStaticMeshComponent> Mesh;
		TWeakObjectPtr<UPointLightComponent> Light;
		TWeakObjectPtr<UMaterialInstanceDynamic> MID;
		float Strength = 0.0f, StrengthFrom = 0.0f, StrengthTo = 0.0f, StrengthTime = 0.0f, StrengthDuration = 0.0f;
		float LightNow = 0.0f, LightFrom = 0.0f, LightTo = 0.0f, LightTime = 0.0f, LightDuration = 0.0f;
		// handing over (lantern)
		bool bHanding = false;
		FVector HandFrom = FVector::ZeroVector;
		TWeakObjectPtr<ACharacter> HandTo;
		FName HandBone = NAME_None;
		float HandTime = 0.0f, HandDuration = 0.0f;
	};

	struct FMote
	{
		TWeakObjectPtr<UStaticMeshComponent> Mesh;
		FVector Velocity = FVector::ZeroVector;
		float Age = 0.0f, Life = 2.0f, Scale = 1.0f;
	};

	FDBDCutsceneDef Def;
	int32 ActIndex = INDEX_NONE;
	float ActTime = 0.0f;
	int32 NextAction = 0;
	int32 NextLine = 0;
	bool bPlaying = false;
	bool bFadingOut = false;

	TArray<FFigureState> Figures;
	TArray<FPropState> Props;
	TArray<FMote> Motes;

	// the beam between two figures (Purification)
	int32 BeamFrom = INDEX_NONE;
	int32 BeamTo = INDEX_NONE;

	UPROPERTY(Transient)
	TObjectPtr<UStaticMeshComponent> BeamMesh;

	UPROPERTY(Transient)
	TObjectPtr<UPointLightComponent> BeamLight;

	UPROPERTY(Transient)
	TObjectPtr<ACameraActor> Camera;

	/** Everything spawned for the current act - kept here so GC never takes it mid-act. */
	UPROPERTY(Transient)
	TArray<TObjectPtr<UObject>> Owned;

	UPROPERTY(Transient)
	TObjectPtr<UMaterialInterface> StoneMaterial;

	UPROPERTY(Transient)
	TObjectPtr<UMaterialInterface> GlowMaterial;

	TWeakObjectPtr<APawn> LockedPawn;

	const FDBDCutActDef& Act() const { return Def.Acts[ActIndex]; }
	FVector ToWorld(const FVector& Local) const;
	float ToWorldYaw(float LocalYaw) const;

	void BeginAct(int32 Index);
	void EndAct();
	void Finish();

	void SpawnFigure(const FDBDCutFigureDef& F);
	FPropState SpawnProp(const FDBDCutPropDef& P);
	void PlaceCharacter(ACharacter* C, const FVector& Local, float LocalYaw);
	float GroundBelow(const FVector& World, const ACharacter* Ignore) const;

	void RunAction(const FDBDCutActionDef& A);
	void SetFigureGlow(int32 Index, const FLinearColor& Color);
	UDBDAnimInstance* AnimOf(int32 Index) const;
	/** A beam of A.Color at A.Amount from figure A.Figure's hand to figure A.Target, until StopBeam. */
	void StartBeam(const FDBDCutActionDef& A);
	void StopBeam();
	/** Figure C comes apart into A.Amount dark motes (60 if 0). */
	void Burst(ACharacter* C, const FDBDCutActionDef& A);

	/** Smoothstep 0..1, the easing every fade and move uses. */
	static float Ease(float Alpha);

	void UpdateCamera();
	/** The shot's camera position, moved if the ground or a wall would hide the figures from it. */
	FVector KeepInView(FVector Loc, const FVector& Look) const;
	static constexpr float CameraClearance = 40.0f;
	void UpdateFigures(float DeltaSeconds);
	void UpdateProps(float DeltaSeconds);
	void UpdateBeam();
	void UpdateMotes(float DeltaSeconds);
	void ApplyGrade(const FDBDCutGrade& Grade);
	void SetSky(const FDBDCutGrade* Grade);
};
