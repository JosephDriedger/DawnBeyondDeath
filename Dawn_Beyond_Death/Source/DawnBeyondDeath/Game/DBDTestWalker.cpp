#include "Game/DBDTestWalker.h"

#include "Actors/ShrineActor.h"
#include "Characters/AurenCharacter.h"
#include "Characters/CorruptCharacter.h"
#include "Characters/LurkerCharacter.h"
#include "Characters/SorenCharacter.h"
#include "Components/CapsuleComponent.h"
#include "Components/DawnLightComponent.h"
#include "Components/DeathSystemComponent.h"
#include "EngineUtils.h"
#include "Framework/Application/SlateApplication.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "World/DBDAmbush.h"

namespace
{
	// Distances in cm, times in seconds.
	constexpr float WalkerArrive = 400.0f;          // a waypoint on the way counts as reached this close
	constexpr float WalkerArriveLast = 150.0f;
	constexpr float WalkerLook = 250.0f;            // how far ahead it checks for walls and drops
	constexpr float WalkerPulseRange = 500.0f;
	constexpr float WalkerBeamRange = 900.0f;       // a Corrupt this close to the way is worth the Beam
	constexpr float WalkerBeamSeconds = 14.0f;
	constexpr float WalkerShrineRange = 700.0f;         // a shrine this close to the way is rested at by anyone
	constexpr float WalkerShrineDetour = 6000.0f;       // ...and this close by a careful player
	constexpr float WalkerShrineLowLight = 30000.0f;    // ...or this close, when Light is under WalkerLowLight
	constexpr float WalkerLowLight = 0.3f;
	constexpr float WalkerCheckEvery = 3.0f;        // progress check: less than WalkerMinProgress in this long is stuck
	constexpr float WalkerMinProgress = 120.0f;
	constexpr float WalkerGiveUp = 30.0f;           // stuck this long on one waypoint: it cannot be reached that way
}

void FDBDTestWalker::Start(AAurenCharacter* Auren, const TArray<FVector2D>& InRoute, float Now, bool bInCareful)
{
	*this = FDBDTestWalker();
	Route = InRoute;
	bCareful = bInCareful;
	bRunning = Route.Num() > 0 && Auren;
	StartTime = NextLog = NextCheck = Now;
	if (!bRunning)
	{
		UE_LOG(LogTemp, Warning, TEXT("DBDTest WALK: no route here"));
		return;
	}
	LastPos = LastCheckPos = Auren->GetActorLocation();
	Deaths0 = LastDeaths = Auren->GetDeathSystem() ? Auren->GetDeathSystem()->DeathCount : 0;
	// Start from the waypoint nearest to where he stands (a respawn or a Continue puts him partway along).
	float Best = TNumericLimits<float>::Max();
	for (int32 i = 0; i < Route.Num(); ++i)
	{
		const float D = FVector2D::Distance(Route[i], FVector2D(LastPos));
		if (D < Best) { Best = D; Next = i; }
	}
	UE_LOG(LogTemp, Display, TEXT("DBDTest WALK start (%s): %d waypoints, from #%d (%.0f m away), %.0f m to go"), bCareful ? TEXT("careful") : TEXT("naive"), Route.Num(), Next, Best / 100.0f,
	       [&] { float L = 0.0f; for (int32 i = Next + 1; i < Route.Num(); ++i) L += FVector2D::Distance(Route[i - 1], Route[i]); return L / 100.0f; }());
}

void FDBDTestWalker::Stop(AAurenCharacter* Auren, const TCHAR* Why)
{
	if (!bRunning) return;
	Summary(Auren, Why);
	Hold(EKeys::W, false);
	Hold(EKeys::LeftShift, false);
	Hold(EKeys::RightMouseButton, false);
	bRunning = false;
}

void FDBDTestWalker::Press(const FKey& Key)
{
	Hold(Key, true);
	ReleaseNextFrame.Add(Key);
}

