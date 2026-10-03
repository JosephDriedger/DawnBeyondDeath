#include "Game/DBDTestHarness.h"
#include "Game/DBDCutscene.h"

#include "Anim/DBDAnimInstance.h"
#include "Characters/AurenCharacter.h"
#include "Abilities/PulseAbility.h"
#include "Characters/CorruptCharacter.h"
#include "Characters/LurkerCharacter.h"
#include "Characters/SorenCharacter.h"
#include "Components/DeathSystemComponent.h"
#include "World/DBDArenaPillar.h"
#include "Camera/CameraActor.h"
#include "Camera/CameraComponent.h"
#include "Engine/Engine.h"
#include "EngineUtils.h"
#include "Abilities/BeamAbility.h"
#include "Abilities/LightStepAbility.h"
#include "Actors/ShrineActor.h"
#include "Components/DawnLightComponent.h"
#include "Game/DBDFinale.h"
#include "Game/DBDGameInstance.h"
#include "Game/DBDMemories.h"
#include "Game/DBDHUD.h"
#include "Interfaces/Interactable.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/PlayerController.h"
#include "World/DBDRegionActor.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "HAL/PlatformMisc.h"
#include "Misc/CommandLine.h"
#include "Misc/Paths.h"
#include "UnrealClient.h"

