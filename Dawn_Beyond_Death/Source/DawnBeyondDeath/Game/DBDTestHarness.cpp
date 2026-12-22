#include "Game/DBDTestHarness.h"

#include "Abilities/BeamAbility.h"
#include "Abilities/LightStepAbility.h"
#include "Actors/ShrineActor.h"
#include "Anim/DBDAnimInstance.h"
#include "Camera/CameraActor.h"
#include "Camera/CameraComponent.h"
#include "Camera/PlayerCameraManager.h"
#include "Characters/AurenCharacter.h"
#include "Characters/CorruptCharacter.h"
#include "Characters/LurkerCharacter.h"
#include "Characters/SorenCharacter.h"
#include "Components/DawnLightComponent.h"
#include "Components/DeathSystemComponent.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Game/DBDCutscene.h"
#include "Game/DBDFinale.h"
#include "Game/DBDGameInstance.h"
#include "Game/DBDHUD.h"
#include "Game/DBDMainMenuHUD.h"
#include "Game/DBDMemories.h"
#include "Game/DBDObjectives.h"
#include "Framework/Application/SlateApplication.h"
#include "Engine/GameViewportClient.h"
#include "InputKeyEventArgs.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "HAL/PlatformMisc.h"
#include "Interfaces/Interactable.h"
#include "Misc/CommandLine.h"
#include "Misc/Paths.h"
#include "UnrealClient.h"
#include "World/DBDArenaPillar.h"
#include "World/DBDCatastrophe.h"
#include "World/DBDRegionActor.h"

namespace
{
	/** "1,2.5,-3" -> {1, 2.5, -3}. Missing values are read with Arg(). */
	TArray<float> TestArgFloats(const FString& Args)
	{
		TArray<FString> Parts;
		Args.ParseIntoArray(Parts, TEXT(","), true);
		TArray<float> Out;
		for (const FString& P : Parts)
		{
			Out.Add(FCString::Atof(*P));
		}
		return Out;
	}

	float TestArg(const TArray<float>& F, int32 Index, float Default)
	{
		return F.IsValidIndex(Index) ? F[Index] : Default;
	}

	template <typename T>
	T* FindLastActor(UWorld* World)
	{
		T* Found = nullptr;
		for (TActorIterator<T> It(World); It; ++It) { Found = *It; }
		return Found;
	}

	/** The main menu is the one map that spawns no pawn. */
	bool IsPawnlessMap(const UWorld* World)
	{
		const AGameModeBase* GM = World ? World->GetAuthGameMode() : nullptr;
		return GM && !GM->DefaultPawnClass;
	}
}

// ---------------------------------------------------------------------------------------------------------------------
// The verbs. Name, needs Auren, usage (printed by "help"), and what it does.