void FDBDTestWalker::Hold(const FKey& Key, bool bDown)
{
	if (!FSlateApplication::IsInitialized()) return;
	if (bDown) FSlateApplication::Get().ProcessKeyDownEvent(FKeyEvent(Key, FModifierKeysState(), 0, false, 0, 0));
	else       FSlateApplication::Get().ProcessKeyUpEvent(FKeyEvent(Key, FModifierKeysState(), 0, false, 0, 0));
	if (Key == EKeys::W) bWHeld = bDown;
	if (Key == EKeys::RightMouseButton) bBeamHeld = bDown;
}

bool FDBDTestWalker::IsClear(const AAurenCharacter* Auren, const FVector& Dir)
{
	UWorld* World = Auren->GetWorld();
	const float Half = Auren->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
	const FVector Feet = Auren->GetActorLocation() - FVector(0.0f, 0.0f, Half);
	FCollisionQueryParams Params(SCENE_QUERY_STAT(DBDWalker), false, Auren);
	FCollisionObjectQueryParams Objects(ECC_WorldStatic);
	Objects.AddObjectTypesToQuery(ECC_WorldDynamic);

	// The ground ahead: there has to be some, and not far below (a drop he would not climb back out of).
	const FVector Ahead = Feet + Dir * WalkerLook;
	FHitResult Ground;
	if (!World->LineTraceSingleByObjectType(Ground, Ahead + FVector(0, 0, 200.0f), Ahead - FVector(0, 0, 500.0f), Objects, Params)) return false;
	if (Ground.ImpactPoint.Z < Feet.Z - 250.0f) return false;
	if (Ground.ImpactPoint.Z > Feet.Z + 150.0f) return false;    // a wall or a ledge too high to step onto
	// Nothing in the way at shin and chest height, following the ground.
	for (const float H : {60.0f, 140.0f})
	{
		if (World->LineTraceTestByObjectType(Feet + FVector(0, 0, H), Ground.ImpactPoint + FVector(0, 0, H), Objects, Params)) return false;
	}
	return true;
}

void FDBDTestWalker::TurnTo(AAurenCharacter* Auren, const FVector& Dir, float DeltaTime)
{
	APlayerController* PC = Auren->GetController<APlayerController>();
	if (!PC) return;
	FRotator R = PC->GetControlRotation();
	R.Yaw = FMath::FixedTurn(R.Yaw, Dir.Rotation().Yaw, 260.0f * DeltaTime);
	R.Pitch = FMath::FixedTurn(FRotator::NormalizeAxis(R.Pitch), -8.0f, 60.0f * DeltaTime);
	PC->SetControlRotation(R);
}