bool UDBDTestHarness::ShouldCreateSubsystem(UObject* Outer) const
{
	const UWorld* World = Cast<UWorld>(Outer);
	return World && World->IsGameWorld() && FString(FCommandLine::Get()).Contains(TEXT("-DBDTest="));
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
	const AGameModeBase* GM = GetWorld() ? GetWorld()->GetAuthGameMode() : nullptr;
	const bool bPawnlessMap = GM && !GM->DefaultPawnClass;
	if (!Auren && !bPawnlessMap)
	{
		return;
	}
	if (Clock < 0.0f)
	{
		Clock = 0.0f;
	}
	Clock += DeltaTime;

	for (FStep& S : Steps)
	{
		if (!S.bDone && Clock >= S.Time)
		{
			S.bDone = true;
			Run(S);
		}
	}

	if (BotUntil >= 0.0f)
	{
		BotTick(Auren, DeltaTime);
	}

	// active walks (camera-space input)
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

void UDBDTestHarness::BotTick(AAurenCharacter* Auren, float DeltaTime)
{
	if (!Auren || !Auren->DawnLight || !Auren->GetDeathSystem()) return;
	UWorld* World = GetWorld();

	if (BotUntil > 0.0f && Clock >= BotUntil)
	{
		BotFinish(Auren);
		BotUntil = -1.0f;
		return;
	}

	// Defender: find the nearest living enemy.
	ADBDCharacterBase* Nearest = nullptr;
	float NearestD = TNumericLimits<float>::Max();
	ACorruptCharacter* NearCorrupt = nullptr;
	float NearCorruptD = TNumericLimits<float>::Max();
	for (TActorIterator<ADBDCharacterBase> It(World); It; ++It)
	{
		ADBDCharacterBase* C = *It;
		if (C == Auren || C->IsA<ASorenCharacter>()) continue;
		const float D = FVector::Dist(C->GetActorLocation(), Auren->GetActorLocation());
		if (D > 4000.0f) continue;
		if (!BotSeen.Contains(C)) { BotSeen.Add(C); ++BotEnemiesSeen; }
		if (!C->IsAlive())
		{
			if (!BotDead.Contains(C)) { BotDead.Add(C); ++BotKills; }
			continue;
		}
		if (D < NearestD) { NearestD = D; Nearest = C; }
		if (ACorruptCharacter* Cr = Cast<ACorruptCharacter>(C)) { if (D < NearCorruptD) { NearCorruptD = D; NearCorrupt = Cr; } }
	}

	BotStepCooldown -= DeltaTime;
	ASorenCharacter* Duel = nullptr;
	if (bBotDuel)
	{
		for (TActorIterator<ASorenCharacter> It(World); It; ++It) { if (It->IsFighting()) Duel = *It; }
	}
	if (Duel && Auren->GetDeathSystem()->IsAlive())
	{
		APlayerController* PC = Auren->GetController<APlayerController>();
		const FVector ToS = Duel->GetActorLocation() - Auren->GetActorLocation();
		const float Dist = ToS.Size2D();

		// Out of Light: fall back to the nearest lit pillar (holy ground) and stand there until recharged.
		const float LightNow = Auren->DawnLight->CurrentLight;
		if (LightNow < 0.30f) bBotRecharging = true;
		if (LightNow > 0.85f) bBotRecharging = false;
		if (bBotRecharging)
		{
			ADBDArenaPillar* Best = nullptr;
			float BestD = TNumericLimits<float>::Max();
			for (TActorIterator<ADBDArenaPillar> It(World); It; ++It)
			{
				if (!It->IsLit()) continue;
				const float D = FVector::Dist2D(It->GetActorLocation(), Auren->GetActorLocation());
				if (D < BestD) { BestD = D; Best = *It; }
			}
			if (Best && BestD > 150.0f)
			{
				Auren->AddMovementInput((Best->GetActorLocation() - Auren->GetActorLocation()).GetSafeNormal2D(), 1.0f);
			}
			Auren->BeamStop();
			if (Dist < 520.0f && Auren->Pulse) Auren->Pulse->ActivatePulse();
			return;
		}

		if (PC) PC->SetControlRotation(((Duel->GetActorLocation() + FVector(0.0f, 0.0f, 20.0f)) - (Auren->GetActorLocation() + FVector(0.0f, 0.0f, 60.0f))).Rotation());   // yaw and pitch, so the Beam finds him
		const FVector Dir = ToS.GetSafeNormal2D();
		if (Dist > 520.0f) Auren->AddMovementInput(Dir, 1.0f);
		else if (Dist < 300.0f) Auren->AddMovementInput(-Dir, 1.0f);
		if (Dist < 260.0f && BotStepCooldown <= 0.0f && Auren->HasAbility(EDBDAbility::LightStep))
		{
			Auren->ActivateLightStep();
			BotStepCooldown = 3.0f;
		}
		if (Dist < 1100.0f && Auren->HasAbility(EDBDAbility::Beam) && Auren->DawnLight->CurrentLight > 0.30f)
		{
			Auren->BeamStart();   // the Beam while there is Light to spend
		}
		else
		{
			Auren->BeamStop();
			if (Dist < 520.0f && Auren->Pulse && Auren->Pulse->ActivatePulse()) ++BotPulses;
		}
	}

	if (!Duel && Auren->GetDeathSystem()->IsAlive())
	{
		APlayerController* PC = Auren->GetController<APlayerController>();
		const bool bBeamOnCorrupt = NearCorrupt && NearCorruptD < 1100.0f && Auren->HasAbility(EDBDAbility::Beam) && (!Nearest || Nearest == NearCorrupt || NearestD > 450.0f);
		if (bBeamOnCorrupt && PC)
		{
			const FVector Eye = Auren->GetActorLocation() + FVector(0, 0, 60.0f);
			PC->SetControlRotation((NearCorrupt->GetActorLocation() + FVector(0, 0, 60.0f) - Eye).Rotation());
			Auren->BeamStart();
		}
		else
		{
			Auren->BeamStop();
			if (Nearest && NearestD < 520.0f && Auren->Pulse)
			{
				Auren->ActivatePulse();
				++BotPulses;
			}
		}
	}

	BotMinHealth = FMath::Min(BotMinHealth, Auren->CurrentHealth);
	BotMinLight = FMath::Min(BotMinLight, Auren->DawnLight->CurrentLight);
	if (Auren->CurrentHealth < BotLastHealth) BotDamageTaken += BotLastHealth - Auren->CurrentHealth;
	BotLastHealth = Auren->CurrentHealth;

	if (Clock >= BotNextLog)
	{
		BotNextLog = Clock + 5.0f;
		if (Duel) UE_LOG(LogTemp, Display, TEXT("DBDTest DUEL soren hp=%.0f/%.0f phase=%d dist=%.0f pulses=%d"), Duel->CurrentHealth, Duel->MaxHealth, Duel->GetPhaseNumber(), FVector::Dist2D(Duel->GetActorLocation(), Auren->GetActorLocation()), BotPulses);
		UE_LOG(LogTemp, Display, TEXT("DBDTest BOT t=%.0f health=%.0f light=%.2f enemies=%d killed=%d nearest=%.0f deaths=%d"), Clock - BotStart, Auren->CurrentHealth,
		       Auren->DawnLight->CurrentLight, BotEnemiesSeen, BotKills, NearestD < 1e8f ? NearestD : -1.0f,
		       Auren->GetDeathSystem()->DeathCount - BotDeaths0);
	}
}

void UDBDTestHarness::BotFinish(AAurenCharacter* Auren)
{
	UE_LOG(LogTemp, Display, TEXT("DBDTest BOT SUMMARY: seconds=%.0f seen=%d killed=%d pulses=%d damageTaken=%.0f minHealth=%.0f deaths=%d light %.2f -> %.2f (min %.2f)"),
	       Clock - BotStart, BotEnemiesSeen, BotKills, BotPulses, BotDamageTaken, BotMinHealth,
	       Auren->GetDeathSystem()->DeathCount - BotDeaths0, BotLightStart, Auren->DawnLight->CurrentLight, BotMinLight);
}

static TArray<float> Floats(const FString& Args)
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

void UDBDTestHarness::Run(const FStep& Step)
{
	AAurenCharacter* Auren = GetAuren();
	const FString& V = Step.Verb;
	UE_LOG(LogTemp, Display, TEXT("DBDTest %.2f: %s %s"), Clock, *V, *Step.Args);

	if (V == TEXT("shot") || V == TEXT("shotui"))
	{
		const FString Path = FPaths::ProjectSavedDir() / TEXT("Screenshots") / (TEXT("DBD_") + Step.Args + TEXT(".png"));
		FScreenshotRequest::RequestScreenshot(Path, V == TEXT("shotui"), false);
	}
	else if (V == TEXT("quit"))
	{
		FPlatformMisc::RequestExit(false);
	}
	else if (V == TEXT("boss") || V == TEXT("bossdmg"))
	{
		ASorenCharacter* Boss = nullptr;
		for (TActorIterator<ASorenCharacter> It(GetWorld()); It; ++It) { Boss = *It; }
		if (!Boss)
		{
			UE_LOG(LogTemp, Display, TEXT("DBDTest BOSS %s: no Soren"), *Step.Args);
		}
		else if (V == TEXT("bossdmg"))
		{
			Boss->ApplyDamage(Boss->MaxHealth * FCString::Atof(*Step.Args), Auren, TEXT("Test"));
		}
		else
		{
			int32 Lurkers = 0, Lit = 0, AllPillars = 0;
			float NearestLurker = -1.0f;
			for (TActorIterator<ALurkerCharacter> It(GetWorld()); It; ++It)
			{
				if (!It->IsAlive()) continue;
				++Lurkers;
				const float D = Auren ? FVector::Dist2D(It->GetActorLocation(), Auren->GetActorLocation()) : -1.0f;
				if (NearestLurker < 0.0f || D < NearestLurker) NearestLurker = D;
			}
			UE_LOG(LogTemp, Display, TEXT("DBDTest BOSS %s: nearestLurker=%.0f sorenHasController=%d soren=%s auren=%s sorenMode=%d"), *Step.Args, NearestLurker,
			       Boss->GetController() != nullptr, *Boss->GetActorLocation().ToCompactString(), Auren ? *Auren->GetActorLocation().ToCompactString() : TEXT("-"),
			       int32(Boss->GetCharacterMovement()->MovementMode));
			for (TActorIterator<ADBDArenaPillar> It(GetWorld()); It; ++It) { ++AllPillars; if (It->IsLit()) ++Lit; }
			const FVector A = Auren ? Auren->GetActorLocation() : FVector::ZeroVector;
			UE_LOG(LogTemp, Display, TEXT("DBDTest BOSS %s: phase=%s(%d) hp=%.0f/%.0f dist=%.0f lurkers=%d pillars=%d/%d light=%.2f aurenDeaths=%d auren=(%.0f,%.0f)"),
			       *Step.Args, *UEnum::GetValueAsString(Boss->Phase), Boss->GetPhaseNumber(), Boss->CurrentHealth, Boss->MaxHealth,
			       Auren ? FVector::Dist2D(A, Boss->GetActorLocation()) : -1.0f, Lurkers, Lit, AllPillars,
			       Auren && Auren->DawnLight ? Auren->DawnLight->CurrentLight : -1.0f,
			       Auren && Auren->GetDeathSystem() ? Auren->GetDeathSystem()->DeathCount : -1, A.X, A.Y);
		}
	}
	else if (V == TEXT("finale") || V == TEXT("act"))
	{
		// finale=memory1|memory2|memory3|pure|elim plays that piece now; act=<tag> logs what's on screen.
		ADBDFinaleDirector* Finale = nullptr;
		for (TActorIterator<ADBDFinaleDirector> It(GetWorld()); It; ++It) { Finale = *It; }
		if (!Finale)
		{
			UE_LOG(LogTemp, Display, TEXT("DBDTest FINALE %s: no director (the fight hasn't started)"), *Step.Args);
		}
		else if (V == TEXT("finale"))
		{
			Finale->PlayForTest(Step.Args);
		}
		else
		{
			ASorenCharacter* Boss = nullptr;
			for (TActorIterator<ASorenCharacter> It(GetWorld()); It; ++It) { Boss = *It; }
			UE_LOG(LogTemp, Display, TEXT("DBDTest ACT %s: act=%s soren=%s hidden=%d aurenState=%s latched=%d resurrect=%d"), *Step.Args, *Finale->GetCurrentAct().ToString(),
			       Boss ? *UEnum::GetValueAsString(Boss->Phase) : TEXT("-"), Boss ? int32(Boss->IsHidden()) : -1,
			       Auren && Auren->GetDeathSystem() ? *UEnum::GetValueAsString(Auren->GetDeathSystem()->DeathState) : TEXT("-"),
			       Auren && Auren->NativeAnim ? int32(Auren->NativeAnim->IsLatchedDead()) : -1,
			       Auren && Auren->NativeAnim ? int32(Auren->NativeAnim->IsPlaying(TEXT("Resurrect"))) : -1);
		}
	}
	else if (V == TEXT("memory") && Auren)
	{
		// memory=<MemoryId>: plays that memory 3 m in front of Auren, facing him (a stage for the camera to see).
		ADBDMemoryVignette* Vig = GetWorld()->SpawnActor<ADBDMemoryVignette>(ADBDMemoryVignette::StaticClass(), Auren->GetActorLocation(), FRotator::ZeroRotator);
		if (Vig)
		{
			Vig->MemoryId = *Step.Args;
			Vig->BeatId = *(TEXT("Test.") + Step.Args);
			Vig->bFixedStage = true;
			Vig->StageYaw = Auren->GetActorRotation().Yaw;
			Vig->StageOffset = Auren->GetActorForwardVector() * 300.0f;
			Vig->PlayNow();

			// ... and a camera beside the stage, level with the figures, so the staging can be judged.
			const FVector Origin = Auren->GetActorLocation() + Auren->GetActorForwardVector() * 300.0f;
			const FVector Look = Origin + Auren->GetActorForwardVector() * 100.0f + FVector(0, 0, 100.0f);
			const FVector Loc = Look - Auren->GetActorRightVector() * 520.0f + FVector(0, 0, 40.0f);
			if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
			{
				if (!DebugCam.IsValid()) { DebugCam = GetWorld()->SpawnActor<ACameraActor>(FVector::ZeroVector, FRotator::ZeroRotator); }
				if (ACameraActor* Cam = Cast<ACameraActor>(DebugCam.Get()))
				{
					Cam->SetActorLocationAndRotation(Loc, (Look - Loc).Rotation());
					Cam->GetCameraComponent()->SetFieldOfView(60.0f);
					PC->SetViewTarget(Cam);
				}
			}
		}
	}
	else if (V == TEXT("camfigs") && Auren)
	{
		// camfigs=<behindCm>: a camera where the player would be (his eye, pulled back that far), looking at the cutscene figures.
		FVector Sum = FVector::ZeroVector; int32 N = 0;
		for (TActorIterator<ADBDCutsceneFigure> It(GetWorld()); It; ++It) { Sum += It->GetActorLocation(); ++N; }
		APlayerController* PC = GetWorld()->GetFirstPlayerController();
		if (N > 0 && PC)
		{
			const FVector Mid = Sum / N + FVector(0, 0, 90.0f);
			const FVector Eye = Auren->GetActorLocation() + FVector(0, 0, 80.0f);
			FVector Dir = (Eye - Mid); Dir.Z = 0; Dir.Normalize();
			const FVector Loc = Eye + Dir * FCString::Atof(*Step.Args);
			if (!DebugCam.IsValid()) { DebugCam = GetWorld()->SpawnActor<ACameraActor>(FVector::ZeroVector, FRotator::ZeroRotator); }
			if (ACameraActor* Cam = Cast<ACameraActor>(DebugCam.Get()))
			{
				Cam->SetActorLocationAndRotation(Loc, (Mid - Loc).Rotation());
				Cam->GetCameraComponent()->SetFieldOfView(70.0f);
				PC->SetViewTarget(Cam);
			}
			UE_LOG(LogTemp, Display, TEXT("DBDTest camfigs: %d figures, mid %s, Auren %s"), N, *Mid.ToCompactString(), *Auren->GetActorLocation().ToCompactString());
		}
	}
	else if (V == TEXT("exec") && Auren)
	{
		// exec=<console command>, "_" standing for spaces, run as the player (e.g. exec=DBDTp_10_-1380)
		if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
		{
			const FString Cmd = Step.Args.Replace(TEXT("_"), TEXT(" "));   // spaces cannot travel through the command line
			const bool bOk = PC->ConsoleCommand(Cmd, false).Len() >= 0;
			UE_LOG(LogTemp, Display, TEXT("DBDTest EXEC '%s' ran=%d"), *Cmd, bOk ? 1 : 0);
		}
	}
	else if ((V == TEXT("bot") || V == TEXT("botduel")) && Auren)
	{
		bBotDuel = V == TEXT("botduel");
		BotStart = Clock;
		BotUntil = Clock + FCString::Atof(*Step.Args);
		BotNextLog = Clock;
		BotMinHealth = Auren->CurrentHealth;
		BotMinLight = Auren->DawnLight ? Auren->DawnLight->CurrentLight : 0.0f;
		BotLightStart = BotMinLight;
		BotHealthStart = Auren->CurrentHealth;
		BotLastHealth = Auren->CurrentHealth;
		BotDamageTaken = 0.0f;
		BotPulses = 0; BotKills = 0; BotEnemiesSeen = 0;
		BotSeen.Reset(); BotDead.Reset();
		BotDeaths0 = Auren->GetDeathSystem() ? Auren->GetDeathSystem()->DeathCount : 0;
	}
	else if (V == TEXT("unlock") && Auren)
	{
		// unlock=beam|lightstep|sanctum  (silently - a fight test should not depend on having walked the road)
		if (UDBDGameInstance* GI = Cast<UDBDGameInstance>(GetWorld()->GetGameInstance()))
		{
			const FString A = Step.Args.ToLower();
			if (A.Contains(TEXT("beam"))) GI->UnlockAbility(EDBDAbility::Beam, false);
			if (A.Contains(TEXT("lightstep"))) GI->UnlockAbility(EDBDAbility::LightStep, false);
			if (A.Contains(TEXT("sanctum"))) GI->UnlockAbility(EDBDAbility::Sanctum, false);
		}
	}
	else if (V == TEXT("interact") && Auren)
	{
		// What the E key would do: whatever Auren is facing.
		AActor* Target = Auren->GetInteractTarget();
		UE_LOG(LogTemp, Display, TEXT("DBDTest INTERACT target=%s"), Target ? *Target->GetName() : TEXT("none"));
		if (Target) IInteractable::Execute_OnInteract(Target, Auren);
	}
	else if (V == TEXT("mercy"))
	{
		// mercy=<purified>,<destroyed>: sets the run's counts (decides the ending).
		FString P, D;
		Step.Args.Split(TEXT(","), &P, &D);
		if (UDBDGameInstance* GI = Cast<UDBDGameInstance>(GetWorld()->GetGameInstance()))
		{
			for (int32 i = 0; i < FCString::Atoi(*P); ++i) GI->RegisterCorruptPurified();
			for (int32 i = 0; i < FCString::Atoi(*D); ++i) GI->RegisterCorruptDestroyed();
			UE_LOG(LogTemp, Display, TEXT("DBDTest: mercy purified=%d destroyed=%d merciful=%d"), GI->GetPurifiedCount(), GI->GetDestroyedCount(), int32(GI->IsMercifulRun()));
		}
	}
	else if (Auren && V == TEXT("aim"))
	{
		// aim=soren, or aim=<x>,<y>,<z above ground> in metres: turns Auren's view (and so Beam) at it.
		FVector Target = FVector::ZeroVector;
		if (Step.Args == TEXT("soren"))
		{
			for (TActorIterator<ASorenCharacter> It(GetWorld()); It; ++It) { Target = It->GetActorLocation(); }
		}
		else
		{
			const TArray<float> F = Floats(Step.Args);
			Target = FVector(F.IsValidIndex(0) ? F[0] * 100.0f : 0.0f, F.IsValidIndex(1) ? F[1] * 100.0f : 0.0f, 0.0f);
			for (TActorIterator<ADBDRegionActor> It(GetWorld()); It; ++It) { Target.Z = It->GetGroundHeight(Target.X, Target.Y); }
			Target.Z += F.IsValidIndex(2) ? F[2] * 100.0f : 0.0f;
		}
		if (APlayerController* PC = Auren->GetController<APlayerController>())
		{
			PC->SetControlRotation((Target - (Auren->GetActorLocation() + FVector(0.0f, 0.0f, 64.0f))).Rotation());
		}
	}
	else if (Auren && V == TEXT("light") && Auren->DawnLight) { Auren->DawnLight->RestoreLight(FCString::Atof(*Step.Args)); }
	else if (Auren && V == TEXT("lightstep")) { Auren->ActivateLightStep(); }
	else if (Auren && V == TEXT("sanctum")) { Auren->ActivateSanctum(); }
	else if (V == TEXT("abilities") && Auren)
	{
		const UDBDGameInstance* GI = Cast<UDBDGameInstance>(GetWorld()->GetGameInstance());
		FString Have;
		for (EDBDAbility A : {EDBDAbility::Pulse, EDBDAbility::Beam, EDBDAbility::LightStep, EDBDAbility::Sanctum})
		{
			if (Auren->HasAbility(A)) Have += DBDAbility::DisplayName(A).ToString() + TEXT(" ");
		}
		UE_LOG(LogTemp, Display, TEXT("DBDTest ABILITIES %s: [%s] beamActive=%d stepping=%d atShrine=%d light=%.2f purified=%d destroyed=%d"),
		       *Step.Args, *Have, Auren->Beam && Auren->Beam->bBeamActive, Auren->LightStep && Auren->LightStep->IsStepping(),
		       Auren->DawnLight && Auren->DawnLight->bIsAtShrine, Auren->DawnLight ? Auren->DawnLight->CurrentLight : -1.0f,
		       GI ? GI->GetPurifiedCount() : -1, GI ? GI->GetDestroyedCount() : -1);
	}
	else if (V == TEXT("shrine") && Auren)
	{
		// Interact with the nearest shrine, exactly as pressing E in front of it would.
		AShrineActor* Nearest = nullptr;
		float Best = TNumericLimits<float>::Max();
		for (TActorIterator<AShrineActor> It(GetWorld()); It; ++It)
		{
			const float D = FVector::Dist(It->GetActorLocation(), Auren->GetActorLocation());
			if (D < Best) { Best = D; Nearest = *It; }
		}
		if (Nearest)
		{
			UE_LOG(LogTemp, Display, TEXT("DBDTest: touching shrine %s at %.0f cm"), *Nearest->ShrineId.ToString(), Best);
			IInteractable::Execute_OnInteract(Nearest, Auren);
		}
	}
	else if (V == TEXT("continue"))
	{
		// The main menu's Continue button. Only on the pawnless menu map, so it doesn't re-fire
		// when the harness re-runs the same steps in the level Continue travels to.
		const AGameModeBase* GM = GetWorld() ? GetWorld()->GetAuthGameMode() : nullptr;
		UDBDGameInstance* GI = GM ? Cast<UDBDGameInstance>(GetWorld()->GetGameInstance()) : nullptr;
		if (GM && !GM->DefaultPawnClass && GI)
		{
			UE_LOG(LogTemp, Display, TEXT("DBDTest: continue -> %s"), GI->LoadSaveGameAndTravel() ? TEXT("travelling") : TEXT("no save"));
		}
	}
	else if (V == TEXT("pause"))
	{
		// The harness stops ticking once the world pauses - put any shot on the same step time.
		APlayerController* PC = GetWorld() ? GetWorld()->GetFirstPlayerController() : nullptr;
		if (ADBDHUD* HUD = PC ? Cast<ADBDHUD>(PC->GetHUD()) : nullptr)
		{
			if (Step.Args == TEXT("settings")) { HUD->OpenSettings(); } else { HUD->TogglePause(); }
		}
	}
	else if (V == TEXT("look") && Auren)
	{
		const TArray<float> F = Floats(Step.Args);
		if (APlayerController* PC = Auren->GetController<APlayerController>())
		{
			PC->SetControlRotation(FRotator(F.IsValidIndex(1) ? F[1] : -10.0f, F.IsValidIndex(0) ? F[0] : 0.0f, 0.0f));
		}
		if (F.IsValidIndex(2) && Auren->CameraBoom)
		{
			Auren->CameraBoom->TargetArmLength = F[2];
		}
	}
	else if (V == TEXT("move"))
	{
		const TArray<float> F = Floats(Step.Args);
		FMove M;
		M.Axis = FVector2D(F.IsValidIndex(0) ? F[0] : 1.0f, F.IsValidIndex(1) ? F[1] : 0.0f);
		M.Remaining = F.IsValidIndex(2) ? F[2] : 1.0f;
		Moves.Add(M);
	}
	else if (Auren && V == TEXT("sprint"))
	{
		if (Step.Args == TEXT("0")) { Auren->SprintStop(); } else { Auren->SprintStart(); }
	}
	else if (Auren && V == TEXT("pulse")) { Auren->ActivatePulse(); }
	else if (Auren && V == TEXT("beam")) { if (Step.Args == TEXT("0")) { Auren->BeamStop(); } else { Auren->BeamStart(); } }
	else if (Auren && V == TEXT("jump")) { Auren->Jump(); }
	else if (Auren && V == TEXT("hit")) { Auren->ApplyDamage(FCString::Atof(*Step.Args), nullptr, TEXT("Test")); }
	else if (Auren && V == TEXT("kneel")) { Auren->BeginKneel(); }
	else if (Auren && V == TEXT("stand")) { Auren->EndKneel(); }
	else if (Auren && V == TEXT("speed")) { Auren->GetCharacterMovement()->MaxWalkSpeed = FCString::Atof(*Step.Args); }
	else if (V == TEXT("tp") && Auren)
	{
		// tp=<x>,<y>[,<yaw>]  in metres; lands on the region's ground
		const TArray<float> F = Floats(Step.Args);
		const float X = (F.IsValidIndex(0) ? F[0] : 0.0f) * 100.0f, Y = (F.IsValidIndex(1) ? F[1] : 0.0f) * 100.0f;
		float Z = 0.0f;
		for (TActorIterator<ADBDRegionActor> It(GetWorld()); It; ++It) { It->EnsureGroundAt(FVector(X, Y, 0.0f)); Z = It->GetGroundHeight(X, Y); }
		Auren->SetActorLocation(FVector(X, Y, Z + 130.0f), false, nullptr, ETeleportType::TeleportPhysics);
		if (F.IsValidIndex(2))
		{
			if (APlayerController* PC = Auren->GetController<APlayerController>()) { PC->SetControlRotation(FRotator(-8.0f, F[2], 0.0f)); }
		}
	}
	else if (V == TEXT("cam") || V == TEXT("camg"))
	{
		// cam=<x>,<y>,<z>,<yaw>,<pitch>[,<fov>]  in metres (z absolute); detaches the view from Auren. cam=off returns.
		APlayerController* PC = GetWorld()->GetFirstPlayerController();
		if (!PC) return;
		if (Step.Args == TEXT("off"))
		{
			if (Auren) PC->SetViewTarget(Auren);
			return;
		}
		const TArray<float> F = Floats(Step.Args);
		if (F.Num() < 5) return;
		float ZAbs = F[2] * 100.0f;
		if (V == TEXT("camg"))
		{
			// camg: z is metres above the ground under the camera
			for (TActorIterator<ADBDRegionActor> It(GetWorld()); It; ++It) { ZAbs += It->GetGroundHeight(F[0] * 100.0f, F[1] * 100.0f); }
		}
		if (!DebugCam.IsValid())
		{
			DebugCam = GetWorld()->SpawnActor<ACameraActor>(FVector::ZeroVector, FRotator::ZeroRotator);
		}
		if (ACameraActor* Cam = Cast<ACameraActor>(DebugCam.Get()))
		{
			Cam->SetActorLocationAndRotation(FVector(F[0] * 100.0f, F[1] * 100.0f, ZAbs), FRotator(F[4], F[3], 0.0f));
			Cam->GetCameraComponent()->SetFieldOfView(F.IsValidIndex(5) ? F[5] : 70.0f);
			PC->SetViewTarget(Cam);
		}
	}
	else if (V == TEXT("log") && Auren)
	{
		int32 Chunks = 0;
		for (TActorIterator<ADBDRegionActor> It(GetWorld()); It; ++It) { Chunks = It->GetLoadedChunkCount(); }
		const double Now = FPlatformTime::Seconds();
		const uint64 Frame = GFrameCounter;
		const double Fps = LastLogTime > 0.0 ? (Frame - LastLogFrame) / FMath::Max(Now - LastLogTime, 1e-3) : 0.0;
		LastLogTime = Now; LastLogFrame = Frame;
		const FVector P = Auren->GetActorLocation();
		UE_LOG(LogTemp, Display, TEXT("DBDTest LOG %s: pos=(%.0f,%.0f,%.0f) speed=%.0f chunks=%d fps=%.1f falling=%d health=%.0f"), *Step.Args, P.X, P.Y, P.Z,
		       Auren->GetVelocity().Size2D(), Chunks, Fps, Auren->GetCharacterMovement()->IsFalling() ? 1 : 0, Auren->CurrentHealth);
	}
	else if (V == TEXT("spawn")) { Spawn(Step.Args); }
	else if (V == TEXT("e")) { Enemy(Step.Args.ToLower()); }
	else if (V == TEXT("exec") && GEngine) { GEngine->Exec(GetWorld(), *Step.Args); }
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
	const TArray<float> W = Floats(Where);
	const float Dist = W.IsValidIndex(0) ? W[0] : 500.0f;
	const float Side = W.IsValidIndex(1) ? W[1] : 0.0f;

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
	const FRotator Rot = (Auren->GetActorLocation() - Loc).Rotation();
	const bool bKneeling = K.Contains(TEXT("kneel"));
	AActor* Actor = GetWorld()->SpawnActorDeferred<AActor>(Class, FTransform(FRotator(0, Rot.Yaw, 0), Loc), nullptr, nullptr,
	                                                        ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn);
	if (!Actor)
	{
		return;
	}
	if (K.Contains(TEXT("spitter")))
	{
		if (ALurkerCharacter* L = Cast<ALurkerCharacter>(Actor)) L->bSpitter = true;
	}
	if (bKneeling)
	{
		if (ACorruptCharacter* C = Cast<ACorruptCharacter>(Actor))
		{
			C->bStartKneeling = true;
		}
	}
	Actor->FinishSpawning(FTransform(FRotator(0, Rot.Yaw, 0), Loc));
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
