#include "Game/DBDTestBot.h"

#include "Abilities/PulseAbility.h"
#include "Characters/AurenCharacter.h"
#include "Characters/CorruptCharacter.h"
#include "Characters/SorenCharacter.h"
#include "Components/DawnLightComponent.h"
#include "Components/DeathSystemComponent.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerController.h"
#include "World/DBDArenaPillar.h"

namespace
{
	// Distances (cm) the bot fights at.
	constexpr float BotNoticeRange = 4000.0f;
	constexpr float BotPulseRange = 520.0f;
	constexpr float BotBeamRange = 1100.0f;
	constexpr float BotTooClose = 300.0f;
	constexpr float BotStepAwayRange = 430.0f;   // inside his strike (280 x 1.3) and a little more
	constexpr float BotRelightRange = 450.0f;    // a dark pillar this near is lit again with the Beam, from where it stands
	constexpr float BotKeepAway = 720.0f;        // outside Wrath (650) - the Beam reaches 1100, so there is no reason to stand nearer
	constexpr float BotKeepFar = 980.0f;
	// Light fractions: below the first it retreats to a pillar, above the second it returns to the fight.
	constexpr float BotRetreatLight = 0.55f;   // (a fall returns him with 30 %: it has to rest at a pillar first, not walk straight back into Soren's drain)
	constexpr float BotRecoveredLight = 0.85f;
}

void FDBDTestBot::Start(AAurenCharacter* Auren, float Now, float Seconds, bool bInDuel)
{
	*this = FDBDTestBot();
	bDuel = bInDuel;
	StartTime = Now;
	Until = Now + Seconds;
	NextLog = Now;
	LightStart = MinLight = Auren && Auren->DawnLight ? Auren->DawnLight->CurrentLight : 0.0f;
	Deaths0 = Auren && Auren->GetDeathSystem() ? Auren->GetDeathSystem()->DeathCount : 0;
}

void FDBDTestBot::Tick(AAurenCharacter* Auren, float Now, float DeltaTime)
{
	if (!IsRunning() || !Auren || !Auren->DawnLight || !Auren->GetDeathSystem()) return;
	if (Now >= Until)
	{
		Finish(Auren, Now);
		Until = -1.0f;
		return;
	}

	// Tally every enemy that came near, and every one that fell.
	ADBDCharacterBase* Nearest = nullptr;
	float NearestD = TNumericLimits<float>::Max();
	ACorruptCharacter* NearCorrupt = nullptr;
	float NearCorruptD = TNumericLimits<float>::Max();
	for (TActorIterator<ADBDCharacterBase> It(Auren->GetWorld()); It; ++It)
	{
		ADBDCharacterBase* C = *It;
		if (C == Auren || C->IsA<ASorenCharacter>()) continue;
		const float D = FVector::Dist(C->GetActorLocation(), Auren->GetActorLocation());
		if (D > BotNoticeRange) continue;
		if (!Seen.Contains(C)) { Seen.Add(C); ++EnemiesSeen; }
		if (!C->IsAlive())
		{
			if (!Dead.Contains(C)) { Dead.Add(C); ++Kills; }
			continue;
		}
		if (D < NearestD) { NearestD = D; Nearest = C; }
		if (ACorruptCharacter* Cr = Cast<ACorruptCharacter>(C)) { if (D < NearCorruptD) { NearCorruptD = D; NearCorrupt = Cr; } }
	}

	StepCooldown -= DeltaTime;
	ASorenCharacter* Soren = nullptr;
	if (bDuel)
	{
		for (TActorIterator<ASorenCharacter> It(Auren->GetWorld()); It; ++It) { if (It->IsFighting()) Soren = *It; }
	}
	if (Auren->GetDeathSystem()->IsAlive())
	{
		if (Soren) Duel(Auren, Soren, Nearest, NearestD);
		else Defend(Auren, Nearest, NearestD, NearCorrupt, NearCorruptD);
	}

	MinLight = FMath::Min(MinLight, Auren->DawnLight->CurrentLight);
	if (Now >= NextLog)
	{
		NextLog = Now + 5.0f;
		if (Soren) { int32 Lit = 0; float NearLit = -1.0f; for (TActorIterator<ADBDArenaPillar> P(Auren->GetWorld()); P; ++P) { if (!P->IsLit()) continue; ++Lit; const float D = FVector::Dist2D(P->GetActorLocation(), Auren->GetActorLocation()); if (NearLit < 0.0f || D < NearLit) NearLit = D; } UE_LOG(LogTemp, Display, TEXT("DBDTest DUEL soren hp=%.0f/%.0f phase=%d dist=%.0f pulses=%d recharging=%d litPillars=%d nearestLit=%.0f sanctum=%d"), Soren->CurrentHealth, Soren->MaxHealth, Soren->GetPhaseNumber(), FVector::Dist2D(Soren->GetActorLocation(), Auren->GetActorLocation()), Pulses, bRecharging ? 1 : 0, Lit, NearLit, Auren->DawnLight->bIsAtShrine ? 1 : 0); }
		UE_LOG(LogTemp, Display, TEXT("DBDTest BOT t=%.0f light=%.2f enemies=%d killed=%d nearest=%.0f deaths=%d"), Now - StartTime,
		       Auren->DawnLight->CurrentLight, EnemiesSeen, Kills, NearestD < 1e8f ? NearestD : -1.0f, Auren->GetDeathSystem()->DeathCount - Deaths0);
	}
}

