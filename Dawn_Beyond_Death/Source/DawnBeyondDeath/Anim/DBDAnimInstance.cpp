#include "Anim/DBDAnimInstance.h"

#include "Animation/AnimInstanceProxy.h"
#include "Animation/AnimNodeBase.h"
#include "Animation/AnimSequence.h"
#include "Animation/AnimationPoseData.h"
#include "AnimationRuntime.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"

namespace
{
	FORCEINLINE float SmoothStep01(float X)
	{
		X = FMath::Clamp(X, 0.0f, 1.0f);
		return X * X * (3.0f - 2.0f * X);
	}

	/** Extract a pose from a baked sequence into `Ctx` (reference pose if the layer is empty). */
	void SampleLayer(FPoseContext& Ctx, const FDBDPoseLayer& L)
	{
		if (!L.Sequence || !L.Sequence->GetSkeleton())
		{
			Ctx.ResetToRefPose();
			return;
		}
		FAnimationPoseData Data(Ctx);
		L.Sequence->GetAnimationPose(Data, FAnimExtractContext(static_cast<double>(L.Time), false, FDeltaTimeRecord(), L.bLoop));
	}

	/** 1 for the upper-body root and its descendants, `Lower` for everything else. */
	void BuildUpperBodyWeights(const FBoneContainer& BC, FName Root, float Weight, float Lower, TArray<float>& Out)
	{
		const FReferenceSkeleton& Ref = BC.GetReferenceSkeleton();
		const int32 RootIdx = Ref.FindBoneIndex(Root);
		const int32 Num = BC.GetCompactPoseNumBones();
		Out.SetNumUninitialized(Num);
		for (int32 i = 0; i < Num; ++i)
		{
			const FSkeletonPoseBoneIndex SkeletonIdx = BC.GetSkeletonPoseIndexFromCompactPoseIndex(FCompactPoseBoneIndex(i));
			const int32 MeshIdx = BC.GetMeshPoseIndexFromSkeletonPoseIndex(SkeletonIdx).GetInt();
			const bool bUpper = RootIdx != INDEX_NONE && (MeshIdx == RootIdx || Ref.BoneIsChildOf(MeshIdx, RootIdx));
			Out[i] = Weight * (bUpper ? 1.0f : Lower);
		}
	}
}

// ─────────────────────────────────────────────────────────────────────────────
// Worker-thread proxy
// ─────────────────────────────────────────────────────────────────────────────
struct FDBDAnimProxy : public FAnimInstanceProxy
{
	explicit FDBDAnimProxy(UAnimInstance* InInstance) : FAnimInstanceProxy(InInstance) {}

	FDBDPoseSnapshot Snapshot;

	virtual void PreUpdate(UAnimInstance* InAnimInstance, float DeltaSeconds) override
	{
		FAnimInstanceProxy::PreUpdate(InAnimInstance, DeltaSeconds);
		if (const UDBDAnimInstance* Instance = Cast<UDBDAnimInstance>(InAnimInstance))
		{
			Instance->FillSnapshot(Snapshot);
		}
	}

	virtual void Update(float DeltaSeconds) override {}

	/** Overlay `Layer` on `Output`. */
	void Overlay(FPoseContext& Output, FPoseContext& Temp, const FDBDPoseLayer& Layer, FName UpperRoot) const
	{
		if (!Layer.Sequence || Layer.Weight <= 0.001f)
		{
			return;
		}
		SampleLayer(Temp, Layer);
		const float W = FMath::Clamp(Layer.Weight, 0.0f, 1.0f);
		if (Layer.LowerBodyScale >= 0.999f)
		{
			FAnimationPoseData OutData(Output);
			FAnimationPoseData TmpData(Temp);
			FAnimationRuntime::BlendTwoPosesTogetherInPlace(OutData, TmpData, 1.0f - W);
		}
		else
		{
			TArray<float> Weights;
			BuildUpperBodyWeights(Output.Pose.GetBoneContainer(), UpperRoot, W, Layer.LowerBodyScale, Weights);
			FPoseContext Base(Output);
			Base.Pose.CopyBonesFrom(Output.Pose);
			FAnimationRuntime::BlendTwoPosesTogetherPerBone(Base.Pose, Temp.Pose, Weights, Output.Pose);
		}
	}