TConstArrayView<UDBDTestHarness::FVerb> UDBDTestHarness::Verbs()
{
	using FH = UDBDTestHarness;
	static const FVerb Table[] = {
		// --- run control and capture
		{ TEXT("help"), false, TEXT("help                       list every verb"), [](FH&, const FStep&, AAurenCharacter*)
		{
			for (const FVerb& V : Verbs()) UE_LOG(LogTemp, Display, TEXT("DBDTest HELP  %s%s"), V.Usage, V.bNeedsAuren ? TEXT("") : TEXT("   (also without Auren)"));
		} },
		{ TEXT("quit"), false, TEXT("quit                       exit"), [](FH&, const FStep&, AAurenCharacter*) { FPlatformMisc::RequestExit(false); } },
		{ TEXT("shot"), false, TEXT("shot=<name>                screenshot to Saved/Screenshots/DBD_<name>.png"), [](FH&, const FStep& S, AAurenCharacter*)
		{
			FScreenshotRequest::RequestScreenshot(FPaths::ProjectSavedDir() / TEXT("Screenshots") / (TEXT("DBD_") + S.Args + TEXT(".png")), false, false);
		} },
		{ TEXT("shotui"), false, TEXT("shotui=<name>              the same, with the HUD"), [](FH&, const FStep& S, AAurenCharacter*)
		{
			FScreenshotRequest::RequestScreenshot(FPaths::ProjectSavedDir() / TEXT("Screenshots") / (TEXT("DBD_") + S.Args + TEXT(".png")), true, false);
		} },
		{ TEXT("exec"), false, TEXT("exec=<command>             console command, '_' for spaces (exec=DBDTp_10_-1380)"), [](FH& H, const FStep& S, AAurenCharacter* A)
		{
			const FString Cmd = S.Args.Replace(TEXT("_"), TEXT(" "));   // spaces cannot travel through the command line
			if (APlayerController* PC = A ? H.GetWorld()->GetFirstPlayerController() : nullptr) { PC->ConsoleCommand(Cmd, false); }
			else if (GEngine) { GEngine->Exec(H.GetWorld(), *Cmd); }
			UE_LOG(LogTemp, Display, TEXT("DBDTest EXEC '%s'"), *Cmd);
		} },
		{ TEXT("log"), true, TEXT("log=<label>                position, speed, Light, loaded chunks, fps since the last log"), [](FH& H, const FStep& S, AAurenCharacter* A) { H.LogState(S.Args, A); } },

		// --- menus and saves
		{ TEXT("pause"), false, TEXT("pause[=settings]           toggle the pause menu, or open Settings (put a shot on the same time: the harness stops when paused)"), [](FH& H, const FStep& S, AAurenCharacter*)
		{
			APlayerController* PC = H.GetWorld()->GetFirstPlayerController();
			if (ADBDHUD* HUD = PC ? Cast<ADBDHUD>(PC->GetHUD()) : nullptr)
			{
				if (S.Args == TEXT("settings")) { HUD->OpenSettings(); } else { HUD->TogglePause(); }
			}
		} },
		{ TEXT("newgame"), false, TEXT("newgame                    the main menu's New Game (only on the menu)"), [](FH& H, const FStep&, AAurenCharacter*)
		{
			APlayerController* PC = H.GetWorld()->GetFirstPlayerController();
			if (ADBDMainMenuHUD* Menu = PC ? Cast<ADBDMainMenuHUD>(PC->GetHUD()) : nullptr) { Menu->HandleNewGame(); }
		} },
		{ TEXT("key"), false, TEXT("key=<Key>[,<seconds>]      press a real key through Slate, as the keyboard would (key=W,2  key=E  key=Escape)"), [](FH& H, const FStep& S, AAurenCharacter*)
		{
			FString Name, Secs;
			if (!S.Args.Split(TEXT(","), &Name, &Secs)) { Name = S.Args; Secs = TEXT("0.1"); }
			const FKey Key(*Name);
			if (!Key.IsValid() || !FSlateApplication::IsInitialized()) { UE_LOG(LogTemp, Warning, TEXT("DBDTest: no key '%s'"), *Name); return; }
			FSlateApplication::Get().ProcessKeyDownEvent(FKeyEvent(Key, FModifierKeysState(), 0, false, 0, 0));
			H.HeldKeys.Add({Key, FMath::Max(FCString::Atof(*Secs), 0.05f)});
		} },
		{ TEXT("mouse"), false, TEXT("mouse=<dx>,<dy>,<frames>    move the mouse through Slate, dx/dy pixels per frame (mouse=0,-5,20 looks up if not inverted)"), [](FH& H, const FStep& S, AAurenCharacter*)
		{
			const TArray<float> F = TestArgFloats(S.Args);
			H.MouseDelta = FVector2D(TestArg(F, 0, 0.0f), TestArg(F, 1, 0.0f));
			H.MouseFrames = FMath::RoundToInt(TestArg(F, 2, 10.0f));
		} },
		{ TEXT("axis"), true, TEXT("axis=<Key>,<value>,<seconds>  feed an axis to the controller every frame, through the real key mappings (axis=MouseY,4,1  axis=Gamepad_RightY,1,1)"), [](FH& H, const FStep& S, AAurenCharacter*)
		{
			TArray<FString> P;
			S.Args.ParseIntoArray(P, TEXT(","));
			if (P.Num() < 2) return;
			H.AxisKey = FKey(*P[0]);
			H.AxisValue = FCString::Atof(*P[1]);
			H.AxisRemaining = P.IsValidIndex(2) ? FCString::Atof(*P[2]) : 1.0f;
		} },
		{ TEXT("continue"), false, TEXT("continue                   the main menu's Continue (only on the menu, so it doesn't re-fire after travel)"), [](FH& H, const FStep&, AAurenCharacter*)
		{
			UDBDGameInstance* GI = Cast<UDBDGameInstance>(H.GetWorld()->GetGameInstance());
			if (GI && IsPawnlessMap(H.GetWorld()))
			{
				UE_LOG(LogTemp, Display, TEXT("DBDTest: continue -> %s"), GI->LoadSaveGameAndTravel() ? TEXT("travelling") : TEXT("no save"));
			}
		} },
		{ TEXT("mercy"), false, TEXT("mercy=<purified>,<destroyed>  add to the run's counts (they decide the ending)"), [](FH& H, const FStep& S, AAurenCharacter*)
		{
			UDBDGameInstance* GI = Cast<UDBDGameInstance>(H.GetWorld()->GetGameInstance());
			if (!GI) return;
			const TArray<float> F = TestArgFloats(S.Args);
			for (int32 i = 0; i < int32(TestArg(F, 0, 0.0f)); ++i) GI->RegisterCorruptPurified();
			for (int32 i = 0; i < int32(TestArg(F, 1, 0.0f)); ++i) GI->RegisterCorruptDestroyed();
			UE_LOG(LogTemp, Display, TEXT("DBDTest: mercy purified=%d destroyed=%d merciful=%d"), GI->GetPurifiedCount(), GI->GetDestroyedCount(), int32(GI->IsMercifulRun()));
		} },
		{ TEXT("falls"), true, TEXT("falls=<n>                  the run has seen Auren fall this many times (Memory Lake's Echoes)"), [](FH&, const FStep& S, AAurenCharacter* A)
		{
			if (UDeathSystemComponent* Death = A->GetDeathSystem()) Death->DeathCount = FCString::Atoi(*S.Args);
		} },
		{ TEXT("unlock"), true, TEXT("unlock=beam|lightstep|sanctum  grant abilities silently (any combination)"), [](FH& H, const FStep& S, AAurenCharacter*)
		{
			UDBDGameInstance* GI = Cast<UDBDGameInstance>(H.GetWorld()->GetGameInstance());
			if (!GI) return;
			const FString Args = S.Args.ToLower();
			if (Args.Contains(TEXT("beam"))) GI->UnlockAbility(EDBDAbility::Beam, false);
			if (Args.Contains(TEXT("lightstep"))) GI->UnlockAbility(EDBDAbility::LightStep, false);
			if (Args.Contains(TEXT("sanctum"))) GI->UnlockAbility(EDBDAbility::Sanctum, false);
		} },

		// --- moving Auren and the camera
		{ TEXT("move"), true, TEXT("move=<fwd>,<right>,<seconds>  walk in camera space"), [](FH& H, const FStep& S, AAurenCharacter*)
		{
			const TArray<float> F = TestArgFloats(S.Args);
			FMove M;
			M.Axis = FVector2D(TestArg(F, 0, 1.0f), TestArg(F, 1, 0.0f));
			M.Remaining = TestArg(F, 2, 1.0f);
			H.Moves.Add(M);
		} },
		{ TEXT("look"), true, TEXT("look=<yaw>,<pitch>[,<armLength>]  aim the camera (orbits Auren)"), [](FH&, const FStep& S, AAurenCharacter* A)
		{
			const TArray<float> F = TestArgFloats(S.Args);
			if (APlayerController* PC = A->GetController<APlayerController>()) { PC->SetControlRotation(FRotator(TestArg(F, 1, -10.0f), TestArg(F, 0, 0.0f), 0.0f)); }
			if (F.IsValidIndex(2) && A->CameraBoom) { A->CameraBoom->TargetArmLength = F[2]; }
		} },
		{ TEXT("aim"), true, TEXT("aim=soren | aim=<x>,<y>[,<z above ground>]  turn Auren's view (and Beam) at it, metres"), [](FH& H, const FStep& S, AAurenCharacter* A)
		{
			FVector Target = FVector::ZeroVector;
			if (S.Args == TEXT("soren"))
			{
				if (const ASorenCharacter* Soren = FindLastActor<ASorenCharacter>(H.GetWorld())) Target = Soren->GetActorLocation();
			}
			else
			{
				const TArray<float> F = TestArgFloats(S.Args);
				Target = FVector(TestArg(F, 0, 0.0f) * 100.0f, TestArg(F, 1, 0.0f) * 100.0f, 0.0f);
				Target.Z = H.GroundAt(Target.X, Target.Y) + TestArg(F, 2, 0.0f) * 100.0f;
			}
			if (APlayerController* PC = A->GetController<APlayerController>())
			{
				PC->SetControlRotation((Target - (A->GetActorLocation() + FVector(0.0f, 0.0f, 64.0f))).Rotation());
			}
		} },
		{ TEXT("tp"), true, TEXT("tp=<x>,<y>[,<yaw>]         teleport Auren (metres) onto the region ground"), [](FH& H, const FStep& S, AAurenCharacter* A)
		{
			const TArray<float> F = TestArgFloats(S.Args);
			const float X = TestArg(F, 0, 0.0f) * 100.0f, Y = TestArg(F, 1, 0.0f) * 100.0f;
			A->SetActorLocation(FVector(X, Y, H.GroundAt(X, Y, true) + 130.0f), false, nullptr, ETeleportType::TeleportPhysics);
			if (F.IsValidIndex(2))
			{
				if (APlayerController* PC = A->GetController<APlayerController>()) { PC->SetControlRotation(FRotator(-8.0f, F[2], 0.0f)); }
			}
		} },
		{ TEXT("speed"), true, TEXT("speed=<cm/s>               clamp Auren's max walk speed (animation tests)"), [](FH&, const FStep& S, AAurenCharacter* A)
		{
			A->GetCharacterMovement()->MaxWalkSpeed = FCString::Atof(*S.Args);
		} },
		{ TEXT("cam"), false, TEXT("cam=<x>,<y>,<z>,<yaw>,<pitch>[,<fov>]  free camera, metres, z absolute; cam=off returns to Auren"), [](FH& H, const FStep& S, AAurenCharacter* A) { H.FreeCamera(S.Args, false, A); } },
		{ TEXT("camg"), false, TEXT("camg=<x>,<y>,<z>,<yaw>,<pitch>[,<fov>]  the same, z above the ground under the camera"), [](FH& H, const FStep& S, AAurenCharacter* A) { H.FreeCamera(S.Args, true, A); } },
		{ TEXT("camfigs"), true, TEXT("camfigs=<behindCm>         a camera at Auren's eye, pulled back, looking at the cutscene figures"), [](FH& H, const FStep& S, AAurenCharacter* A) { H.FrameCutsceneFigures(FCString::Atof(*S.Args), A); } },

		// --- what the player's buttons do
		{ TEXT("pulse"), true, TEXT("pulse"), [](FH&, const FStep&, AAurenCharacter* A) { A->ActivatePulse(); } },
		{ TEXT("beam"), true, TEXT("beam=<0|1>"), [](FH&, const FStep& S, AAurenCharacter* A) { if (S.Args == TEXT("0")) { A->BeamStop(); } else { A->BeamStart(); } } },
		{ TEXT("lightstep"), true, TEXT("lightstep"), [](FH&, const FStep&, AAurenCharacter* A) { A->ActivateLightStep(); } },
		{ TEXT("sanctum"), true, TEXT("sanctum"), [](FH&, const FStep&, AAurenCharacter* A) { A->ActivateSanctum(); } },
		{ TEXT("sprint"), true, TEXT("sprint=<0|1>"), [](FH&, const FStep& S, AAurenCharacter* A) { if (S.Args == TEXT("0")) { A->SprintStop(); } else { A->SprintStart(); } } },
		{ TEXT("jump"), true, TEXT("jump"), [](FH&, const FStep&, AAurenCharacter* A) { A->Jump(); } },
		{ TEXT("kneel"), true, TEXT("kneel"), [](FH&, const FStep&, AAurenCharacter* A) { A->BeginKneel(); } },
		{ TEXT("stand"), true, TEXT("stand"), [](FH&, const FStep&, AAurenCharacter* A) { A->EndKneel(); } },
		{ TEXT("interact"), true, TEXT("interact                   what E would do: whatever Auren is facing"), [](FH&, const FStep&, AAurenCharacter* A)
		{
			{
				FHitResult Hit;
				FCollisionQueryParams P;
				P.AddIgnoredActor(A);
				const FVector S0 = A->GetActorLocation();
				const bool bHit = A->GetWorld()->LineTraceSingleByChannel(Hit, S0, S0 + A->GetActorForwardVector() * A->InteractReach, ECC_Visibility, P);
				UE_LOG(LogTemp, Display, TEXT("DBDTest INTERACT trace from %s facing %s: %s %s / %s"), *S0.ToCompactString(), *A->GetActorForwardVector().ToCompactString(), bHit ? TEXT("hit") : TEXT("missed"), Hit.GetActor() ? *Hit.GetActor()->GetName() : TEXT("-"), Hit.GetComponent() ? *Hit.GetComponent()->GetName() : TEXT("-"));
			}
			AActor* Target = A->GetInteractTarget();
			UE_LOG(LogTemp, Display, TEXT("DBDTest INTERACT target=%s"), Target ? *Target->GetName() : TEXT("none"));
			if (Target) IInteractable::Execute_OnInteract(Target, A);
		} },
		{ TEXT("shrine"), true, TEXT("shrine                     interact with the nearest shrine, wherever Auren faces"), [](FH& H, const FStep&, AAurenCharacter* A)
		{
			AShrineActor* Nearest = nullptr;
			float Best = TNumericLimits<float>::Max();
			for (TActorIterator<AShrineActor> It(H.GetWorld()); It; ++It)
			{
				const float D = FVector::Dist(It->GetActorLocation(), A->GetActorLocation());
				if (D < Best) { Best = D; Nearest = *It; }
			}
			if (Nearest)
			{
				UE_LOG(LogTemp, Display, TEXT("DBDTest: touching shrine %s at %.0f cm"), *Nearest->ShrineId.ToString(), Best);
				IInteractable::Execute_OnInteract(Nearest, A);
			}
		} },

		// --- Auren's state
		{ TEXT("hit"), true, TEXT("hit=<amount>               damage Auren (costs Light: amount/100)"), [](FH&, const FStep& S, AAurenCharacter* A) { A->ApplyDamage(FCString::Atof(*S.Args), nullptr, TEXT("Test")); } },
		{ TEXT("light"), true, TEXT("light=<fraction>           give Auren Light"), [](FH&, const FStep& S, AAurenCharacter* A) { if (A->DawnLight) A->DawnLight->RestoreLight(FCString::Atof(*S.Args)); } },
		{ TEXT("abilities"), true, TEXT("abilities=<label>          log abilities, Light and the mercy counts"), [](FH& H, const FStep& S, AAurenCharacter* A)
		{
			const UDBDGameInstance* GI = Cast<UDBDGameInstance>(H.GetWorld()->GetGameInstance());
			FString Have;
			for (EDBDAbility Ab : {EDBDAbility::Pulse, EDBDAbility::Beam, EDBDAbility::LightStep, EDBDAbility::Sanctum})
			{
				if (A->HasAbility(Ab)) Have += DBDAbility::DisplayName(Ab).ToString() + TEXT(" ");
			}
			UE_LOG(LogTemp, Display, TEXT("DBDTest ABILITIES %s: [%s] beamActive=%d stepping=%d atShrine=%d light=%.2f purified=%d destroyed=%d"),
			       *S.Args, *Have, A->Beam && A->Beam->bBeamActive, A->LightStep && A->LightStep->IsStepping(),
			       A->DawnLight && A->DawnLight->bIsAtShrine, A->DawnLight ? A->DawnLight->CurrentLight : -1.0f,
			       GI ? GI->GetPurifiedCount() : -1, GI ? GI->GetDestroyedCount() : -1);
		} },
		{ TEXT("objective"), true, TEXT("objective=<label>          log the current objective, where its marker stands and how far by the road"), [](FH& H, const FStep& S, AAurenCharacter* A)
		{
			const ADBDRegionActor* Region = FindLastActor<ADBDRegionActor>(H.GetWorld());
			const FDBDRegionDef* Def = Region ? Region->GetDefinition() : nullptr;
			if (!Def) { UE_LOG(LogTemp, Warning, TEXT("DBDTest OBJECTIVE %s: no region"), *S.Args); return; }
			const DBDObjectives::FState O = DBDObjectives::Evaluate(*Def, Cast<UDBDGameInstance>(H.GetWorld()->GetGameInstance()), A->GetActorLocation());
			UE_LOG(LogTemp, Display, TEXT("DBDTest OBJECTIVE %s: %d/%d '%s' marker=(%.0f, %.0f) m distance=%.0f m auren=(%.0f, %.0f) m"),
			       *S.Args, O.Index, Def->Objectives.Num(), *O.Title.ToString(), O.Guide.X / 100.0f, O.Guide.Y / 100.0f, O.Distance / 100.0f,
			       A->GetActorLocation().X / 100.0f, A->GetActorLocation().Y / 100.0f);
		} },
		{ TEXT("ambush"), true, TEXT("ambush=<id>                put Auren in the middle of this region's ambush (ambush=Ash1); it rises as he lands"), [](FH& H, const FStep& S, AAurenCharacter* A)
		{
			const ADBDRegionActor* Region = FindLastActor<ADBDRegionActor>(H.GetWorld());
			const FDBDRegionDef* Def = Region ? Region->GetDefinition() : nullptr;
			const FDBDAmbushSpawn* Found = nullptr;
			if (Def) for (const FDBDAmbushSpawn& Am : Def->Ambushes) if (Am.Id.ToString().Equals(S.Args, ESearchCase::IgnoreCase)) Found = &Am;
			if (!Found) { UE_LOG(LogTemp, Warning, TEXT("DBDTest: no ambush '%s' here"), *S.Args); return; }
			A->DBDTp(Found->Pos.X / 100.0f, Found->Pos.Y / 100.0f);
			UE_LOG(LogTemp, Display, TEXT("DBDTest: into ambush %s at (%.0f, %.0f) m"), *Found->Id.ToString(), Found->Pos.X / 100.0f, Found->Pos.Y / 100.0f);
		} },
		{ TEXT("walk"), true, TEXT("walk[=careful | <x>,<y>,...]  walk this region's route start to gate with real keys (or these points, metres); reports stuck places"), [](FH& H, const FStep& S, AAurenCharacter* A) { H.StartWalk(A, S.Args); } },
		{ TEXT("playthrough"), true, TEXT("playthrough[=careful]      walk every region in turn through its gate, fight Soren with the bot, quit at the menu after the ending"), [](FH& H, const FStep& S, AAurenCharacter* A)
		{
			if (UDBDTestRun* TestRun = H.GetWorld()->GetGameInstance()->GetSubsystem<UDBDTestRun>()) TestRun->bPlaythrough = true;
			H.StartWalk(A, S.Args);
		} },
		{ TEXT("bot"), true, TEXT("bot=<seconds>              a scripted defender (Pulses what is near, Beams Corrupts) and a tally"), [](FH& H, const FStep& S, AAurenCharacter* A) { H.Bot.Start(A, H.Clock, FCString::Atof(*S.Args), false); } },
		{ TEXT("botduel"), true, TEXT("botduel=<seconds>          the same, and it fights Soren"), [](FH& H, const FStep& S, AAurenCharacter* A) { H.Bot.Start(A, H.Clock, FCString::Atof(*S.Args), true); } },

		// --- enemies
		{ TEXT("spawn"), true, TEXT("spawn=<Lurker|Spitter|Corrupt|KneelCorrupt|Soren>@<distance>[,<side>]  the spawned actor becomes \"e\""), [](FH& H, const FStep& S, AAurenCharacter*) { H.Spawn(S.Args); } },
		{ TEXT("e"), false, TEXT("e=attack|hit|kill|purify|strike|wrath|finish|kneel|watch|idle  act on the spawned actor"), [](FH& H, const FStep& S, AAurenCharacter*) { H.Enemy(S.Args.ToLower()); } },

		// --- the wasteland
		{ TEXT("debris"), true, TEXT("debris                     a burning block falls now where Auren looks (Ashen Rise)"), [](FH& H, const FStep&, AAurenCharacter*)
		{
			if (ADBDCatastrophe* C = FindLastActor<ADBDCatastrophe>(H.GetWorld())) C->DropNow();
		} },
		{ TEXT("collapse"), false, TEXT("collapse                   something far off comes down now (Ashen Rise)"), [](FH& H, const FStep&, AAurenCharacter*)
		{
			if (ADBDCatastrophe* C = FindLastActor<ADBDCatastrophe>(H.GetWorld())) C->CollapseNow();
		} },

		// --- the finale
		{ TEXT("boss"), false, TEXT("boss=<label>               log Soren's phase, health, pillars, Lurkers"), [](FH& H, const FStep& S, AAurenCharacter* A) { H.LogBoss(S.Args, A); } },
		{ TEXT("bossdmg"), false, TEXT("bossdmg=<fraction>         damage Soren by that share of his health"), [](FH& H, const FStep& S, AAurenCharacter* A)
		{
			if (ASorenCharacter* Soren = FindLastActor<ASorenCharacter>(H.GetWorld())) Soren->ApplyDamage(Soren->MaxHealth * FCString::Atof(*S.Args), A, TEXT("Test"));
		} },
		{ TEXT("pillar"), true, TEXT("pillar=out[,<metres>] | pillar=state  put out the arena pillar nearest Auren and stand him that far from it, looking at it; or log it"), [](FH& H, const FStep& S, AAurenCharacter* A)
		{
			ADBDArenaPillar* Near = nullptr;
			float NearD = TNumericLimits<float>::Max();
			for (TActorIterator<ADBDArenaPillar> It(H.GetWorld()); It; ++It)
			{
				const float D = FVector::Dist2D(It->GetActorLocation(), A->GetActorLocation());
				if (D < NearD) { NearD = D; Near = *It; }
			}
			if (!Near) { UE_LOG(LogTemp, Warning, TEXT("DBDTest PILLAR: no pillars (the fight hasn't started)")); return; }
			FString Verb, Metres;
			if (!S.Args.Split(TEXT(","), &Verb, &Metres)) { Verb = S.Args; }
			if (Verb == TEXT("out"))
			{
				Near->Relight();
				Near->Extinguish();
				if (!Metres.IsEmpty())
				{
					FVector Away = A->GetActorLocation() - Near->GetActorLocation();
					Away.Z = 0.0f;
					Away = Away.GetSafeNormal(UE_SMALL_NUMBER, FVector(1.0f, 0.0f, 0.0f));
					const FVector At = Near->GetActorLocation() + Away * FCString::Atof(*Metres) * 100.0f;
					A->SetActorLocation(FVector(At.X, At.Y, H.GroundAt(At.X, At.Y, true) + 130.0f), false, nullptr, ETeleportType::TeleportPhysics);
				}
				if (APlayerController* PC = A->GetController<APlayerController>())
				{
					// at the column, 2.5 m up, from where he will stand (he lands 1.3 m lower than he is put)
					const FVector Eye(A->GetActorLocation().X, A->GetActorLocation().Y, H.GroundAt(A->GetActorLocation().X, A->GetActorLocation().Y) + 150.0f);
					PC->SetControlRotation(((Near->GetActorLocation() + FVector(0.0f, 0.0f, 250.0f)) - Eye).Rotation());
				}
			}
			NearD = FVector::Dist2D(Near->GetActorLocation(), A->GetActorLocation());
			UE_LOG(LogTemp, Display, TEXT("DBDTest PILLAR %s: %s lit=%d relight=%.2f at %.0f cm, light=%.2f"), *S.Args, *Near->GetName(), Near->IsLit() ? 1 : 0,
			       Near->GetRelightProgress(), NearD, A->DawnLight ? A->DawnLight->CurrentLight : -1.0f);
			// the Beam's line as UBeamAbility::Aim draws it: along the camera, from where it passes Auren
			if (const UCameraComponent* Cam = A->FindComponentByClass<UCameraComponent>())
			{
				const FVector Dir = Cam->GetForwardVector();
				const FVector CamLoc = Cam->GetComponentLocation();
				const FVector Start = CamLoc + Dir * FMath::Max(0.0f, FVector::DotProduct(A->GetActorLocation() - CamLoc, Dir));
				FHitResult Hit;
				FCollisionQueryParams Params(SCENE_QUERY_STAT(DBDTestBeam), false, A);
				const bool bHit = H.GetWorld()->LineTraceSingleByChannel(Hit, Start, Start + Dir * 3000.0f, ECC_Visibility, Params);
				const FVector Rel = CamLoc - A->GetActorLocation();
				UE_LOG(LogTemp, Display, TEXT("DBDTest PILLAR beam line: camera %s from Auren, pitch %.1f (control %.1f), starts %.0f cm above his feet; hits %s (%s) %.0f cm on, %.0f cm above the ground"),
				       *Rel.ToCompactString(), Dir.Rotation().Pitch, A->GetControlRotation().Pitch,
				       Start.Z - (A->GetActorLocation().Z - A->GetSimpleCollisionHalfHeight()),
				       bHit && Hit.GetActor() ? *Hit.GetActor()->GetName() : TEXT("nothing"), bHit && Hit.GetComponent() ? *Hit.GetComponent()->GetName() : TEXT("-"),
				       bHit ? Hit.Distance : -1.0f, bHit ? Hit.ImpactPoint.Z - H.GroundAt(Hit.ImpactPoint.X, Hit.ImpactPoint.Y) : -1.0f);
			}
		} },
		{ TEXT("finale"), false, TEXT("finale=memory1|memory2|memory3|pure|elim  play that piece of the finale now"), [](FH& H, const FStep& S, AAurenCharacter*)
		{
			if (ADBDFinaleDirector* Finale = FindLastActor<ADBDFinaleDirector>(H.GetWorld())) { Finale->PlayForTest(S.Args); }
			else { UE_LOG(LogTemp, Display, TEXT("DBDTest FINALE %s: no director (the fight hasn't started)"), *S.Args); }
		} },
		{ TEXT("act"), false, TEXT("act=<label>                log the finale's act and Auren's death state"), [](FH& H, const FStep& S, AAurenCharacter* A) { H.LogAct(S.Args, A); } },
		{ TEXT("memory"), true, TEXT("memory=<MemoryId>          play that memory 3 m ahead, with a side camera on it"), [](FH& H, const FStep& S, AAurenCharacter* A) { H.PlayMemory(S.Args, A); } },
	};
	return Table;
}

