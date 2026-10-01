#include "Game/DBDFinale.h"

#include "Characters/AurenCharacter.h"
#include "Anim/DBDAnimInstance.h"
#include "Characters/SorenCharacter.h"
#include "Components/CapsuleComponent.h"
#include "Components/DeathSystemComponent.h"
#include "EngineUtils.h"
#include "Game/DBDGameInstance.h"
#include "Game/DBDHUD.h"
#include "Game/DBDStoryDirector.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"
#include "World/DBDRegionActor.h"

// Small builders so the scripts below read like a shot list.
namespace DBDFinaleCut
{
	const FLinearColor Gold(1.0f, 0.82f, 0.48f);
	const FLinearColor WarmWhite(1.0f, 0.9f, 0.72f);
	const FLinearColor Violet(0.45f, 0.15f, 0.8f);
	const FLinearColor White(1.0f, 1.0f, 1.0f);

	FLinearColor WithA(const FLinearColor& C, float A) { return FLinearColor(C.R, C.G, C.B, A); }

	FDBDCutShotDef Shot(float Duration, const FVector& From, const FVector& To, const FVector& LookFrom, const FVector& LookTo, float Fov = 40.0f)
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

	FDBDCutLineDef Line(float At, const TCHAR* Id, int32 Figure)
	{
		FDBDCutLineDef L;
		L.At = At;
		L.Id = Id;
		L.Figure = Figure;
		return L;
	}

	FDBDCutActionDef Act(float At, EDBDCutAction Kind, int32 Figure)
	{
		FDBDCutActionDef A;
		A.At = At;
		A.Kind = Kind;
		A.Figure = Figure;
		return A;
	}
	FDBDCutActionDef Clip(float At, int32 Fig, const TCHAR* Name) { FDBDCutActionDef A = Act(At, EDBDCutAction::Clip, Fig); A.Name = Name; return A; }
	FDBDCutActionDef Stop(float At, int32 Fig, float Blend = -1.0f) { FDBDCutActionDef A = Act(At, EDBDCutAction::StopClip, Fig); A.Duration = Blend; return A; }
	FDBDCutActionDef IdleAs(float At, int32 Fig, const TCHAR* Name) { FDBDCutActionDef A = Act(At, EDBDCutAction::Idle, Fig); A.Name = Name; return A; }
	FDBDCutActionDef Walk(float At, int32 Fig, const FVector& To, float Speed) { FDBDCutActionDef A = Act(At, EDBDCutAction::WalkTo, Fig); A.Location = To; A.Amount = Speed; return A; }
	FDBDCutActionDef Face(float At, int32 Fig, int32 Other) { FDBDCutActionDef A = Act(At, EDBDCutAction::Face, Fig); A.Target = Other; return A; }
	FDBDCutActionDef FacePoint(float At, int32 Fig, const FVector& P) { FDBDCutActionDef A = Act(At, EDBDCutAction::Face, Fig); A.Location = P; return A; }
	FDBDCutActionDef Hide(float At, int32 Fig) { return Act(At, EDBDCutAction::Hide, Fig); }
	FDBDCutActionDef Show(float At, int32 Fig) { return Act(At, EDBDCutAction::Show, Fig); }
	FDBDCutActionDef ShowProp(float At, int32 Prop) { FDBDCutActionDef A = Act(At, EDBDCutAction::Show, INDEX_NONE); A.Target = Prop; return A; }
	FDBDCutActionDef Glow(float At, int32 Fig, const FLinearColor& C, float Duration) { FDBDCutActionDef A = Act(At, EDBDCutAction::Glow, Fig); A.Color = C; A.Duration = Duration; return A; }
	FDBDCutActionDef PropGlow(float At, int32 Prop, float To, float Duration) { FDBDCutActionDef A = Act(At, EDBDCutAction::PropGlow, INDEX_NONE); A.Target = Prop; A.Amount = To; A.Duration = Duration; return A; }
	FDBDCutActionDef PropLight(float At, int32 Prop, float To, float Duration) { FDBDCutActionDef A = Act(At, EDBDCutAction::PropLight, INDEX_NONE); A.Target = Prop; A.Amount = To; A.Duration = Duration; return A; }
	FDBDCutActionDef Hand(float At, int32 ToFig, int32 Prop, float Duration) { FDBDCutActionDef A = Act(At, EDBDCutAction::HandProp, ToFig); A.Target = Prop; A.Name = TEXT("RightHand"); A.Duration = Duration; return A; }
	FDBDCutActionDef Restore(float At, int32 Fig, float Duration) { FDBDCutActionDef A = Act(At, EDBDCutAction::Restore, Fig); A.Duration = Duration; return A; }
	FDBDCutActionDef Beam(float At, int32 From, int32 To, float Strength) { FDBDCutActionDef A = Act(At, EDBDCutAction::Beam, From); A.Target = To; A.Color = WarmWhite; A.Amount = Strength; return A; }
	FDBDCutActionDef Burst(float At, int32 Fig, int32 Count, float Spread = 0.0f) { FDBDCutActionDef A = Act(At, EDBDCutAction::Burst, Fig); A.Amount = Count; A.Duration = Spread; return A; }