void FDBDTestBot::Duel(AAurenCharacter* Auren, ASorenCharacter* Soren, ADBDCharacterBase* Nearest, float NearestD)
{
	const FVector ToSoren = Soren->GetActorLocation() - Auren->GetActorLocation();
	const float Dist = ToSoren.Size2D();

	// Out of Light: fall back to the nearest lit pillar (holy ground) and stand there until recharged.
	const float LightNow = Auren->DawnLight->CurrentLight;
	if (LightNow < BotRetreatLight) bRecharging = true;
	if (LightNow > BotRecoveredLight) bRecharging = false;
	// Phase 3 drains Light wherever Soren is (18 m), so there it holds a pillar - holy ground refills faster than the drain and
	// the Beam together cost - and fights from it, relighting the pillar when he puts it out.
	const bool bCamp = Soren->GetPhaseNumber() >= 3;
	if (bRecharging || bCamp)
	{
		ADBDArenaPillar* Best = nullptr;
		float BestD = TNumericLimits<float>::Max();
		ADBDArenaPillar* Dark = nullptr;
		float DarkD = TNumericLimits<float>::Max();
		for (TActorIterator<ADBDArenaPillar> It(Auren->GetWorld()); It; ++It)
		{
			const float D = FVector::Dist2D(It->GetActorLocation(), Auren->GetActorLocation());
			if (It->IsLit()) { if (D < BestD) { BestD = D; Best = *It; } }
			else if (D < DarkD) { DarkD = D; Dark = *It; }
		}
		APlayerController* PC = Auren->GetController<APlayerController>();
		// a strike is coming: step out of its reach (the step is a dash of 7.5 m, over in a fifth of a second)
		if (Soren->IsAttacking() && Dist < BotStepAwayRange && StepCooldown <= 0.0f && Auren->HasAbility(EDBDAbility::LightStep))
		{
			Auren->AddMovementInput(-ToSoren.GetSafeNormal2D(), 1.0f);
			Auren->ActivateLightStep();
			StepCooldown = 1.2f;
		}
		// the pillar he stands at went dark: the Beam on it lights it again
		// (from within 8 m, where a dodge or a shove leaves it: it used to give up beyond 4.5 m and run 50 m to the next pillar)
		if (Dark && DarkD < BotRelightRange && (!Best || DarkD < BestD) && PC)
		{
			PC->SetControlRotation(((Dark->GetActorLocation() + FVector(0.0f, 0.0f, 40.0f)) - (Auren->GetActorLocation() + FVector(0.0f, 0.0f, 60.0f))).Rotation());
			Auren->BeamStart();
			return;
		}
		if (Best && BestD > 150.0f)
		{
			Auren->AddMovementInput((Best->GetActorLocation() - Auren->GetActorLocation()).GetSafeNormal2D(), 1.0f);
		}
		if (bCamp && Best && BestD < 450.0f && Dist < BotBeamRange && PC)
		{
			PC->SetControlRotation(((Soren->GetActorLocation() + FVector(0.0f, 0.0f, 20.0f)) - (Auren->GetActorLocation() + FVector(0.0f, 0.0f, 60.0f))).Rotation());
			Auren->BeamStart();
		}
		else
		{
			Auren->BeamStop();
		}
		if (Dist < BotPulseRange && Auren->Pulse) Auren->Pulse->ActivatePulse();
		return;
	}

	if (APlayerController* PC = Auren->GetController<APlayerController>())
	{
		// Yaw and pitch, so the Beam finds him.
		PC->SetControlRotation(((Soren->GetActorLocation() + FVector(0.0f, 0.0f, 20.0f)) - (Auren->GetActorLocation() + FVector(0.0f, 0.0f, 60.0f))).Rotation());
	}
	const FVector Dir = ToSoren.GetSafeNormal2D();
	// Kite him: Auren is as fast as Soren is in the first two phases, and the Beam outreaches his strike and his Wrath, so
	// a careful fighter never stands where either lands. (Standing at 300 cm, the bot was struck dead every time.)
	const bool bWrath = Soren->IsAttacking() && Dist < BotKeepAway + 150.0f;
	if (Dist < BotKeepAway || bWrath) Auren->AddMovementInput(-Dir, 1.0f);
	else if (Dist > BotKeepFar) Auren->AddMovementInput(Dir, 1.0f);
	if (Dist < BotStepAwayRange && StepCooldown <= 0.0f && Auren->HasAbility(EDBDAbility::LightStep))
	{
		Auren->ActivateLightStep();
		StepCooldown = 3.0f;
	}
	// his Lurkers are Pulsed off before they reach Auren
	if (Nearest && NearestD < BotPulseRange && Auren->Pulse && Auren->Pulse->ActivatePulse()) ++Pulses;
	if (Dist < BotBeamRange && Auren->HasAbility(EDBDAbility::Beam) && LightNow > BotRetreatLight)
	{
		Auren->BeamStart();   // the Beam while there is Light to spend
	}
	else
	{
		Auren->BeamStop();
		if (Dist < BotPulseRange && Auren->Pulse && Auren->Pulse->ActivatePulse()) ++Pulses;
	}
}