	virtual bool Evaluate(FPoseContext& Output) override
	{
		const FDBDPoseSnapshot& S = Snapshot;
		FPoseContext Temp(Output);

		// locomotion: weighted blend of up to MaxLoco cycles
		bool bBase = false;
		float Accum = 0.0f;
		for (int32 i = 0; i < S.NumLoco; ++i)
		{
			const FDBDPoseLayer& L = S.Loco[i];
			if (!L.Sequence || L.Weight <= 0.0005f)
			{
				continue;
			}
			if (!bBase)
			{
				SampleLayer(Output, L);
				Accum = L.Weight;
				bBase = true;
			}
			else
			{
				SampleLayer(Temp, L);
				const float NewAccum = Accum + L.Weight;
				FAnimationPoseData OutData(Output);
				FAnimationPoseData TmpData(Temp);
				FAnimationRuntime::BlendTwoPosesTogetherInPlace(OutData, TmpData, Accum / NewAccum);
				Accum = NewAccum;
			}
		}
		if (!bBase)
		{
			Output.ResetToRefPose();
		}

		Overlay(Output, Temp, S.Air, S.UpperBodyRoot);
		Overlay(Output, Temp, S.Actions[0], S.UpperBodyRoot);
		Overlay(Output, Temp, S.Actions[1], S.UpperBodyRoot);
		return true;
	}
};

// ─────────────────────────────────────────────────────────────────────────────
// Instance
// ─────────────────────────────────────────────────────────────────────────────
float UDBDAnimInstance::FActionState::Length() const
{
	return Clip.Sequence ? Clip.Sequence->GetPlayLength() : 0.0f;
}

UDBDAnimInstance::UDBDAnimInstance()
{
	RootMotionMode = ERootMotionMode::NoRootMotionExtraction;
	LatchExemptClips.Add(TEXT("Resurrect"));
}

FAnimInstanceProxy* UDBDAnimInstance::CreateAnimInstanceProxy()
{
	return new FDBDAnimProxy(this);
}

void UDBDAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();
}

void UDBDAnimInstance::Configure(const TMap<FName, FDBDClip>& InClips, FName InIdleClip, const TArray<FDBDMoveClip>& InMoves,
                                 FName InFallClip, FName InUpperBodyRoot)
{
	Clips = InClips;
	IdleClip = InIdleClip;
	PendingIdleClip = NAME_None;
	FallClip = InFallClip;
	UpperBodyRoot = InUpperBodyRoot;
	Moves = InMoves;
	Moves.Sort([](const FDBDMoveClip& A, const FDBDMoveClip& B) { return A.NaturalSpeed < B.NaturalSpeed; });
	bDeathLatched = false;
	Current = FActionState();
	Outgoing = FActionState();
}

void UDBDAnimInstance::SetIdleClip(FName ClipName)
{
	if (ClipName == IdleClip || !Clips.Contains(ClipName))
	{
		return;
	}
	OutgoingIdle = IdleClip;
	OutgoingIdleTime = IdleTime;
	IdleClip = ClipName;
	IdleTime = 0.0f;
	IdleFade = 0.0f;
}

// ── clips ────────────────────────────────────────────────────────────────────
void UDBDAnimInstance::BeginAction(FActionState& Slot, FName Name, const FDBDClip& Clip, float Rate)
{
	Slot = FActionState();
	Slot.Name = Name;
	Slot.Clip = Clip;
	Slot.Rate = Rate;
	Slot.Time = 0.0f;
	Slot.Weight = 0.0f;
	Slot.bActive = true;
}

float UDBDAnimInstance::PlayClip(FName ClipName, float PlayRate)
{
	if (bDeathLatched && ClipName != DeathClipName && !LatchExemptClips.Contains(ClipName))
	{
		return 0.0f;
	}
	const FDBDClip* Found = Clips.Find(ClipName);
	if (!Found || !Found->Sequence)
	{
		return 0.0f;
	}
	if (ClipName == TEXT("Resurrect"))
	{
		bDeathLatched = false;
	}

	if (Current.bActive)
	{
		if (Current.Name == ClipName && Current.Clip.bLoop && !Current.bStopping)
		{
			return Current.Length();
		}
		Outgoing = Current;
		Outgoing.bStopping = true;
		Outgoing.FadeSeconds = 0.18f;
		Outgoing.FadeScale = 1.0f;
	}
	BeginAction(Current, ClipName, *Found, PlayRate);
	if (ClipName == DeathClipName)
	{
		bDeathLatched = true;
	}
	return Found->Sequence->GetPlayLength() / FMath::Max(0.05f, PlayRate * Found->PlayRate);
}

