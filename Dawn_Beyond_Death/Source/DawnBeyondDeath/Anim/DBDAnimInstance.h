#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "DBDAnimInstance.generated.h"

class UAnimSequence;

/** A time-stamped event inside a clip (footfall, strike frame, release ...). Replaces AnimNotify assets. */
USTRUCT(BlueprintType)
struct FDBDClipEvent
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="Dawn|Animation")
	float Time = 0.0f;

	UPROPERTY(BlueprintReadOnly, Category="Dawn|Animation")
	FName Name = NAME_None;
};

/** One playable clip: a baked sequence plus how it blends and what it fires. */
USTRUCT(BlueprintType)
struct FDBDClip
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="Dawn|Animation")
	TObjectPtr<UAnimSequence> Sequence = nullptr;

	float BlendIn = 0.15f;
	float BlendOut = 0.20f;
	bool bLoop = false;
	/** Stay on the last frame until StopClip / a new clip (death, kneel ...) */
	bool bHoldLast = false;
	/** While the character is moving, only the upper body plays this clip; the legs keep the locomotion cycle */
	bool bUpperBodyWhenMoving = false;
	float PlayRate = 1.0f;

	UPROPERTY(BlueprintReadOnly, Category="Dawn|Animation")
	TArray<FDBDClipEvent> Events;
};

/** A locomotion cycle and the ground speed (cm/s) at which its feet do not slide. */
USTRUCT(BlueprintType)
struct FDBDMoveClip
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="Dawn|Animation")
	FName Clip = NAME_None;

	UPROPERTY(BlueprintReadOnly, Category="Dawn|Animation")
	float NaturalSpeed = 0.0f;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnDBDClipEvent, FName, ClipName, FName, EventName);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDBDClipFinished, FName, ClipName);

/** Snapshot of everything the animation worker thread needs; built on the game thread once per frame. */
struct FDBDPoseLayer
{
	UAnimSequence* Sequence = nullptr;
	float Time = 0.0f;
	float Weight = 0.0f;
	bool bLoop = false;
	/** 1 = the whole body; <1 = legs weighted down (upper-body-only clips while moving) */
	float LowerBodyScale = 1.0f;
};

struct FDBDPoseSnapshot
{
	static constexpr int32 MaxLoco = 4;
	FDBDPoseLayer Loco[MaxLoco];
	int32 NumLoco = 0;
	FDBDPoseLayer Air;
	FDBDPoseLayer Actions[2];   // [0] outgoing (fading), [1] current
	FName UpperBodyRoot = NAME_None;
};

/**
 * UDBDAnimInstance
 * The native animation layer for Dawn Beyond Death - no Animation Blueprint required.
 *
 *   locomotion : idle + speed-blended, phase-synced walk/jog/sprint cycles (play rate follows ground speed)
 *   air        : a falling layer blended over locomotion, with Jump / Land played automatically
 *   clips      : named one-shots / loops (Pulse, Beam, Attack, Hit, Death, Kneel ...) that cross-fade over the top,
 *                optionally upper-body-only while the character moves
 *   events     : per-clip named events (Strike, PulseRelease ...) broadcast on the game thread
 *
 * Configure with UDBDAnimLibrary::InstallNativeAnimation(), which loads the baked sequences from /Game/Characters.
 * All time keeping happens on the game thread; the worker thread only samples the snapshot it is handed.
 */
UCLASS(Transient)
class DAWNBEYONDDEATH_API UDBDAnimInstance : public UAnimInstance
{
	GENERATED_BODY()

public:
	UDBDAnimInstance();

	// ── Configuration ────────────────────────────────────────────────────────
	void Configure(const TMap<FName, FDBDClip>& InClips, FName InIdleClip, const TArray<FDBDMoveClip>& InMoves,
	               FName InFallClip, FName InUpperBodyRoot);

	/** Swap the idle loop (Soren: Idle <-> Watch) with a short cross-fade. */
	UFUNCTION(BlueprintCallable, Category="Dawn|Animation")
	void SetIdleClip(FName ClipName);

	// ── Clips ────────────────────────────────────────────────────────────────
	/** Play a named clip over the locomotion. Returns its length in seconds (0 if unknown or locked out by death). */
	UFUNCTION(BlueprintCallable, Category="Dawn|Animation")
	float PlayClip(FName ClipName, float PlayRate = 1.0f);