void FDBDTestBot::Defend(AAurenCharacter* Auren, ADBDCharacterBase* Nearest, float NearestD, ACorruptCharacter* NearCorrupt, float NearCorruptD)
{
	// Beam a Corrupt in range unless something else is right on top of him; otherwise Pulse what is close.
	APlayerController* PC = Auren->GetController<APlayerController>();
	const bool bBeamOnCorrupt = NearCorrupt && NearCorruptD < BotBeamRange && Auren->HasAbility(EDBDAbility::Beam) && (!Nearest || Nearest == NearCorrupt || NearestD > 450.0f);
	if (bBeamOnCorrupt && PC)
	{
		const FVector Eye = Auren->GetActorLocation() + FVector(0, 0, 60.0f);
		PC->SetControlRotation((NearCorrupt->GetActorLocation() + FVector(0, 0, 60.0f) - Eye).Rotation());
		Auren->BeamStart();
	}
	else
	{
		Auren->BeamStop();
		if (Nearest && NearestD < BotPulseRange && Auren->Pulse)
		{
			Auren->ActivatePulse();
			++Pulses;
		}
	}
}

void FDBDTestBot::Finish(AAurenCharacter* Auren, float Now)
{
	UE_LOG(LogTemp, Display, TEXT("DBDTest BOT SUMMARY: seconds=%.0f seen=%d killed=%d pulses=%d deaths=%d light %.2f -> %.2f (min %.2f)"),
	       Now - StartTime, EnemiesSeen, Kills, Pulses, Auren->GetDeathSystem()->DeathCount - Deaths0, LightStart, Auren->DawnLight->CurrentLight, MinLight);
}