// ---------------------------------------------------------------------------------------------------------------------

bool UDBDTestRun::ShouldCreateSubsystem(UObject* Outer) const
{
	return FString(FCommandLine::Get()).Contains(TEXT("-DBDTest="));
}

bool UDBDTestHarness::ShouldCreateSubsystem(UObject* Outer) const
{
	const UWorld* World = Cast<UWorld>(Outer);
	return World && World->IsGameWorld() && FString(FCommandLine::Get()).Contains(TEXT("-DBDTest="));
}

void UDBDTestHarness::StartWalk(AAurenCharacter* Auren, const FString& Args)
{
	TArray<FVector2D> Route;
	const TArray<float> F = TestArgFloats(Args);
	for (int32 i = 0; i + 1 < F.Num(); i += 2)
	{
		Route.Add(FVector2D(F[i], F[i + 1]) * 100.0f);
	}
	if (Route.Num() == 0)
	{
		const ADBDRegionActor* Region = FindLastActor<ADBDRegionActor>(GetWorld());
		if (Region && Region->GetDefinition()) Route = Region->GetDefinition()->Route;
	}
	UDBDTestRun* TestRun = GetWorld()->GetGameInstance()->GetSubsystem<UDBDTestRun>();
	if (TestRun && TestRun->bPlaythrough)
	{
		if (TestRun->RegionsWalked++ == 0) TestRun->StartSeconds = FPlatformTime::Seconds();
		UE_LOG(LogTemp, Display, TEXT("DBDTest PLAYTHROUGH region %d: %s, %.0f s into the run"), TestRun->RegionsWalked, *GetWorld()->GetMapName(), FPlatformTime::Seconds() - TestRun->StartSeconds);
	}
	Walker.Start(Auren, Route, Clock, Args.Contains(TEXT("careful")));
}