void FDBDTestWalker::Tick(AAurenCharacter* Auren, float Now, float DeltaTime)
{
	for (const FKey& K : ReleaseNextFrame) Hold(K, false);
	ReleaseNextFrame.Reset();
	if (!bRunning || !Auren || !Auren->GetDeathSystem()) return;

	// Through a gate: the level is about to change, and the next one's script starts the walk again.
	if (const APlayerController* PC = Auren->GetController<APlayerController>(); PC && PC->Tags.Contains(TEXT("DBDTravelPending")))
	{
		Stop(Auren, TEXT("through the gate"));
		return;
	}

	const FVector Pos = Auren->GetActorLocation();
	Walked += FVector::Dist2D(Pos, LastPos) < 2000.0f ? FVector::Dist2D(Pos, LastPos) : 0.0f;   // a respawn is not walking
	LastPos = Pos;

	const int32 Deaths = Auren->GetDeathSystem()->DeathCount;
	if (Deaths != LastDeaths)
	{
		LastDeaths = Deaths;
		UE_LOG(LogTemp, Display, TEXT("DBDTest WALK died near waypoint #%d at (%.0f, %.0f) m"), Next, Pos.X / 100.0f, Pos.Y / 100.0f);
		bRelocate = true;
	}

	// A scene has the controls (waking, a Soren scene, dying): wait, and do not call it stuck.
	if (!Auren->InputEnabled() || !Auren->GetDeathSystem()->IsAlive())
	{
		WaitedForScenes += DeltaTime;
		NextCheck = Now + WalkerCheckEvery;
		LastCheckPos = Pos;
		if (bBeamHeld) Hold(EKeys::RightMouseButton, false);
		return;
	}
	// Back on his feet somewhere else (a respawn): pick the route up again from the nearest waypoint.
	if (bRelocate)
	{
		bRelocate = false;
		float Best = TNumericLimits<float>::Max();
		for (int32 i = 0; i < Route.Num(); ++i)
		{
			const float D = FVector2D::Distance(Route[i], FVector2D(Pos));
			if (D < Best) { Best = D; Next = i; }
		}
		UE_LOG(LogTemp, Display, TEXT("DBDTest WALK back at (%.0f, %.0f) m with light %.2f, on from waypoint #%d"), Pos.X / 100.0f, Pos.Y / 100.0f,
		       Auren->DawnLight ? Auren->DawnLight->CurrentLight : -1.0f, Next);
	}
	if (Now >= NextLog)
	{
		NextLog = Now + 20.0f;
		// fps and memory too: a playthrough is also a soak test
		const double Wall = FPlatformTime::Seconds();
		const float Fps = LastLogWall > 0.0 ? (GFrameCounter - LastLogFrame) / FMath::Max(Wall - LastLogWall, 1e-3) : 0.0f;
		LastLogWall = Wall;
		LastLogFrame = GFrameCounter;
		const float UsedMB = FPlatformMemory::GetStats().UsedPhysical / (1024.0f * 1024.0f);
		int32 Actors = 0;
		for (TActorIterator<AActor> It(Auren->GetWorld()); It; ++It) ++Actors;
		UE_LOG(LogTemp, Display, TEXT("DBDTest WALK t=%.0f waypoint %d/%d pos=(%.0f, %.0f) m light=%.2f walked=%.0f m stuck=%d fps=%.0f mem=%.0f MB actors=%d"), Now - StartTime, Next, Route.Num(),
		       Pos.X / 100.0f, Pos.Y / 100.0f, Auren->DawnLight ? Auren->DawnLight->CurrentLight : -1.0f, Walked / 100.0f, StuckCount, Fps, UsedMB, Actors);
	}

	// Answer whatever is prompting (the lantern, a shrine in front of him).
	if (AActor* Prompt = Auren->GetInteractTarget())
	{
		if (!Used.Contains(Prompt))
		{
			Used.Add(Prompt);
			Press(EKeys::E);
			++Prompts;
			if (Prompt->IsA<AShrineActor>())
			{
				++Rests;
				RestUntil = Now + 9.0f;
			}
			UE_LOG(LogTemp, Display, TEXT("DBDTest WALK pressed E at %s (light %.2f)"), *Prompt->GetName(), Auren->DawnLight ? Auren->DawnLight->CurrentLight : -1.0f);
		}
	}

	// Kneeling at a shrine: stay while the Light comes back, as a player watching it fill would.
	if (Now < RestUntil && Auren->DawnLight && Auren->DawnLight->GetLightNormalized() < 0.97f)
	{
		if (bWHeld) Hold(EKeys::W, false);
		Resting += DeltaTime;
		NextCheck = Now + WalkerCheckEvery;
		LastCheckPos = Pos;
		return;
	}

	// What is around: the nearest living enemy, a Corrupt near the way, a shrine not rested at.
	ADBDCharacterBase* Nearest = nullptr;
	float NearestD = TNumericLimits<float>::Max();
	ACorruptCharacter* Corrupt = nullptr;
	for (TActorIterator<ADBDCharacterBase> It(Auren->GetWorld()); It; ++It)
	{
		ADBDCharacterBase* C = *It;
		if (C == Auren || !C->IsAlive() || C->IsA<ASorenCharacter>()) continue;
		const float D = FVector::Dist(C->GetActorLocation(), Pos);
		if (D < NearestD) { NearestD = D; Nearest = C; }
		ACorruptCharacter* Cr = Cast<ACorruptCharacter>(C);
		if (Cr && D < WalkerBeamRange && !Beamed.Contains(Cr) && Auren->HasAbility(EDBDAbility::Beam)) Corrupt = Cr;
	}

	// The Beam on a Corrupt beside the way, held until it is purified (or it has had its chance).
	// (A careful player waits until it has the Light to finish: the Beam costs 8 %/s and locks below 25 %, and an awake
	// Corrupt claws for 12 % - started under ~70 % it fails, and costs most of his Light.)
	if (!BeamTarget.IsValid() && Corrupt && Auren->DawnLight && Auren->DawnLight->GetLightNormalized() > (bCareful ? 0.7f : 0.35f))
	{
		BeamTarget = Corrupt;
		Beamed.Add(Corrupt);
		BeamUntil = Now + WalkerBeamSeconds;
		UE_LOG(LogTemp, Display, TEXT("DBDTest WALK beaming %s"), *Corrupt->GetName());
	}
	if (BeamTarget.IsValid())
	{
		ADBDCharacterBase* T = BeamTarget.Get();
		if (!T->IsAlive() || Now > BeamUntil)
		{
			if (!T->IsAlive() && T->IsA<ACorruptCharacter>()) ++Purified;
			UE_LOG(LogTemp, Display, TEXT("DBDTest WALK beam on %s %s"), *T->GetName(), T->IsAlive() ? TEXT("gave up") : TEXT("done"));
			BeamTarget.Reset();
			Hold(EKeys::RightMouseButton, false);
		}
		else
		{
			if (bWHeld) Hold(EKeys::W, false);
			const FVector To = T->GetActorLocation() - Pos;
			TurnTo(Auren, To.GetSafeNormal2D(), DeltaTime);
			if (APlayerController* PC = Auren->GetController<APlayerController>())
			{
				FRotator R = PC->GetControlRotation();
				R.Pitch = FMath::Clamp(To.Rotation().Pitch, -30.0f, 20.0f);
				PC->SetControlRotation(R);
			}
			if (!bBeamHeld && FMath::Abs(FRotator::NormalizeAxis(Auren->GetControlRotation().Yaw - To.Rotation().Yaw)) < 10.0f) Hold(EKeys::RightMouseButton, true);
			NextCheck = Now + WalkerCheckEvery;
			LastCheckPos = Pos;
			return;
		}
	}

	if (Nearest && NearestD < WalkerPulseRange && Now >= NextPulse)
	{
		Press(EKeys::LeftMouseButton);    // the Pulse has its own cooldown; a press while it recharges does nothing
		NextPulse = Now + 0.4f;
		++Pulses;
	}

	// Held by an ambush (AMBUSHES.md): fight, don't walk. Turn on the nearest of the risen and close to Pulse range; with the
	// Beam and Light to spare, hold it on a Lurker for a moment (the Corrupts are beamed above, until purified).
	if (ADBDAmbush::GetActive(Auren->GetWorld()))
	{
		if (AmbushSince < 0.0f)
		{
			AmbushSince = Now;
			Hold(EKeys::LeftShift, false);     // no running in the ring
			++AmbushCount;
			UE_LOG(LogTemp, Display, TEXT("DBDTest WALK ambush at (%.0f, %.0f) m, light %.2f"), Pos.X / 100.0f, Pos.Y / 100.0f, Auren->DawnLight ? Auren->DawnLight->CurrentLight : -1.0f);
		}
		ADBDCharacterBase* Foe = nullptr;
		float FoeD = TNumericLimits<float>::Max();
		for (TActorIterator<ADBDCharacterBase> It(Auren->GetWorld()); It; ++It)
		{
			if (!It->IsAlive() || !It->Tags.Contains(TEXT("DBDAmbush"))) continue;
			const float D = FVector::Dist(It->GetActorLocation(), Pos);
			if (D < FoeD) { FoeD = D; Foe = *It; }
		}
		if (Foe)
		{
			const FVector To = Foe->GetActorLocation() - Pos;
			TurnTo(Auren, To.GetSafeNormal2D(), DeltaTime);
			const float FoeLight = Auren->DawnLight ? Auren->DawnLight->GetLightNormalized() : 0.0f;
			// the Beam costs 8 %/s: Pulse does the Lurkers; the Beam is for a Spitter keeping its distance, with Light to spare
			const ALurkerCharacter* FoeLurker = Cast<ALurkerCharacter>(Foe);
			if (FoeLurker && FoeLurker->bSpitter && FoeD > WalkerPulseRange && Auren->HasAbility(EDBDAbility::Beam) && FoeLight > 0.6f && FoeD < WalkerBeamRange * 1.5f)
			{
				BeamTarget = Foe;
				BeamUntil = Now + 2.5f;
			}
			if (FoeD < WalkerPulseRange && Now >= NextPulse)
			{
				Press(EKeys::LeftMouseButton);
				NextPulse = Now + 0.4f;
				++Pulses;
			}
			const bool bClose = FoeD < 320.0f;
			if (bClose && bWHeld) Hold(EKeys::W, false);
			else if (!bClose && (!bWHeld || Now >= NextWRefresh)) { Hold(EKeys::W, true); NextWRefresh = Now + 1.0f; }
		}
		NextCheck = Now + WalkerCheckEvery;
		LastCheckPos = Pos;
		return;
	}
	if (AmbushSince >= 0.0f)
	{
		FightTime += Now - AmbushSince;
		UE_LOG(LogTemp, Display, TEXT("DBDTest WALK ambush over after %.0f s, light %.2f"), Now - AmbushSince, Auren->DawnLight ? Auren->DawnLight->CurrentLight : -1.0f);
		AmbushSince = -1.0f;
	}

	// The route.
	while (Next + 1 < Route.Num() && FVector2D::Distance(FVector2D(Pos), Route[Next + 1]) < FVector2D::Distance(Route[Next], Route[Next + 1]))
	{
		++Next;     // already past this one
		StuckOnThisWaypoint = 0.0f;
	}
	const bool bLast = Next == Route.Num() - 1;
	const float ToNext = FVector2D::Distance(FVector2D(Pos), Route[Next]);
	if (ToNext < (bLast ? WalkerArriveLast : WalkerArrive))
	{
		if (!bLast)
		{
			++Next;
			StuckOnThisWaypoint = 0.0f;
			BlockedInARow = 0;
		}
		else
		{
			if (bWHeld) Hold(EKeys::W, false);
			if (ArrivedAt < 0.0f)
			{
				ArrivedAt = Now;
				UE_LOG(LogTemp, Display, TEXT("DBDTest WALK arrived at the end of the route after %.0f s"), Now - StartTime);
			}
			// A gate here takes him on (the next level restarts the script); none, or one that stays shut, ends the walk.
			if (Now - ArrivedAt > 12.0f)
			{
				bArrivedWithoutGate = true;
				Stop(Auren, TEXT("arrived, nothing took him on"));
			}
			return;
		}
	}

	// A shrine close to the way: walk up to it so its prompt comes up (a player rests at every one he passes).
	FVector Want = FVector(Route[Next] - FVector2D(Pos), 0.0f).GetSafeNormal();
	if (!Shrine.IsValid())
	{
		const bool bLow = Auren->DawnLight && Auren->DawnLight->GetLightNormalized() < WalkerLowLight;
		const float Range = !bCareful ? WalkerShrineRange : (bLow ? WalkerShrineLowLight : WalkerShrineDetour);
		for (TActorIterator<AShrineActor> It(Auren->GetWorld()); It; ++It)
		{
			// Low on Light, a careful player goes back to one already used, too.
			if ((!Used.Contains(*It) || (bCareful && bLow)) && FVector::Dist2D(It->GetActorLocation(), Pos) < Range)
			{
				Used.Remove(*It);
				Shrine = *It;
				ShrineSince = ShrineChosen = Now;
					bShrineStraight = false;
				break;
			}
		}
	}
	if (Shrine.IsValid())
	{
		if (Used.Contains(Shrine.Get()))
		{
			Shrine.Reset();
		}
		else if (FVector::Dist2D(Shrine->GetActorLocation(), Pos) > 300.0f && (ShrineSince = Now) < 0.0f)
		{
			// (still on the way: the clock starts when he is within 3 m)
		}
		else if (Now - ShrineSince > 6.0f || Now - ShrineChosen > 45.0f)
		{
			{
				FHitResult H; FCollisionQueryParams QP; QP.AddIgnoredActor(Auren);
				const FVector S0 = Auren->GetActorLocation();
				const bool bH = Auren->GetWorld()->LineTraceSingleByChannel(H, S0, S0 + Auren->GetActorForwardVector() * Auren->InteractReach, ECC_Visibility, QP);
				UE_LOG(LogTemp, Warning, TEXT("DBDTest WALK NO PROMPT: walked up to %s for 6 s and E was never offered (he is %.0f cm away at %s facing %s, shrine at %s; trace %s %s)"), *Shrine->GetName(), FVector::Dist2D(Shrine->GetActorLocation(), Pos), *Pos.ToCompactString(), *Auren->GetActorForwardVector().ToCompactString(), *Shrine->GetActorLocation().ToCompactString(), bH ? TEXT("hit") : TEXT("missed"), H.GetActor() ? *H.GetActor()->GetName() : TEXT("-"));
			}
			Used.Add(Shrine.Get());
			Shrine.Reset();
		}
		else
		{
			Want = (Shrine->GetActorLocation() - Pos).GetSafeNormal2D();
		}
	}

	// Steer: the clearest heading nearest to the one wanted, or (getting unstuck) off to one side.
	FVector Heading = Want;
	if (Shrine.IsValid() && (bShrineStraight || (bShrineStraight = FVector::Dist2D(Shrine->GetActorLocation(), Pos) < 2500.0f)))
	{
		// the way to a shrine goes straight at it: its own pillar would otherwise count as a wall to steer round
	}
	else if (Now < UnstickUntil)
	{
		Heading = Want.RotateAngleAxis(80.0f * UnstickSide, FVector::UpVector);
	}
	else
	{
		for (const float A : {0.0f, 20.0f, -20.0f, 40.0f, -40.0f, 60.0f, -60.0f, 85.0f, -85.0f, 115.0f, -115.0f})
		{
			const FVector D = Want.RotateAngleAxis(A, FVector::UpVector);
			if (IsClear(Auren, D)) { Heading = D; break; }
		}
	}
	if (Now >= NextDiag)
	{
		NextDiag = Now + 2.0f;
		UE_LOG(LogTemp, Verbose, TEXT("DBDTest WALK DIAG"));
		UE_LOG(LogTemp, Display, TEXT("DBDTest WALK diag: pos=%s shrine=%s dist=%.0f next=%d toNext=%.0f want=%s heading=%s unstick=%d rest=%d"), *Pos.ToCompactString(), Shrine.IsValid() ? *Shrine->GetName() : TEXT("-"), Shrine.IsValid() ? FVector::Dist2D(Shrine->GetActorLocation(), Pos) : -1.0f, Next, ToNext, *Want.ToCompactString(), *Heading.ToCompactString(), Now < UnstickUntil, Now < RestUntil);
	}
	TurnTo(Auren, Heading, DeltaTime);
	if (!bWHeld || Now >= NextWRefresh)
	{
		Hold(EKeys::W, true);     // pressed again now and then: a scene that took the controls may have dropped it
		Hold(EKeys::LeftShift, true);
		NextWRefresh = Now + 1.0f;
	}

	// Progress: stuck if it has barely moved; given up on a waypoint it cannot reach.
	if (Now >= NextCheck)
	{
		const float Moved = FVector::Dist2D(Pos, LastCheckPos);
		if (Moved < WalkerMinProgress)
		{
			++StuckCount;
			StuckOnThisWaypoint += WalkerCheckEvery;
			UnstickSide = -UnstickSide;
			UnstickUntil = Now + 1.4f;
			Press(EKeys::SpaceBar);
			UE_LOG(LogTemp, Display, TEXT("DBDTest WALK stuck at (%.0f, %.0f, %.0f) m heading for #%d (%.0f m away)"), Pos.X / 100.0f, Pos.Y / 100.0f, Pos.Z / 100.0f, Next, ToNext / 100.0f);
			if (StuckOnThisWaypoint >= WalkerGiveUp)
			{
				++BlockedCount;
				++BlockedInARow;
				UE_LOG(LogTemp, Warning, TEXT("DBDTest WALK BLOCKED: could not reach #%d (%.0f, %.0f) m from (%.0f, %.0f) m"), Next, Route[Next].X / 100.0f, Route[Next].Y / 100.0f, Pos.X / 100.0f, Pos.Y / 100.0f);
				StuckOnThisWaypoint = 0.0f;
				if (BlockedInARow >= 2 || bLast)
				{
					// Carry him past it, as a player would find another way round; the report has the place.
					// onto the ground there, found from high above (it can be far above or below where he stands)
					const FVector2D To = Route[Next];
					FHitResult Ground;
					FCollisionQueryParams Params(SCENE_QUERY_STAT(DBDWalkerCarry), false, Auren);
					float Z = Pos.Z + 300.0f;
					if (Auren->GetWorld()->LineTraceSingleByObjectType(Ground, FVector(To.X, To.Y, Pos.Z + 50000.0f), FVector(To.X, To.Y, Pos.Z - 50000.0f), FCollisionObjectQueryParams(ECC_WorldStatic), Params))
					{
						Z = Ground.ImpactPoint.Z + Auren->GetCapsuleComponent()->GetScaledCapsuleHalfHeight() + 20.0f;
					}
					Auren->SetActorLocation(FVector(To.X, To.Y, Z), false, nullptr, ETeleportType::TeleportPhysics);
					BlockedInARow = 0;
				}
				if (!bLast) ++Next;
			}
		}
		else
		{
			StuckOnThisWaypoint = FMath::Max(0.0f, StuckOnThisWaypoint - WalkerCheckEvery);
		}
		LastCheckPos = Pos;
		NextCheck = Now + WalkerCheckEvery;
	}
}