void UDBDAnimInstance::StopClip(FName ClipName, float BlendOut)
{
	if (!Current.bActive || (ClipName != NAME_None && Current.Name != ClipName))
	{
		return;
	}
	Current.bStopping = true;
	Current.FadeSeconds = BlendOut >= 0.0f ? FMath::Max(0.01f, BlendOut) : FMath::Max(0.01f, Current.Clip.BlendOut);
	Current.FadeScale = 1.0f;
}

bool UDBDAnimInstance::IsPlaying(FName ClipName) const
{
	if (!Current.bActive || Current.bStopping)
	{
		return false;
	}
	return ClipName == NAME_None || Current.Name == ClipName;
}

float UDBDAnimInstance::GetClipLength(FName ClipName) const
{
	const FDBDClip* Found = Clips.Find(ClipName);
	return (Found && Found->Sequence) ? Found->Sequence->GetPlayLength() / FMath::Max(0.05f, Found->PlayRate) : 0.0f;
}

void UDBDAnimInstance::ClearLatch()
{
	bDeathLatched = false;
	if (Current.bActive && Current.Name == DeathClipName)
	{
		StopClip(DeathClipName, 0.25f);
	}
}

// ── per-frame update (game thread) ───────────────────────────────────────────
void UDBDAnimInstance::PreUpdateAnimation(float DeltaSeconds)
{
	AdvanceState(DeltaSeconds);
	Super::PreUpdateAnimation(DeltaSeconds);
}

void UDBDAnimInstance::AdvanceAction(FActionState& A, float DeltaSeconds, float Speed)
{
	if (!A.bActive || !A.Clip.Sequence)
	{
		A.bActive = false;
		A.Weight = 0.0f;
		return;
	}

	const float Length = A.Length();
	A.Time += DeltaSeconds * A.Rate * A.Clip.PlayRate;

	// Everything that can call back into gameplay (events, finished) is queued and fired after the state is settled,
	// because a handler may start another clip and replace this one.
	TArray<FName, TInlineAllocator<4>> PendingEvents;
	const FName ClipName = A.Name;
	auto QueueUntil = [&](float UpTo)
	{
		while (A.NextEvent < A.Clip.Events.Num() && A.Clip.Events[A.NextEvent].Time <= UpTo)
		{
			PendingEvents.Add(A.Clip.Events[A.NextEvent].Name);
			++A.NextEvent;
		}
	};

	bool bFinished = false;
	bool bReportHold = false;
	if (A.Time >= Length)
	{
		QueueUntil(Length + 1.0f);
		if (A.Clip.bLoop)
		{
			A.Time = FMath::Fmod(A.Time, Length);
			A.NextEvent = 0;
			QueueUntil(A.Time);
		}
		else if (A.Clip.bHoldLast)
		{
			A.Time = Length;
			if (!A.bHoldReported)
			{
				A.bHoldReported = true;
				bReportHold = true;
			}
		}
		else
		{
			bFinished = true;
		}
	}
	else
	{
		QueueUntil(A.Time);
	}

	float W = 1.0f;
	if (A.Clip.BlendIn > 0.0f)
	{
		W = FMath::Min(W, A.Time / A.Clip.BlendIn);
	}
	if (!A.Clip.bLoop && !A.Clip.bHoldLast && A.Clip.BlendOut > 0.0f)
	{
		W = FMath::Min(W, (Length - A.Time) / A.Clip.BlendOut);
	}
	if (A.bStopping)
	{
		A.FadeScale -= DeltaSeconds / FMath::Max(0.01f, A.FadeSeconds);
		if (A.FadeScale <= 0.0f)
		{
			bFinished = true;
		}
	}
	A.Weight = SmoothStep01(W) * SmoothStep01(FMath::Max(A.FadeScale, 0.0f));
	if (bFinished)
	{
		A.bActive = false;
		A.Weight = 0.0f;
	}

	// -- A must not be touched below this line --
	for (const FName& Event : PendingEvents)
	{
		OnClipEvent.Broadcast(ClipName, Event);
	}
	if (bFinished || bReportHold)
	{
		OnClipFinished.Broadcast(ClipName);
	}
}