	FDBDCutPropDef Stone(const FVector& At, const FVector& Size)
	{
		FDBDCutPropDef P;
		P.Location = At;
		P.Size = Size;
		return P;
	}
	FDBDCutPropDef Light(EDBDCutShape Shape, const FVector& At, const FVector& Size, const FLinearColor& Color, float Strength, float Lumens = 0.0f, float Radius = 1500.0f)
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
	FDBDCutPropDef Lantern(int32 HeldBy, bool bHidden)
	{
		FDBDCutPropDef P = Light(EDBDCutShape::Sphere, FVector(0.0f, 0.0f, -14.0f), FVector(13.0f, 13.0f, 17.0f), Gold, 3.0f, 900.0f, 1100.0f);
		P.Figure = HeldBy;
		P.Bone = TEXT("RightHand");
		P.bHidden = bHidden;
		return P;
	}

	FDBDCutFigureDef Ghost(EDBDCutFigure Who, const FVector& At, float Yaw)
	{
		FDBDCutFigureDef F;
		F.Who = Who;
		F.Location = At;
		F.Yaw = Yaw;
		return F;
	}
	FDBDCutFigureDef Body(EDBDCutFigure Who, const FVector& At, float Yaw)
	{
		FDBDCutFigureDef F = Ghost(Who, At, Yaw);
		F.bGhost = false;
		return F;
	}
	FDBDCutFigureDef Real(ACharacter* Char, EDBDCutFigure Who, const FVector& At, float Yaw)
	{
		FDBDCutFigureDef F = Body(Who, At, Yaw);
		F.Existing = Char;
		return F;
	}
}

using namespace DBDFinaleCut;

ADBDFinaleDirector::ADBDFinaleDirector()
{
	PrimaryActorTick.bCanEverTick = false;
}

void ADBDFinaleDirector::Begin(ASorenCharacter* InSoren)
{
	Soren = InSoren;
	if (!InSoren) return;
	ArenaCenter = InSoren->GetActorLocation();
	InSoren->OnPhaseBroken.AddDynamic(this, &ADBDFinaleDirector::HandlePhaseBroken);
	InSoren->OnSorenDefeated.AddDynamic(this, &ADBDFinaleDirector::HandleDefeated);
}

void ADBDFinaleDirector::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (ASorenCharacter* S = Soren.Get())
	{
		S->OnPhaseBroken.RemoveAll(this);
		S->OnSorenDefeated.RemoveAll(this);
	}
	Super::EndPlay(EndPlayReason);
}

FName ADBDFinaleDirector::GetCurrentAct() const
{
	const ADBDCutscenePlayer* P = Player.Get();
	return P && P->IsPlaying() ? P->GetActId() : NAME_None;
}

// ── Flow ─────────────────────────────────────────────────────────────────────

void ADBDFinaleDirector::Play(const FDBDCutsceneDef& Def, TFunction<void()> OnDone)
{
	if (ADBDCutscenePlayer* Old = Player.Get())
	{
		Old->OnFinished.Clear();
		Old->Destroy();
	}
	PendingDone = MoveTemp(OnDone);

	ADBDCutscenePlayer* P = GetWorld()->SpawnActor<ADBDCutscenePlayer>(ADBDCutscenePlayer::StaticClass(), ArenaCenter, FRotator::ZeroRotator);
	if (!P)
	{
		if (PendingDone) PendingDone();
		return;
	}
	Player = P;
	P->OnFinished.AddWeakLambda(this, [this]()
	{
		TFunction<void()> Done = MoveTemp(PendingDone);
		PendingDone = nullptr;
		if (Done) Done();
	});
	P->Play(Def);
}

void ADBDFinaleDirector::HandlePhaseBroken(int32 NextPhase)
{
	ASorenCharacter* S = Soren.Get();
	if (!S) return;
	S->HoldBreak();

	const int32 Memory = NextPhase - 1;     // phase 1 broken -> memory 1
	FDBDCutsceneDef Def;
	Def.Id = *FString::Printf(TEXT("Memory%d"), Memory);
	Def.Acts.Add(BreakAct(Memory));
	Def.Acts.Add(Memory == 1 ? VigilAct() : ShieldAct());

	TWeakObjectPtr<ASorenCharacter> WeakSoren = S;
	Play(Def, [WeakSoren]()
	{
		if (ASorenCharacter* Rising = WeakSoren.Get()) Rising->EndBreak();
	});
}