void UDBDTestHarness::FinishPlaythrough()
{
	if (QuitAt >= 0.0f) return;
	const UDBDTestRun* TestRun = GetWorld()->GetGameInstance()->GetSubsystem<UDBDTestRun>();
	UE_LOG(LogTemp, Display, TEXT("DBDTest PLAYTHROUGH DONE: back at the menu after %d regions, %.0f s"), TestRun ? TestRun->RegionsWalked : 0, TestRun ? FPlatformTime::Seconds() - TestRun->StartSeconds : 0.0);
	if (GEngine) GEngine->Exec(GetWorld(), TEXT("csvprofile stop"));
	QuitAt = Clock + 4.0f;
}

void UDBDTestHarness::Parse()
{
	bParsed = true;
	FString Script;
	FParse::Value(FCommandLine::Get(), TEXT("-DBDTest="), Script, false);
	Script = Script.TrimQuotes();
	TArray<FString> Parts;
	Script.ParseIntoArray(Parts, TEXT(";"), true);
	for (const FString& P : Parts)
	{
		FString TimeStr, Rest;
		if (!P.Split(TEXT(":"), &TimeStr, &Rest))
		{
			continue;
		}
		FStep S;
		S.Time = FCString::Atof(*TimeStr);
		if (!Rest.Split(TEXT("="), &S.Verb, &S.Args))
		{
			S.Verb = Rest;
		}
		S.Verb = S.Verb.TrimStartAndEnd().ToLower();
		Steps.Add(S);
	}
	Steps.StableSort([](const FStep& A, const FStep& B) { return A.Time < B.Time; });
	UE_LOG(LogTemp, Display, TEXT("DBDTest: %d steps"), Steps.Num());
}