void UDBDAnimInstance::BuildLocomotion(float DeltaSeconds)
{
	NumLocoLayers = 0;
	auto AddLayer = [this](FName Clip, float Weight, float Time)
	{
		if (Weight > 0.0005f && NumLocoLayers < FDBDPoseSnapshot::MaxLoco)
		{
			LocoLayers[NumLocoLayers].Clip = Clip;
			LocoLayers[NumLocoLayers].Weight = Weight;
			LocoLayers[NumLocoLayers].Time = Time;
			++NumLocoLayers;
		}
	};
	auto Duration = [this](FName Clip) -> float
	{
		const FDBDClip* C = Clips.Find(Clip);
		return (C && C->Sequence) ? FMath::Max(0.05f, C->Sequence->GetPlayLength()) : 1.0f;
	};

	const float S = SmoothedSpeed;
	float IdleW = 1.0f;
	int32 MoveIdx[2] = {INDEX_NONE, INDEX_NONE};
	float MoveWeight[2] = {0, 0};

	if (Moves.Num() > 0 && S > 6.0f)
	{
		const float S0 = Moves[0].NaturalSpeed;
		if (S <= S0 * 0.55f)
		{
			const float T = SmoothStep01((S - 6.0f) / FMath::Max(1.0f, S0 * 0.55f - 6.0f));
			IdleW = 1.0f - T;
			MoveIdx[0] = 0;
			MoveWeight[0] = T;
		}
		else if (S <= S0)
		{
			IdleW = 0.0f;
			MoveIdx[0] = 0;
			MoveWeight[0] = 1.0f;
		}
		else
		{
			IdleW = 0.0f;
			int32 i = 0;
			while (i + 1 < Moves.Num() && S > Moves[i + 1].NaturalSpeed)
			{
				++i;
			}
			if (i + 1 >= Moves.Num())
			{
				MoveIdx[0] = Moves.Num() - 1;
				MoveWeight[0] = 1.0f;
			}
			else
			{
				const float U = SmoothStep01((S - Moves[i].NaturalSpeed) / FMath::Max(1.0f, Moves[i + 1].NaturalSpeed - Moves[i].NaturalSpeed));
				MoveIdx[0] = i;
				MoveWeight[0] = 1.0f - U;
				MoveIdx[1] = i + 1;
				MoveWeight[1] = U;
			}
		}
	}

	// idle (with optional cross-fade between two idle loops)
	IdleTime += DeltaSeconds;
	IdleFade = FMath::Min(1.0f, IdleFade + DeltaSeconds / 0.35f);
	if (IdleW > 0.0f)
	{
		const float Fade = SmoothStep01(IdleFade);
		if (OutgoingIdle != NAME_None && Fade < 1.0f)
		{
			OutgoingIdleTime += DeltaSeconds;
			AddLayer(OutgoingIdle, IdleW * (1.0f - Fade), FMath::Fmod(OutgoingIdleTime, Duration(OutgoingIdle)));
		}
		AddLayer(IdleClip, IdleW * FMath::Min(Fade, 1.0f), FMath::Fmod(IdleTime, Duration(IdleClip)));
	}

	// moves share one phase so the feet stay in step while blending
	float CyclesPerSecond = 0.0f;
	for (int32 k = 0; k < 2; ++k)
	{
		if (MoveIdx[k] == INDEX_NONE)
		{
			continue;
		}
		const FDBDMoveClip& M = Moves[MoveIdx[k]];
		const float Rate = FMath::Clamp(S / FMath::Max(1.0f, M.NaturalSpeed), 0.7f, 1.5f);
		CyclesPerSecond += MoveWeight[k] * Rate / Duration(M.Clip);
	}
	LocoPhase = FMath::Frac(LocoPhase + DeltaSeconds * CyclesPerSecond);
	for (int32 k = 0; k < 2; ++k)
	{
		if (MoveIdx[k] != INDEX_NONE)
		{
			const FDBDMoveClip& M = Moves[MoveIdx[k]];
			AddLayer(M.Clip, MoveWeight[k], LocoPhase * Duration(M.Clip));
		}
	}
}