void ADBDFinaleDirector::HandleDefeated()
{
	if (bEndingStarted) return;

	// If the last blow lands while Auren is down (the drain can take him in the same moment) or still
	// rising from his Resurrect clip, the ending waits - it must open on Auren standing.
	const AAurenCharacter* Auren = Cast<AAurenCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));
	const UDeathSystemComponent* Death = Auren ? Auren->GetDeathSystem() : nullptr;
	const bool bRising = Auren && Auren->NativeAnim && Auren->NativeAnim->IsPlaying(TEXT("Resurrect"));
	if (Auren && ((Death && !Death->IsAlive()) || bRising))
	{
		GetWorldTimerManager().SetTimer(MenuTimer, this, &ADBDFinaleDirector::HandleDefeated, 0.5f, false);
		return;
	}
	bEndingStarted = true;

	const UDBDGameInstance* GI = Cast<UDBDGameInstance>(GetGameInstance());
	const bool bPurification = GI && GI->IsMercifulRun();
	UE_LOG(LogTemp, Display, TEXT("Finale: Soren defeated - purified %d, destroyed %d -> %s."),
	       GI ? GI->GetPurifiedCount() : 0, GI ? GI->GetDestroyedCount() : 0, bPurification ? TEXT("Purification") : TEXT("Elimination"));

	Play(EndingDef(bPurification, /*bWithRefusal=*/true), [this, bPurification]() { ShowEndCard(bPurification); });
}

void ADBDFinaleDirector::PlayForTest(const FString& Which)
{
	if (Which.StartsWith(TEXT("memory")))
	{
		const int32 N = FCString::Atoi(*Which.RightChop(6));
		FDBDCutsceneDef Def;
		Def.Id = *Which;
		Def.Acts.Add(N == 1 ? VigilAct() : N == 2 ? ShieldAct() : RefusalAct());
		Play(Def, nullptr);
	}
	else if (Which == TEXT("pure") || Which == TEXT("elim"))
	{
		bEndingStarted = true;
		// Soren's Defeat() sends his Lurkers away; a test that skips the fight has to do the same.
		if (UDBDStoryDirector* Director = GetGameInstance()->GetSubsystem<UDBDStoryDirector>())
		{
			Director->SetEnemiesFrozen(true);
		}
		const bool bPure = Which == TEXT("pure");
		Play(EndingDef(bPure, /*bWithRefusal=*/false), [this, bPure]() { ShowEndCard(bPure); });
	}
}

void ADBDFinaleDirector::ShowEndCard(bool bPurification)
{
	APlayerController* PC = GetWorld()->GetFirstPlayerController();
	if (ADBDHUD* HUD = PC ? PC->GetHUD<ADBDHUD>() : nullptr)
	{
		HUD->ShowEndCard(FText::FromString(TEXT("DAWN BEYOND DEATH")), FText::FromString(TEXT("Thank you for playing.")), bPurification);
	}
	GetWorldTimerManager().SetTimer(MenuTimer, this, &ADBDFinaleDirector::ReturnToMenu, 9.0f, false);
}

void ADBDFinaleDirector::ReturnToMenu()
{
	UGameplayStatics::OpenLevel(this, FName(TEXT("/Game/Maps/Lvl_MainMenu")));
}

// ── Where things happen ──────────────────────────────────────────────────────

FVector ADBDFinaleDirector::SorenFeet() const
{
	const ASorenCharacter* S = Soren.Get();
	if (!S) return ArenaCenter;
	return S->GetActorLocation() - FVector(0.0f, 0.0f, S->GetCapsuleComponent()->GetScaledCapsuleHalfHeight());
}

FVector ADBDFinaleDirector::MemoryOrigin() const
{
	// High above the Dawn Terrace: nothing of the fight is in view, and the sky dome (centred on Auren) still surrounds it.
	return ArenaCenter + FVector(0.0f, 0.0f, 60000.0f);
}

float ADBDFinaleDirector::YawSorenToAuren() const
{
	const APawn* Auren = UGameplayStatics::GetPlayerPawn(this, 0);
	const ASorenCharacter* S = Soren.Get();
	if (!Auren || !S) return 0.0f;
	const FVector D = Auren->GetActorLocation() - S->GetActorLocation();
	return FVector(D.X, D.Y, 0.0f).IsNearlyZero() ? S->GetActorRotation().Yaw : D.Rotation().Yaw;
}

// ── Soren on his knees: one line before each memory ──────────────────────────

FDBDCutActDef ADBDFinaleDirector::BreakAct(int32 Number) const
{
	FDBDCutActDef A;
	A.Id = *FString::Printf(TEXT("Break%d"), Number);
	A.Origin = SorenFeet();
	A.Yaw = YawSorenToAuren();
	ACharacter* Auren = Cast<ACharacter>(UGameplayStatics::GetPlayerPawn(this, 0));
	A.Figures.Add(Real(Soren.Get(), EDBDCutFigure::Soren, FVector::ZeroVector, 0.0f));     // 0
	A.Figures.Add(Real(Auren, EDBDCutFigure::Auren, FVector(430.0f, 0.0f, 0.0f), 180.0f)); // 1

	A.Shots.Add(Shot(5.0f, FVector(265.0f, -300.0f, 95.0f), FVector(235.0f, -265.0f, 100.0f), FVector(0.0f, 0.0f, 70.0f), FVector(0.0f, 0.0f, 75.0f), 50.0f));
	A.Lines.Add(Line(0.5f, *FString::Printf(TEXT("Dawn.Break.%d"), Number), 0));

	A.FadeIn = 0.0f;
	A.FadeOut = 1.2f;
	A.FadeOutColor = White;
	return A;
}