AAurenCharacter* UDBDTestHarness::GetAuren() const
{
	APlayerController* PC = GetWorld() ? GetWorld()->GetFirstPlayerController() : nullptr;
	return PC ? Cast<AAurenCharacter>(PC->GetPawn()) : nullptr;
}

void UDBDTestHarness::Tick(float DeltaTime)
{
	if (!bParsed)
	{
		Parse();
	}
	AAurenCharacter* Auren = GetAuren();
	// Wait for Auren to spawn - unless this map spawns no pawn at all (the main menu).
	if (!Auren && !IsPawnlessMap(GetWorld()))
	{
		return;
	}
	if (Clock < 0.0f)
	{
		Clock = 0.0f;
	}
	Clock += DeltaTime;
	if (QuitAt >= 0.0f && Clock >= QuitAt)
	{
		FPlatformMisc::RequestExit(false);
		return;
	}

	// The menu again after a playthrough has been through the regions: the ending has played, the run is over.
	const UDBDTestRun* TestRun = GetWorld()->GetGameInstance()->GetSubsystem<UDBDTestRun>();
	if (TestRun && TestRun->bPlaythrough && TestRun->RegionsWalked > 0 && IsPawnlessMap(GetWorld()))
	{
		FinishPlaythrough();
		return;
	}

	for (FStep& S : Steps)
	{
		if (!S.bDone && Clock >= S.Time)
		{
			S.bDone = true;
			Run(S);
		}
	}

	// The fight has begun: the bot takes over from the walker (the walker is no fighter)
	if (Walker.IsRunning() && TestRun && TestRun->bPlaythrough && Auren && !bPlaythroughFight)
	{
		for (TActorIterator<ASorenCharacter> It(GetWorld()); It; ++It)
		{
			if (It->IsFighting())
			{
				Walker.Stop(Auren, TEXT("Soren's fight began"));
				UE_LOG(LogTemp, Display, TEXT("DBDTest PLAYTHROUGH: the fight has begun - the bot takes it"));
				Bot.Start(Auren, Clock, 1500.0f, true);
				bPlaythroughFight = true;
				break;
			}
		}
	}
	Walker.Tick(Auren, Clock, DeltaTime);
	if (Walker.ConsumeArrivedWithoutGate() && TestRun && TestRun->bPlaythrough && Auren)
	{
		const ADBDRegionActor* Region = FindLastActor<ADBDRegionActor>(GetWorld());
		if (Region && Region->GetDefinition() && Region->GetDefinition()->Gates.Num() > 0)
		{
			// the route ends at a gate, and it did not take him: that is the finding, and the run cannot go on
			UE_LOG(LogTemp, Warning, TEXT("DBDTest PLAYTHROUGH STOPPED: at the end of %s's route the gate did not take him"), *GetWorld()->GetMapName());
			if (GEngine) GEngine->Exec(GetWorld(), TEXT("csvprofile stop"));
			QuitAt = Clock + 3.0f;
		}
		else
		{
			UE_LOG(LogTemp, Display, TEXT("DBDTest PLAYTHROUGH: the route is done here and there is no gate - the bot takes the fight"));
			Bot.Start(Auren, Clock, 1500.0f, true);
			bPlaythroughFight = true;
		}
	}
	Bot.Tick(Auren, Clock, DeltaTime);

	// mouse=: one move per frame, as a real mouse sends them
	if (MouseFrames > 0 && FSlateApplication::IsInitialized())
	{
		--MouseFrames;
		const FVector2D Last = FSlateApplication::Get().GetCursorPos();
		const FVector2D Next = Last + MouseDelta;
		FPointerEvent Move(0, Next, Last, TSet<FKey>(), EKeys::Invalid, 0.0f, FModifierKeysState());
		FSlateApplication::Get().ProcessMouseMoveEvent(Move);
	}

	if (AxisRemaining > 0.0f)
	{
		AxisRemaining -= DeltaTime;
		APlayerController* PC = GetWorld()->GetFirstPlayerController();
		FViewport* Viewport = GEngine && GEngine->GameViewport ? GEngine->GameViewport->Viewport : nullptr;
		if (PC && AxisKey.IsValid())
		{
			PC->InputKey(FInputKeyEventArgs(Viewport, FInputDeviceId::CreateFromInternalId(0), AxisKey, AxisValue, DeltaTime, 1, FPlatformTime::Cycles64()));
		}
	}

	// Keys pressed with key= are released when their time is up.
	for (int32 i = HeldKeys.Num() - 1; i >= 0; --i)
	{
		HeldKeys[i].Remaining -= DeltaTime;
		if (HeldKeys[i].Remaining <= 0.0f)
		{
			if (FSlateApplication::IsInitialized()) FSlateApplication::Get().ProcessKeyUpEvent(FKeyEvent(HeldKeys[i].Key, FModifierKeysState(), 0, false, 0, 0));
			HeldKeys.RemoveAt(i);
		}
	}

	// Active walks (camera-space input).
	if (APlayerController* PC = Auren ? Auren->GetController<APlayerController>() : nullptr)
	{
		const FRotator Yaw(0.0f, PC->GetControlRotation().Yaw, 0.0f);
		const FVector Fwd = FRotationMatrix(Yaw).GetUnitAxis(EAxis::X);
		const FVector Right = FRotationMatrix(Yaw).GetUnitAxis(EAxis::Y);
		for (FMove& M : Moves)
		{
			Auren->AddMovementInput(Fwd, M.Axis.X);
			Auren->AddMovementInput(Right, M.Axis.Y);
			M.Remaining -= DeltaTime;
		}
		Moves.RemoveAll([](const FMove& M) { return M.Remaining <= 0.0f; });
	}
}