void UDBDAnimInstance::AdvanceState(float DeltaSeconds)
{
	DeltaSeconds = FMath::Min(DeltaSeconds, 0.1f);

	float RawSpeed = 0.0f;
	bool bFalling = false;
	float VerticalSpeed = 0.0f;
	if (const ACharacter* Character = Cast<ACharacter>(GetOwningActor()))
	{
		const FVector Velocity = Character->GetVelocity();
		RawSpeed = Velocity.Size2D();
		VerticalSpeed = Velocity.Z;
		if (const UCharacterMovementComponent* Move = Character->GetCharacterMovement())
		{
			bFalling = Move->IsFalling();
		}
	}
	SmoothedSpeed = FMath::FInterpTo(SmoothedSpeed, RawSpeed, DeltaSeconds, 14.0f);

	// automatic jump / land clips
	if (bFalling && !bWasFalling)
	{
		FallTime = 0.0f;
		if (VerticalSpeed > 100.0f && Clips.Contains(TEXT("Jump")))
		{
			PlayClip(TEXT("Jump"));
		}
	}
	else if (!bFalling && bWasFalling && FallTime > 0.25f && Clips.Contains(TEXT("Land")))
	{
		PlayClip(TEXT("Land"));
	}
	if (bFalling)
	{
		FallTime += DeltaSeconds;
	}
	bWasFalling = bFalling;
	const bool bAirLayer = FallClip != NAME_None && bFalling && FallTime > 0.12f;
	AirWeight = FMath::FInterpConstantTo(AirWeight, bAirLayer ? 1.0f : 0.0f, DeltaSeconds, 1.0f / 0.18f);

	BuildLocomotion(DeltaSeconds);

	const float LowerTarget = 1.0f - FMath::Clamp((SmoothedSpeed - 40.0f) / 120.0f, 0.0f, 1.0f);
	CurrentLowerScale = FMath::FInterpTo(CurrentLowerScale, LowerTarget, DeltaSeconds, 10.0f);
	AdvanceAction(Outgoing, DeltaSeconds, SmoothedSpeed);
	AdvanceAction(Current, DeltaSeconds, SmoothedSpeed);
}

void UDBDAnimInstance::FillLayer(FDBDPoseLayer& L, UAnimSequence* Seq, float Time, float Weight, bool bLoop)
{
	L.Sequence = Seq;
	L.Time = Time;
	L.Weight = Weight;
	L.bLoop = bLoop;
	L.LowerBodyScale = 1.0f;
}

void UDBDAnimInstance::FillSnapshot(FDBDPoseSnapshot& Out) const
{
	Out.UpperBodyRoot = UpperBodyRoot;
	Out.NumLoco = 0;
	for (int32 i = 0; i < NumLocoLayers; ++i)
	{
		if (const FDBDClip* C = Clips.Find(LocoLayers[i].Clip))
		{
			FillLayer(Out.Loco[Out.NumLoco], C->Sequence, LocoLayers[i].Time, LocoLayers[i].Weight, true);
			++Out.NumLoco;
		}
	}

	if (AirWeight > 0.001f)
	{
		if (const FDBDClip* C = Clips.Find(FallClip))
		{
			FillLayer(Out.Air, C->Sequence, FMath::Fmod(FallTime, FMath::Max(0.05f, C->Sequence ? C->Sequence->GetPlayLength() : 1.0f)),
			          AirWeight, true);
		}
	}
	else
	{
		Out.Air = FDBDPoseLayer();
	}

	const FActionState* States[2] = {&Outgoing, &Current};
	for (int32 i = 0; i < 2; ++i)
	{
		const FActionState& A = *States[i];
		if (A.bActive && A.Clip.Sequence)
		{
			FillLayer(Out.Actions[i], A.Clip.Sequence, A.Time, A.Weight, A.Clip.bLoop);
			Out.Actions[i].LowerBodyScale = A.Clip.bUpperBodyWhenMoving ? CurrentLowerScale : 1.0f;
		}
		else
		{
			Out.Actions[i] = FDBDPoseLayer();
		}
	}
}