// ── MEMORY 1 · The Vigil Before ──────────────────────────────────────────────
// Night. Two Angels on a wall above a sleeping, lit city. Soren hands Auren the lantern.

FDBDCutActDef ADBDFinaleDirector::VigilAct() const
{
	FDBDCutActDef A;
	A.Id = TEXT("Vigil");
	A.Origin = MemoryOrigin();
	A.Yaw = 0.0f;

	A.Figures.Add(Ghost(EDBDCutFigure::Soren, FVector(150.0f, -70.0f, 0.0f), 0.0f));     // 0
	A.Figures[0].Idle = TEXT("Watch");
	A.Figures[0].Glow = WithA(Gold, 0.1f);
	A.Figures.Add(Ghost(EDBDCutFigure::Auren, FVector(-720.0f, 200.0f, 0.0f), -10.0f));  // 1

	A.Props.Add(Stone(FVector(0.0f, 0.0f, -60.0f), FVector(1700.0f, 900.0f, 120.0f)));   // the wall-walk
	A.Props.Add(Stone(FVector(285.0f, 0.0f, 45.0f), FVector(50.0f, 1700.0f, 90.0f)));    // parapet
	A.Props.Add(Stone(FVector(285.0f, -620.0f, 120.0f), FVector(55.0f, 110.0f, 60.0f))); // merlons
	A.Props.Add(Stone(FVector(285.0f, 620.0f, 120.0f), FVector(55.0f, 110.0f, 60.0f)));
	A.Props.Add(Stone(FVector(-150.0f, 0.0f, -1500.0f), FVector(700.0f, 1700.0f, 2900.0f))); // the wall below
	const int32 LanternProp = A.Props.Add(Lantern(0, false));

	// The city: warm windows far below, thinning out toward the horizon.
	FRandomStream R(7);
	for (int32 i = 0; i < 90; ++i)
	{
		const float X = FMath::Lerp(2500.0f, 40000.0f, FMath::Pow(R.FRand(), 1.6f));
		const float Y = R.FRandRange(-0.65f, 0.65f) * X;
		const float Z = -2500.0f + R.FRandRange(-300.0f, 300.0f);
		const float Size = 60.0f + X * 0.004f;
		const FLinearColor C = FMath::Lerp(Gold, WarmWhite, R.FRand());
		A.Props.Add(Light(EDBDCutShape::Sphere, FVector(X, Y, Z), FVector(Size), C, R.FRandRange(1.5f, 3.5f)));
	}

	// Shots
	A.Shots.Add(Shot(6.0f, FVector(-950.0f, -720.0f, 430.0f), FVector(-800.0f, -580.0f, 390.0f),
	                 FVector(1500.0f, 200.0f, -300.0f), FVector(1500.0f, 120.0f, -260.0f), 58.0f));
	A.Shots.Add(Shot(6.5f, FVector(560.0f, -400.0f, 190.0f), FVector(540.0f, -340.0f, 185.0f),
	                 FVector(90.0f, 30.0f, 120.0f), FVector(90.0f, 30.0f, 125.0f), 45.0f));
	A.Shots.Add(Shot(7.0f, FVector(-280.0f, 10.0f, 185.0f), FVector(-700.0f, 10.0f, 290.0f),
	                 FVector(1500.0f, 10.0f, -160.0f), FVector(1500.0f, 10.0f, -100.0f), 52.0f));

	// Auren comes up onto the wall; Soren turns, hands him the lantern; they look out together.
	A.Actions.Add(Walk(0.4f, 1, FVector(140.0f, 100.0f, 0.0f), 150.0f));
	A.Actions.Add(Face(6.6f, 0, 1));
	A.Actions.Add(Face(6.9f, 1, 0));
	A.Actions.Add(Hand(8.8f, 1, LanternProp, 1.3f));
	A.Actions.Add(FacePoint(12.8f, 0, FVector(1500.0f, -70.0f, 0.0f)));
	A.Actions.Add(FacePoint(13.1f, 1, FVector(1500.0f, 100.0f, 0.0f)));

	A.Lines.Add(Line(2.0f, TEXT("Mem.Vigil.01"), 0));
	A.Lines.Add(Line(8.0f, TEXT("Mem.Vigil.02"), 0));

	A.Grade.Saturation = 0.35f;
	A.Grade.Tint = FLinearColor(0.75f, 0.85f, 1.1f);
	A.Grade.Exposure = -1.0f;
	A.Grade.Vignette = 0.65f;
	A.Grade.Bloom = 2.0f;
	A.Grade.bSky = true;
	A.Grade.SkyZenith = FLinearColor(0.002f, 0.003f, 0.010f);
	A.Grade.SkyHorizon = FLinearColor(0.010f, 0.015f, 0.035f);
	A.Grade.SkyGlow = 0.03f;
	A.Grade.Sun = 0.12f;

	A.FadeIn = 1.4f;
	A.FadeInColor = White;
	A.FadeOut = 1.5f;
	A.FadeOutColor = White;
	return A;
}