void UDBDTestHarness::Run(const FStep& Step)
{
	UE_LOG(LogTemp, Display, TEXT("DBDTest %.2f: %s %s"), Clock, *Step.Verb, *Step.Args);
	const FVerb* Verb = Verbs().FindByPredicate([&Step](const FVerb& V) { return Step.Verb == V.Name; });
	if (!Verb)
	{
		UE_LOG(LogTemp, Warning, TEXT("DBDTest: unknown verb '%s' (0:help lists them)"), *Step.Verb);
		return;
	}
	AAurenCharacter* Auren = GetAuren();
	if (Verb->bNeedsAuren && !Auren)
	{
		return;   // a map without Auren (the main menu) - the script runs again in the next level
	}
	Verb->Run(*this, Step, Auren);
}

// ---------------------------------------------------------------------------------------------------------------------
// Shared helpers

void UDBDTestHarness::ViewFrom(const FVector& Location, const FRotator& Rotation, float Fov)
{
	APlayerController* PC = GetWorld()->GetFirstPlayerController();
	if (!PC) return;
	if (!DebugCam.IsValid())
	{
		DebugCam = GetWorld()->SpawnActor<ACameraActor>(FVector::ZeroVector, FRotator::ZeroRotator);
	}
	if (ACameraActor* Cam = Cast<ACameraActor>(DebugCam.Get()))
	{
		Cam->SetActorLocationAndRotation(Location, Rotation);
		Cam->GetCameraComponent()->SetFieldOfView(Fov);
		PC->SetViewTarget(Cam);
	}
}