	/** Fade out a clip (or whatever is playing when None). */
	UFUNCTION(BlueprintCallable, Category="Dawn|Animation")
	void StopClip(FName ClipName = NAME_None, float BlendOut = -1.0f);

	UFUNCTION(BlueprintPure, Category="Dawn|Animation")
	bool IsPlaying(FName ClipName = NAME_None) const;

	UFUNCTION(BlueprintPure, Category="Dawn|Animation")
	float GetClipLength(FName ClipName) const;

	UFUNCTION(BlueprintPure, Category="Dawn|Animation")
	bool HasClip(FName ClipName) const { return Clips.Contains(ClipName); }

	/** Drops the death latch so a respawned / restored character can animate again. */
	UFUNCTION(BlueprintCallable, Category="Dawn|Animation")
	void ClearLatch();

	UFUNCTION(BlueprintPure, Category="Dawn|Animation")
	bool IsLatchedDead() const { return bDeathLatched; }

	UFUNCTION(BlueprintPure, Category="Dawn|Animation")
	float GetGroundSpeed() const { return SmoothedSpeed; }

	// ── Events ───────────────────────────────────────────────────────────────
	UPROPERTY(BlueprintAssignable, Category="Dawn|Animation")
	FOnDBDClipEvent OnClipEvent;

	UPROPERTY(BlueprintAssignable, Category="Dawn|Animation")
	FOnDBDClipFinished OnClipFinished;

	/** Clip name that latches the instance (nothing else plays until ClearLatch). Default "Death". */
	FName DeathClipName = TEXT("Death");
	/** Clips allowed to play even while latched dead. */
	TArray<FName> LatchExemptClips;

protected:
	virtual void NativeInitializeAnimation() override;
	virtual void PreUpdateAnimation(float DeltaSeconds) override;
	virtual FAnimInstanceProxy* CreateAnimInstanceProxy() override;

private:
	friend struct FDBDAnimProxy;

	struct FActionState
	{
		FName Name = NAME_None;
		FDBDClip Clip;
		float Time = 0.0f;
		float Rate = 1.0f;
		float Weight = 0.0f;
		float FadeScale = 1.0f;      // <1 while fading out (stop / replaced)
		float FadeSeconds = 0.2f;
		bool bActive = false;
		bool bStopping = false;
		bool bHoldReported = false;
		int32 NextEvent = 0;

		float Length() const;
	};

	void AdvanceState(float DeltaSeconds);
	void AdvanceAction(FActionState& A, float DeltaSeconds, float Speed);
	void BuildLocomotion(float DeltaSeconds);
	void FillSnapshot(FDBDPoseSnapshot& Out) const;
	void BeginAction(FActionState& Slot, FName Name, const FDBDClip& Clip, float Rate);
	static void FillLayer(FDBDPoseLayer& L, UAnimSequence* Seq, float Time, float Weight, bool bLoop);

	UPROPERTY(Transient)
	TMap<FName, FDBDClip> Clips;

	FName IdleClip = NAME_None;
	FName PendingIdleClip = NAME_None;
	FName FallClip = NAME_None;
	FName UpperBodyRoot = TEXT("Spine02");
	TArray<FDBDMoveClip> Moves;

	// locomotion state (game thread)
	float SmoothedSpeed = 0.0f;
	float LocoPhase = 0.0f;
	float IdleTime = 0.0f;
	float FallTime = 0.0f;
	float AirWeight = 0.0f;
	bool bWasFalling = false;

	struct FLocoLayer { FName Clip; float Weight = 0.0f; float Time = 0.0f; };
	FLocoLayer LocoLayers[FDBDPoseSnapshot::MaxLoco];
	int32 NumLocoLayers = 0;

	// idle cross-fade
	FName OutgoingIdle = NAME_None;
	float OutgoingIdleTime = 0.0f;
	float IdleFade = 1.0f;

	FActionState Outgoing;
	FActionState Current;
	bool bDeathLatched = false;

	FDBDPoseSnapshot Snapshot;
	float CurrentLowerScale = 1.0f;
};