// ── MEMORY 2 · The Shield ────────────────────────────────────────────────────
// A battle in the light. Auren is struck down; Soren steps in front of the blow meant for him.

FDBDCutActDef ADBDFinaleDirector::ShieldAct() const
{
	FDBDCutActDef A;
	A.Id = TEXT("Shield");
	A.Origin = MemoryOrigin();
	A.Yaw = 0.0f;

	A.Figures.Add(Ghost(EDBDCutFigure::Auren, FVector(0.0f, 0.0f, 0.0f), 0.0f));         // 0
	A.Figures.Add(Ghost(EDBDCutFigure::Soren, FVector(-220.0f, -260.0f, 0.0f), 20.0f));  // 1
	A.Figures[1].Glow = WithA(Gold, 0.1f);
	A.Figures.Add(Body(EDBDCutFigure::Lurker, FVector(950.0f, 60.0f, 0.0f), 180.0f));    // 2 - the one that reaches Auren
	A.Figures.Add(Body(EDBDCutFigure::Lurker, FVector(1150.0f, -260.0f, 0.0f), 170.0f)); // 3

	A.Props.Add(Stone(FVector(0.0f, 0.0f, -60.0f), FVector(5000.0f, 5000.0f, 120.0f)));
	A.Props.Add(Stone(FVector(420.0f, -780.0f, 200.0f), FVector(80.0f, 80.0f, 400.0f)));
	A.Props.Add(Stone(FVector(-520.0f, 640.0f, 150.0f), FVector(90.0f, 90.0f, 300.0f)));
	A.Props.Add(Stone(FVector(950.0f, 560.0f, 120.0f), FVector(100.0f, 100.0f, 240.0f)));
	A.Props.Add(Light(EDBDCutShape::Cylinder, FVector(-250.0f, -420.0f, 900.0f), FVector(320.0f, 320.0f, 1800.0f), Gold, 0.06f));

	A.Shots.Add(Shot(4.5f, FVector(300.0f, -1100.0f, 220.0f), FVector(380.0f, -1000.0f, 210.0f),
	                 FVector(350.0f, 0.0f, 90.0f), FVector(350.0f, 0.0f, 90.0f), 45.0f));
	A.Shots.Add(Shot(3.5f, FVector(-160.0f, 190.0f, 70.0f), FVector(-140.0f, 170.0f, 75.0f),
	                 FVector(170.0f, 30.0f, 110.0f), FVector(170.0f, 30.0f, 115.0f), 50.0f));
	A.Shots.Add(Shot(4.0f, FVector(-165.0f, -95.0f, 80.0f), FVector(-140.0f, -75.0f, 85.0f),
	                 FVector(110.0f, 20.0f, 130.0f), FVector(100.0f, 15.0f, 140.0f), 55.0f));
	A.Shots.Add(Shot(5.5f, FVector(60.0f, -430.0f, 140.0f), FVector(70.0f, -380.0f, 150.0f),
	                 FVector(45.0f, 0.0f, 95.0f), FVector(45.0f, 0.0f, 100.0f), 52.0f));

	// The fight: Auren holds them off, Soren takes the far one.
	A.Actions.Add(Clip(0.3f, 0, TEXT("Pulse")));
	A.Actions.Add(Walk(0.4f, 2, FVector(220.0f, 40.0f, 0.0f), 320.0f));
	A.Actions.Add(Walk(0.6f, 3, FVector(720.0f, -300.0f, 0.0f), 300.0f));
	A.Actions.Add(Walk(0.5f, 1, FVector(470.0f, -330.0f, 0.0f), 300.0f));
	A.Actions.Add(Face(2.7f, 1, 3));
	A.Actions.Add(Clip(2.9f, 1, TEXT("Strike")));
	A.Actions.Add(Clip(3.3f, 3, TEXT("Death")));
	// Auren is struck from the side he isn't watching and goes down.
	A.Actions.Add(Face(2.6f, 2, 0));
	A.Actions.Add(Clip(2.9f, 2, TEXT("Attack")));
	A.Actions.Add(Clip(3.4f, 0, TEXT("HitBack")));
	A.Actions.Add(Clip(4.0f, 0, TEXT("KneelStart")));
	// The killing blow - and Soren is between them.
	A.Actions.Add(Walk(4.6f, 1, FVector(120.0f, 20.0f, 0.0f), 420.0f));
	A.Actions.Add(Clip(5.5f, 2, TEXT("Attack")));
	A.Actions.Add(Glow(6.0f, 1, WithA(White, 1.4f), 0.08f));
	A.Actions.Add(Glow(6.15f, 1, WithA(Gold, 0.1f), 0.7f));
	A.Actions.Add(Face(6.0f, 1, 2));
	A.Actions.Add(Clip(6.2f, 1, TEXT("Strike")));
	A.Actions.Add(Clip(6.6f, 2, TEXT("Death")));
	// He turns to Auren.
	A.Actions.Add(Face(8.2f, 1, 0));
	A.Actions.Add(Walk(9.0f, 1, FVector(65.0f, 10.0f, 0.0f), 110.0f));
	A.Actions.Add(Face(9.6f, 1, 0));
	A.Actions.Add(Clip(13.0f, 0, TEXT("KneelEnd")));

	A.Lines.Add(Line(5.0f, TEXT("Mem.Shield.01"), 1));
	A.Lines.Add(Line(10.0f, TEXT("Mem.Shield.02"), 1));

	A.Grade.Saturation = 0.5f;
	A.Grade.Tint = FLinearColor(1.1f, 1.0f, 0.85f);
	A.Grade.Exposure = 0.3f;
	A.Grade.Vignette = 0.5f;
	A.Grade.Bloom = 1.6f;
	A.Grade.bSky = true;
	A.Grade.SkyZenith = FLinearColor(0.35f, 0.33f, 0.28f);
	A.Grade.SkyHorizon = FLinearColor(0.9f, 0.8f, 0.6f);
	A.Grade.SkyGlow = 0.4f;
	A.Grade.Sun = 1.4f;

	A.FadeIn = 1.4f;
	A.FadeInColor = White;
	A.FadeOut = 1.4f;
	A.FadeOutColor = White;
	return A;
}

