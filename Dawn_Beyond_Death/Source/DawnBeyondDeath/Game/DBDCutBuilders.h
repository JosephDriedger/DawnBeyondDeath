#pragma once

#include "CoreMinimal.h"
#include "Game/DBDCutscene.h"

// Small builders so the scripts below read like a shot list.
namespace DBDFinaleCut
{
	inline const FLinearColor Gold(1.0f, 0.82f, 0.48f);
	inline const FLinearColor WarmWhite(1.0f, 0.9f, 0.72f);
	inline const FLinearColor Violet(0.45f, 0.15f, 0.8f);
	inline const FLinearColor White(1.0f, 1.0f, 1.0f);

	inline FLinearColor WithA(const FLinearColor& C, float A) { return FLinearColor(C.R, C.G, C.B, A); }

	inline FDBDCutShotDef Shot(float Duration, const FVector& From, const FVector& To, const FVector& LookFrom, const FVector& LookTo, float Fov = 40.0f)
	{
		FDBDCutShotDef S;
		S.Duration = Duration;
		S.From = From;
		S.To = To;
		S.LookFrom = LookFrom;
		S.LookTo = LookTo;
		S.Fov = Fov;
		return S;
	}

	inline FDBDCutLineDef Line(float At, const TCHAR* Id, int32 Figure)
	{
		FDBDCutLineDef L;
		L.At = At;
		L.Id = Id;
		L.Figure = Figure;
		return L;
	}

	inline FDBDCutActionDef Act(float At, EDBDCutAction Kind, int32 Figure)
	{
		FDBDCutActionDef A;
		A.At = At;
		A.Kind = Kind;
		A.Figure = Figure;
		return A;
	}
	inline FDBDCutActionDef Clip(float At, int32 Fig, const TCHAR* Name) { FDBDCutActionDef A = Act(At, EDBDCutAction::Clip, Fig); A.Name = Name; return A; }
	inline FDBDCutActionDef Stop(float At, int32 Fig, float Blend = -1.0f) { FDBDCutActionDef A = Act(At, EDBDCutAction::StopClip, Fig); A.Duration = Blend; return A; }
	inline FDBDCutActionDef IdleAs(float At, int32 Fig, const TCHAR* Name) { FDBDCutActionDef A = Act(At, EDBDCutAction::Idle, Fig); A.Name = Name; return A; }
	inline FDBDCutActionDef Walk(float At, int32 Fig, const FVector& To, float Speed) { FDBDCutActionDef A = Act(At, EDBDCutAction::WalkTo, Fig); A.Location = To; A.Amount = Speed; return A; }
	inline FDBDCutActionDef Face(float At, int32 Fig, int32 Other) { FDBDCutActionDef A = Act(At, EDBDCutAction::Face, Fig); A.Target = Other; return A; }
	inline FDBDCutActionDef FacePoint(float At, int32 Fig, const FVector& P) { FDBDCutActionDef A = Act(At, EDBDCutAction::Face, Fig); A.Location = P; return A; }
	inline FDBDCutActionDef Hide(float At, int32 Fig) { return Act(At, EDBDCutAction::Hide, Fig); }
	inline FDBDCutActionDef Show(float At, int32 Fig) { return Act(At, EDBDCutAction::Show, Fig); }
	inline FDBDCutActionDef ShowProp(float At, int32 Prop) { FDBDCutActionDef A = Act(At, EDBDCutAction::Show, INDEX_NONE); A.Target = Prop; return A; }
	inline FDBDCutActionDef Glow(float At, int32 Fig, const FLinearColor& C, float Duration) { FDBDCutActionDef A = Act(At, EDBDCutAction::Glow, Fig); A.Color = C; A.Duration = Duration; return A; }
	inline FDBDCutActionDef PropGlow(float At, int32 Prop, float To, float Duration) { FDBDCutActionDef A = Act(At, EDBDCutAction::PropGlow, INDEX_NONE); A.Target = Prop; A.Amount = To; A.Duration = Duration; return A; }
	inline FDBDCutActionDef PropLight(float At, int32 Prop, float To, float Duration) { FDBDCutActionDef A = Act(At, EDBDCutAction::PropLight, INDEX_NONE); A.Target = Prop; A.Amount = To; A.Duration = Duration; return A; }
	inline FDBDCutActionDef Hand(float At, int32 ToFig, int32 Prop, float Duration) { FDBDCutActionDef A = Act(At, EDBDCutAction::HandProp, ToFig); A.Target = Prop; A.Name = TEXT("RightHand"); A.Duration = Duration; return A; }
	inline FDBDCutActionDef Restore(float At, int32 Fig, float Duration) { FDBDCutActionDef A = Act(At, EDBDCutAction::Restore, Fig); A.Duration = Duration; return A; }
	inline FDBDCutActionDef Beam(float At, int32 From, int32 To, float Strength) { FDBDCutActionDef A = Act(At, EDBDCutAction::Beam, From); A.Target = To; A.Color = WarmWhite; A.Amount = Strength; return A; }
	inline FDBDCutActionDef Burst(float At, int32 Fig, int32 Count, float Spread = 0.0f) { FDBDCutActionDef A = Act(At, EDBDCutAction::Burst, Fig); A.Amount = Count; A.Duration = Spread; return A; }

	inline FDBDCutPropDef Stone(const FVector& At, const FVector& Size)
	{
		FDBDCutPropDef P;
		P.Location = At;
		P.Size = Size;
		return P;
	}
	inline FDBDCutPropDef Light(EDBDCutShape Shape, const FVector& At, const FVector& Size, const FLinearColor& Color, float Strength, float Lumens = 0.0f, float Radius = 1500.0f)
	{
		FDBDCutPropDef P;
		P.Shape = Shape;
		P.Location = At;
		P.Size = Size;
		P.bGlow = true;
		P.Color = Color;
		P.Strength = Strength;
		P.Light = Lumens;
		P.LightRadius = Radius;
		return P;
	}
	inline FDBDCutPropDef Lantern(int32 HeldBy, bool bHidden)
	{
		FDBDCutPropDef P = Light(EDBDCutShape::Sphere, FVector(0.0f, 0.0f, -14.0f), FVector(13.0f, 13.0f, 17.0f), Gold, 3.0f, 900.0f, 1100.0f);
		P.Figure = HeldBy;
		P.Bone = TEXT("RightHand");
		P.bHidden = bHidden;
		return P;
	}

	inline FDBDCutFigureDef Ghost(EDBDCutFigure Who, const FVector& At, float Yaw)
	{
		FDBDCutFigureDef F;
		F.Who = Who;
		F.Location = At;
		F.Yaw = Yaw;
		return F;
	}
	/** Soren as he was (gold, the ghost of a man before the dark). */
	inline FDBDCutFigureDef YoungSoren(const FVector& At, float Yaw)
	{
		FDBDCutFigureDef F = Ghost(EDBDCutFigure::Soren, At, Yaw);
		F.bYoung = true;
		return F;
	}

	inline FDBDCutFigureDef Body(EDBDCutFigure Who, const FVector& At, float Yaw)
	{
		FDBDCutFigureDef F = Ghost(Who, At, Yaw);
		F.bGhost = false;
		return F;
	}
	inline FDBDCutFigureDef Real(ACharacter* Char, EDBDCutFigure Who, const FVector& At, float Yaw)
	{
		FDBDCutFigureDef F = Body(Who, At, Yaw);
		F.Existing = Char;
		return F;
	}
}

using namespace DBDFinaleCut;