float UDBDTestHarness::GroundAt(float X, float Y, bool bEnsure) const
{
	ADBDRegionActor* Region = FindLastActor<ADBDRegionActor>(GetWorld());
	if (!Region) return 0.0f;
	if (bEnsure) Region->EnsureGroundAt(FVector(X, Y, 0.0f));
	return Region->GetGroundHeight(X, Y);
}

// ---------------------------------------------------------------------------------------------------------------------
// The larger verbs

void UDBDTestHarness::LogState(const FString& Tag, AAurenCharacter* Auren)
{
	const ADBDRegionActor* Region = FindLastActor<ADBDRegionActor>(GetWorld());
	const double Now = FPlatformTime::Seconds();
	const uint64 Frame = GFrameCounter;
	const double Fps = LastLogTime > 0.0 ? (Frame - LastLogFrame) / FMath::Max(Now - LastLogTime, 1e-3) : 0.0;
	LastLogTime = Now;
	LastLogFrame = Frame;
	const FVector P = Auren->GetActorLocation();
	const APlayerController* PC = GetWorld()->GetFirstPlayerController();
	const FRotator View = PC && PC->PlayerCameraManager ? PC->PlayerCameraManager->GetCameraRotation() : FRotator::ZeroRotator;
	UE_LOG(LogTemp, Display, TEXT("DBDTest LOG %s: pos=(%.0f,%.0f,%.0f) speed=%.0f chunks=%d fps=%.1f falling=%d light=%.2f view=(%.2f,%.2f) ctrl=(%.2f,%.2f)"), *Tag, P.X, P.Y, P.Z,
	       Auren->GetVelocity().Size2D(), Region ? Region->GetLoadedChunkCount() : 0, Fps, Auren->GetCharacterMovement()->IsFalling() ? 1 : 0,
	       Auren->DawnLight ? Auren->DawnLight->CurrentLight : -1.0f, View.Pitch, View.Yaw, PC ? PC->GetControlRotation().Pitch : 0.0f, PC ? PC->GetControlRotation().Yaw : 0.0f);
}

void UDBDTestHarness::LogBoss(const FString& Tag, AAurenCharacter* Auren)
{
	ASorenCharacter* Boss = FindLastActor<ASorenCharacter>(GetWorld());
	if (!Boss)
	{
		UE_LOG(LogTemp, Display, TEXT("DBDTest BOSS %s: no Soren"), *Tag);
		return;
	}
	int32 Lurkers = 0, Lit = 0, AllPillars = 0;
	float NearestLurker = -1.0f;
	for (TActorIterator<ALurkerCharacter> It(GetWorld()); It; ++It)
	{
		if (!It->IsAlive()) continue;
		++Lurkers;
		const float D = Auren ? FVector::Dist2D(It->GetActorLocation(), Auren->GetActorLocation()) : -1.0f;
		if (NearestLurker < 0.0f || D < NearestLurker) NearestLurker = D;
	}
	for (TActorIterator<ADBDArenaPillar> It(GetWorld()); It; ++It) { ++AllPillars; if (It->IsLit()) ++Lit; }
	const FVector A = Auren ? Auren->GetActorLocation() : FVector::ZeroVector;
	UE_LOG(LogTemp, Display, TEXT("DBDTest BOSS %s: nearestLurker=%.0f sorenHasController=%d soren=%s auren=%s sorenMode=%d"), *Tag, NearestLurker,
	       Boss->GetController() != nullptr, *Boss->GetActorLocation().ToCompactString(), Auren ? *A.ToCompactString() : TEXT("-"),
	       int32(Boss->GetCharacterMovement()->MovementMode));
	UE_LOG(LogTemp, Display, TEXT("DBDTest BOSS %s: phase=%s(%d) hp=%.0f/%.0f dist=%.0f lurkers=%d pillars=%d/%d light=%.2f aurenDeaths=%d auren=(%.0f,%.0f)"),
	       *Tag, *UEnum::GetValueAsString(Boss->Phase), Boss->GetPhaseNumber(), Boss->CurrentHealth, Boss->MaxHealth,
	       Auren ? FVector::Dist2D(A, Boss->GetActorLocation()) : -1.0f, Lurkers, Lit, AllPillars,
	       Auren && Auren->DawnLight ? Auren->DawnLight->CurrentLight : -1.0f,
	       Auren && Auren->GetDeathSystem() ? Auren->GetDeathSystem()->DeathCount : -1, A.X, A.Y);
}

void UDBDTestHarness::LogAct(const FString& Tag, AAurenCharacter* Auren)
{
	const ADBDFinaleDirector* Finale = FindLastActor<ADBDFinaleDirector>(GetWorld());
	if (!Finale)
	{
		UE_LOG(LogTemp, Display, TEXT("DBDTest FINALE %s: no director (the fight hasn't started)"), *Tag);
		return;
	}
	const ASorenCharacter* Boss = FindLastActor<ASorenCharacter>(GetWorld());
	UE_LOG(LogTemp, Display, TEXT("DBDTest ACT %s: act=%s soren=%s hidden=%d aurenState=%s latched=%d resurrect=%d"), *Tag, *Finale->GetCurrentAct().ToString(),
	       Boss ? *UEnum::GetValueAsString(Boss->Phase) : TEXT("-"), Boss ? int32(Boss->IsHidden()) : -1,
	       Auren && Auren->GetDeathSystem() ? *UEnum::GetValueAsString(Auren->GetDeathSystem()->DeathState) : TEXT("-"),
	       Auren && Auren->NativeAnim ? int32(Auren->NativeAnim->IsLatchedDead()) : -1,
	       Auren && Auren->NativeAnim ? int32(Auren->NativeAnim->IsPlaying(TEXT("Resurrect"))) : -1);

	// Where the view is, and how far from each of the two (to judge a cutscene's framing).
	const APlayerController* PC = GetWorld()->GetFirstPlayerController();
	if (PC && PC->PlayerCameraManager)
	{
		const FVector Cam = PC->PlayerCameraManager->GetCameraLocation();
		UE_LOG(LogTemp, Display, TEXT("DBDTest ACT %s: camera=%s fov=%.0f toSoren=%.0f toAuren=%.0f"), *Tag, *Cam.ToCompactString(), PC->PlayerCameraManager->GetFOVAngle(),
		       Boss ? FVector::Dist(Cam, Boss->GetActorLocation()) : -1.0f, Auren ? FVector::Dist(Cam, Auren->GetActorLocation()) : -1.0f);
	}
}