// ── MEMORY 3 · The Refusal ───────────────────────────────────────────────────
// Soren, dying, before the Passing Door. Auren kneels beside him; Soren rises and walks away from it.

FDBDCutActDef ADBDFinaleDirector::RefusalAct() const
{
	FDBDCutActDef A;
	A.Id = TEXT("Refusal");
	A.Origin = MemoryOrigin();
	A.Yaw = 0.0f;

	A.Figures.Add(Ghost(EDBDCutFigure::Soren, FVector(420.0f, 0.0f, 0.0f), 0.0f));     // 0
	A.Figures[0].StartClip = TEXT("KneelLoop");
	A.Figures[0].Glow = WithA(Gold, 0.12f);
	A.Figures.Add(Ghost(EDBDCutFigure::Auren, FVector(-620.0f, 160.0f, 0.0f), 0.0f));  // 1

	A.Props.Add(Stone(FVector(0.0f, 0.0f, -60.0f), FVector(3200.0f, 3200.0f, 120.0f)));
	A.Props.Add(Stone(FVector(720.0f, -200.0f, 300.0f), FVector(80.0f, 80.0f, 600.0f)));
	A.Props.Add(Stone(FVector(720.0f, 200.0f, 300.0f), FVector(80.0f, 80.0f, 600.0f)));
	A.Props.Add(Stone(FVector(720.0f, 0.0f, 640.0f), FVector(80.0f, 480.0f, 80.0f)));
	const int32 Door = A.Props.Add(Light(EDBDCutShape::Box, FVector(720.0f, 0.0f, 300.0f), FVector(20.0f, 320.0f, 600.0f), WarmWhite, 2.5f, 40000.0f, 2600.0f));

	A.Shots.Add(Shot(5.5f, FVector(-1150.0f, -360.0f, 260.0f), FVector(-980.0f, -310.0f, 240.0f),
	                 FVector(500.0f, 0.0f, 170.0f), FVector(500.0f, 0.0f, 160.0f), 50.0f));
	A.Shots.Add(Shot(5.5f, FVector(330.0f, -370.0f, 130.0f), FVector(335.0f, -325.0f, 125.0f),
	                 FVector(340.0f, 30.0f, 85.0f), FVector(330.0f, 0.0f, 90.0f), 50.0f));
	A.Shots.Add(Shot(8.0f, FVector(920.0f, 120.0f, 220.0f), FVector(1020.0f, 170.0f, 240.0f),
	                 FVector(120.0f, -100.0f, 110.0f), FVector(0.0f, -200.0f, 110.0f), 42.0f));

	A.Actions.Add(Walk(0.4f, 1, FVector(270.0f, 75.0f, 0.0f), 180.0f));
	A.Actions.Add(Face(5.6f, 1, 0));
	A.Actions.Add(Clip(6.0f, 1, TEXT("KneelStart")));
	// He gets up, turns his back on the door and walks into the dark.
	A.Actions.Add(Stop(7.5f, 0, 0.6f));
	A.Actions.Add(FacePoint(8.2f, 0, FVector(-500.0f, -300.0f, 0.0f)));
	A.Actions.Add(Walk(8.8f, 0, FVector(60.0f, -190.0f, 0.0f), 110.0f));
	A.Actions.Add(Glow(9.0f, 0, WithA(Violet, 0.25f), 4.0f));
	A.Actions.Add(Walk(12.0f, 0, FVector(-520.0f, -420.0f, 0.0f), 110.0f));
	// The door closes.
	A.Actions.Add(PropGlow(13.5f, Door, 0.12f, 4.0f));
	A.Actions.Add(PropLight(13.5f, Door, 0.0f, 4.0f));

	A.Lines.Add(Line(1.5f, TEXT("Mem.Refusal.01"), 0));
	A.Lines.Add(Line(8.6f, TEXT("Mem.Refusal.02"), 0));

	A.Grade.Saturation = 0.3f;
	A.Grade.Tint = FLinearColor(0.85f, 0.9f, 1.05f);
	A.Grade.Exposure = -0.6f;
	A.Grade.Vignette = 0.75f;
	A.Grade.Bloom = 2.2f;
	A.Grade.bSky = true;
	A.Grade.SkyZenith = FLinearColor(0.004f, 0.004f, 0.008f);
	A.Grade.SkyHorizon = FLinearColor(0.02f, 0.02f, 0.03f);
	A.Grade.SkyGlow = 0.05f;
	A.Grade.Sun = 0.2f;

	A.FadeIn = 1.4f;
	A.FadeInColor = White;
	A.FadeOut = 1.6f;
	A.FadeOutColor = FLinearColor::Black;
	return A;
}