void FDBDTestWalker::Summary(AAurenCharacter* Auren, const TCHAR* How)
{
	const UWorld* World = Auren ? Auren->GetWorld() : nullptr;
	const float Now = World ? World->GetTimeSeconds() : 0.0f;
	UE_LOG(LogTemp, Display, TEXT("DBDTest WALK SUMMARY (%s, %s) %s: waypoint %d/%d walked=%.0f m waited=%.0f s rested=%.0f s stuck=%d blocked=%d deaths=%d pulses=%d rests=%d prompts=%d purified=%d"),
	       World ? *World->GetMapName() : TEXT("?"), bCareful ? TEXT("careful") : TEXT("naive"), How, Next, Route.Num(), Walked / 100.0f, WaitedForScenes, Resting, StuckCount, BlockedCount,
	       Auren && Auren->GetDeathSystem() ? Auren->GetDeathSystem()->DeathCount - Deaths0 : -1, Pulses, Rests, Prompts, Purified);
	// travelling against fighting (AMBUSHES.md: the balance the user asked for). Travel = the rest of the time, less scenes and rests.
	const float Total = Now - StartTime;
	const float Travel = FMath::Max(0.0f, Total - FightTime - WaitedForScenes - Resting);
	UE_LOG(LogTemp, Display, TEXT("DBDTest WALK PACE (%s): total=%.0f s travel=%.0f s fight=%.0f s (%d ambushes) scenes=%.0f s rest=%.0f s fight share of play=%.0f%%"),
	       World ? *World->GetMapName() : TEXT("?"), Total, Travel, FightTime, AmbushCount, WaitedForScenes, Resting, Travel + FightTime > 0.0f ? 100.0f * FightTime / (Travel + FightTime) : 0.0f);
}