void UDBDTestHarness::PlayMemory(const FString& MemoryId, AAurenCharacter* Auren)
{
	// The memory plays 3 m in front of Auren, facing him (a stage for the camera to see) ...
	const FVector Fwd = Auren->GetActorForwardVector();
	ADBDMemoryVignette* Vig = GetWorld()->SpawnActor<ADBDMemoryVignette>(ADBDMemoryVignette::StaticClass(), Auren->GetActorLocation(), FRotator::ZeroRotator);
	if (!Vig) return;
	Vig->MemoryId = *MemoryId;
	Vig->BeatId = *(TEXT("Test.") + MemoryId);
	Vig->bFixedStage = true;
	Vig->StageYaw = Auren->GetActorRotation().Yaw;
	Vig->StageOffset = Fwd * 300.0f;
	Vig->PlayNow();

	// ... with a camera beside the stage, level with the figures, so the staging can be judged.
	const FVector Look = Auren->GetActorLocation() + Fwd * 400.0f + FVector(0, 0, 100.0f);
	const FVector Loc = Look - Auren->GetActorRightVector() * 520.0f + FVector(0, 0, 40.0f);
	ViewFrom(Loc, (Look - Loc).Rotation(), 60.0f);
}

void UDBDTestHarness::FrameCutsceneFigures(float BehindCm, AAurenCharacter* Auren)
{
	// Where the player would be (Auren's eye, pulled back), looking at the middle of the cutscene figures.
	FVector Sum = FVector::ZeroVector;
	int32 N = 0;
	for (TActorIterator<ADBDCutsceneFigure> It(GetWorld()); It; ++It) { Sum += It->GetActorLocation(); ++N; }
	if (N == 0) return;
	const FVector Mid = Sum / N + FVector(0, 0, 90.0f);
	const FVector Eye = Auren->GetActorLocation() + FVector(0, 0, 80.0f);
	const FVector Loc = Eye + (Eye - Mid).GetSafeNormal2D() * BehindCm;
	ViewFrom(Loc, (Mid - Loc).Rotation(), 70.0f);
	UE_LOG(LogTemp, Display, TEXT("DBDTest camfigs: %d figures, mid %s, Auren %s"), N, *Mid.ToCompactString(), *Auren->GetActorLocation().ToCompactString());
}

void UDBDTestHarness::FreeCamera(const FString& Args, bool bAboveGround, AAurenCharacter* Auren)
{
	if (Args == TEXT("off"))
	{
		APlayerController* PC = GetWorld()->GetFirstPlayerController();
		if (PC && Auren) PC->SetViewTarget(Auren);
		return;
	}
	const TArray<float> F = TestArgFloats(Args);
	if (F.Num() < 5) return;
	const float X = F[0] * 100.0f, Y = F[1] * 100.0f;
	const float Z = F[2] * 100.0f + (bAboveGround ? GroundAt(X, Y) : 0.0f);
	ViewFrom(FVector(X, Y, Z), FRotator(F[4], F[3], 0.0f), TestArg(F, 5, 70.0f));
}

void UDBDTestHarness::Spawn(const FString& Args)
{
	AAurenCharacter* Auren = GetAuren();
	if (!Auren)
	{
		return;
	}
	FString Kind, Where;
	if (!Args.Split(TEXT("@"), &Kind, &Where))
	{
		Kind = Args;
		Where = TEXT("500");
	}
	const TArray<float> W = TestArgFloats(Where);
	const float Dist = TestArg(W, 0, 500.0f);
	const float Side = TestArg(W, 1, 0.0f);

	const TCHAR* Path = TEXT("/Game/Characters/Lurker/BP_Lurker.BP_Lurker_C");
	const FString K = Kind.ToLower();
	if (K.Contains(TEXT("corrupt"))) { Path = TEXT("/Game/Characters/Corrupt/BP_Corrupt.BP_Corrupt_C"); }
	if (K.Contains(TEXT("soren"))) { Path = TEXT("/Game/Characters/Soren/BP_Soren.BP_Soren_C"); }
	UClass* Class = LoadClass<AActor>(nullptr, Path);
	if (!Class)
	{
		UE_LOG(LogTemp, Warning, TEXT("DBDTest: cannot load %s"), Path);
		return;
	}
	const FVector Loc = Auren->GetActorLocation() + Auren->GetActorForwardVector() * Dist + Auren->GetActorRightVector() * Side + FVector(0, 0, 40);
	const FTransform Xf(FRotator(0, (Auren->GetActorLocation() - Loc).Rotation().Yaw, 0), Loc);
	AActor* Actor = GetWorld()->SpawnActorDeferred<AActor>(Class, Xf, nullptr, nullptr, ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn);
	if (!Actor)
	{
		return;
	}
	ALurkerCharacter* Lurker = Cast<ALurkerCharacter>(Actor);
	if (Lurker && K.Contains(TEXT("spitter"))) { Lurker->bSpitter = true; }
	ACorruptCharacter* Corrupt = Cast<ACorruptCharacter>(Actor);
	if (Corrupt && K.Contains(TEXT("kneel"))) { Corrupt->bStartKneeling = true; }
	Actor->FinishSpawning(Xf);
	Spawned = Actor;
}

void UDBDTestHarness::Enemy(const FString& Verb)
{
	AActor* E = Spawned.Get();
	AAurenCharacter* Auren = GetAuren();
	if (!E)
	{
		return;
	}
	ACorruptCharacter* Corrupt = Cast<ACorruptCharacter>(E);
	ASorenCharacter* Soren = Cast<ASorenCharacter>(E);
	ADBDCharacterBase* Char = Cast<ADBDCharacterBase>(E);
	if (Verb == TEXT("attack"))
	{
		if (Corrupt) { Corrupt->PlayAttackAnimation(); }
		else if (Soren) { Soren->PlayStrikeAnimation(); }
		else if (AEnemyCharacterBase* En = Cast<AEnemyCharacterBase>(E)) { if (En->NativeAnim) { En->NativeAnim->PlayClip(TEXT("Attack")); } }
	}
	else if (Verb == TEXT("hit") && Char) { Char->ApplyDamage(2.0f, Auren, TEXT("Test")); }
	else if (Verb == TEXT("kill") && Char)
	{
		Char->ApplyDamage(10000.0f, Auren, TEXT("Pulse"));
		UE_LOG(LogTemp, Display, TEXT("DBDTest: kill -> health %.1f alive=%d"), Char->CurrentHealth, Char->IsAlive() ? 1 : 0);
	}
	else if (Verb == TEXT("purify") && Corrupt) { Corrupt->SetBeingBeamed(true); Corrupt->ApplyDamage(10000.0f, Auren, TEXT("Beam")); }
	else if (Soren && Verb == TEXT("strike")) { Soren->PlayStrikeAnimation(); }
	else if (Soren && Verb == TEXT("wrath")) { Soren->PlayWrathAnimation(); }
	else if (Soren && Verb == TEXT("kneel")) { Soren->PlayKneelAnimation(); }
	else if (Soren && Verb == TEXT("watch")) { Soren->SetWatching(true); }
	else if (Soren && Verb == TEXT("idle")) { Soren->SetWatching(false); }
	else if (Soren && Verb == TEXT("finish"))
	{
		if (Soren->NativeAnim) { Soren->NativeAnim->PlayClip(TEXT("Finishing")); }
	}
}