// ── The last exchange, and the ending it becomes ─────────────────────────────

FDBDCutActDef ADBDFinaleDirector::LastExchangeAct(bool bPurification) const
{
	FDBDCutActDef A;
	A.Id = bPurification ? TEXT("Purification") : TEXT("Elimination");
	A.Origin = SorenFeet();
	A.Yaw = YawSorenToAuren();
	ACharacter* Auren = Cast<ACharacter>(UGameplayStatics::GetPlayerPawn(this, 0));

	A.Figures.Add(Real(Soren.Get(), EDBDCutFigure::Soren, FVector::ZeroVector, 0.0f));     // 0
	A.Figures.Add(Real(Auren, EDBDCutFigure::Auren, FVector(380.0f, 0.0f, 0.0f), 180.0f)); // 1

	// Both endings start the same: Soren on his knees, the first light behind him.
	A.Shots.Add(Shot(6.0f, FVector(190.0f, -560.0f, 170.0f), FVector(190.0f, -500.0f, 160.0f),
	                 FVector(190.0f, 0.0f, 90.0f), FVector(190.0f, 0.0f, 95.0f), 46.0f));
	A.Lines.Add(Line(1.0f, TEXT("Dawn.Soren.05"), 0));

	if (bPurification)
	{
		// The Beam does not cut - it reaches. The dark burns off him and he knows Auren.
		A.Shots.Add(Shot(4.5f, FVector(570.0f, 110.0f, 190.0f), FVector(530.0f, 90.0f, 180.0f),
		                 FVector(0.0f, 0.0f, 90.0f), FVector(0.0f, 0.0f, 100.0f), 38.0f));
		A.Shots.Add(Shot(4.5f, FVector(175.0f, -115.0f, 95.0f), FVector(155.0f, -100.0f, 105.0f),
		                 FVector(0.0f, 0.0f, 95.0f), FVector(0.0f, 0.0f, 110.0f), 42.0f));
		A.Shots.Add(Shot(6.0f, FVector(300.0f, -70.0f, 170.0f), FVector(280.0f, -55.0f, 170.0f),
		                 FVector(0.0f, 0.0f, 140.0f), FVector(0.0f, 0.0f, 145.0f), 42.0f));

		A.Actions.Add(Clip(6.3f, 1, TEXT("Beam")));
		A.Actions.Add(Beam(6.8f, 1, 0, 4.0f));
		// The dark burns off and the armour is made gold again, from the feet up (concept art 04).
		A.Actions.Add(Glow(7.0f, 0, WithA(WarmWhite, 0.35f), 1.5f));
		A.Actions.Add(Restore(7.0f, 0, 5.0f));
		A.Actions.Add(Beam(12.5f, 1, 0, 0.0f));
		A.Actions.Add(Stop(12.5f, 1));
		A.Actions.Add(Glow(12.5f, 0, WithA(WarmWhite, 0.12f), 2.5f));
		A.Actions.Add(Stop(13.2f, 0, 0.8f));
		A.Actions.Add(IdleAs(13.2f, 0, TEXT("Idle")));

		A.Lines.Add(Line(7.5f, TEXT("End.Pure.01"), 0));
		A.Lines.Add(Line(11.0f, TEXT("End.Pure.02"), 0));
		A.Lines.Add(Line(15.5f, TEXT("End.Pure.03"), 0));
		A.FadeOutColor = White;
	}
	else
	{
		// Pulse. He doesn't fight it. For a beat the Soren of the memories stands where he was.
		A.Figures.Add(Ghost(EDBDCutFigure::Soren, FVector::ZeroVector, 0.0f));               // 2
		A.Figures[2].bHidden = true;
		A.Figures[2].Glow = WithA(Gold, 0.12f);

		A.Shots.Add(Shot(4.0f, FVector(570.0f, 110.0f, 190.0f), FVector(530.0f, 90.0f, 180.0f),
		                 FVector(0.0f, 0.0f, 90.0f), FVector(0.0f, 0.0f, 100.0f), 38.0f));
		A.Shots.Add(Shot(4.5f, FVector(210.0f, -150.0f, 115.0f), FVector(235.0f, -170.0f, 125.0f),
		                 FVector(0.0f, 0.0f, 100.0f), FVector(0.0f, 0.0f, 120.0f), 45.0f));
		A.Shots.Add(Shot(5.0f, FVector(560.0f, -210.0f, 150.0f), FVector(510.0f, -185.0f, 150.0f),
		                 FVector(380.0f, 0.0f, 100.0f), FVector(380.0f, 0.0f, 105.0f), 50.0f));

		const int32 LanternProp = A.Props.Add(Lantern(1, true));

		A.Actions.Add(Clip(9.0f, 1, TEXT("Pulse")));
		A.Actions.Add(Glow(9.4f, 0, WithA(Violet, 1.6f), 0.3f));
		A.Actions.Add(Burst(10.0f, 0, 110, 1.0f));
		A.Actions.Add(Hide(10.1f, 0));
		A.Actions.Add(Show(10.1f, 2));
		A.Actions.Add(Burst(13.6f, 2, 30));
		A.Actions.Add(Hide(13.8f, 2));
		A.Actions.Add(FacePoint(14.6f, 1, FVector::ZeroVector));
		A.Actions.Add(ShowProp(14.6f, LanternProp));

		A.Lines.Add(Line(6.5f, TEXT("End.Elim.01"), 0));
		A.Lines.Add(Line(10.8f, TEXT("End.Elim.02"), 2));
		A.FadeOutColor = FLinearColor::Black;
	}

	A.Grade.Saturation = 0.9f;
	A.Grade.Bloom = 1.4f;
	A.FadeIn = 1.5f;
	A.FadeInColor = FLinearColor::Black;
	A.FadeOut = 1.6f;
	return A;
}

FDBDCutActDef ADBDFinaleDirector::DawnAct(bool bPurification) const
{
	// The last image: the cliff edge, facing the sunrise. Two figures - or one, and the space beside him.
	FDBDCutActDef A;
	A.Id = TEXT("Dawn");
	A.Origin = SorenFeet();
	A.Yaw = 0.0f;
	for (TActorIterator<ADBDRegionActor> It(GetWorld()); It; ++It)
	{
		A.Yaw = It->GetSunriseDirection().Rotation().Yaw;
		break;
	}
	ACharacter* Auren = Cast<ACharacter>(UGameplayStatics::GetPlayerPawn(this, 0));

	A.Figures.Add(Real(Auren, EDBDCutFigure::Auren, FVector(0.0f, 90.0f, 0.0f), 0.0f));   // 0
	A.Actions.Add(Walk(1.2f, 0, FVector(480.0f, 90.0f, 0.0f), 110.0f));
	if (bPurification)
	{
		A.Figures.Add(Real(Soren.Get(), EDBDCutFigure::Soren, FVector(0.0f, -90.0f, 0.0f), 0.0f)); // 1
		A.Actions.Add(Walk(1.0f, 1, FVector(480.0f, -90.0f, 0.0f), 110.0f));
	}
	else
	{
		A.Props.Add(Lantern(0, false));
	}

	A.Shots.Add(Shot(10.0f, FVector(-680.0f, 0.0f, 110.0f), FVector(-470.0f, 0.0f, 135.0f),
	                 FVector(2000.0f, 0.0f, 260.0f), FVector(2000.0f, 0.0f, 330.0f), 55.0f));

	A.Grade.Saturation = 1.1f;
	A.Grade.Bloom = 1.6f;
	A.Grade.Vignette = 0.55f;
	A.FadeIn = 1.6f;
	A.FadeInColor = bPurification ? White : FLinearColor::Black;
	A.FadeOut = 2.6f;
	A.FadeOutColor = bPurification ? White : FLinearColor::Black;
	return A;
}

FDBDCutsceneDef ADBDFinaleDirector::EndingDef(bool bPurification, bool bWithRefusal) const
{
	FDBDCutsceneDef Def;
	Def.Id = bPurification ? TEXT("EndingPurification") : TEXT("EndingElimination");
	Def.bHoldAtEnd = true;
	if (bWithRefusal)
	{
		Def.Acts.Add(BreakAct(3));
		Def.Acts.Add(RefusalAct());
	}
	Def.Acts.Add(LastExchangeAct(bPurification));
	Def.Acts.Add(DawnAct(bPurification));
	return Def;
}
