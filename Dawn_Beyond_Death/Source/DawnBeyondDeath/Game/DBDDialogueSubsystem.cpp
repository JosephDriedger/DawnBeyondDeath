#include "Game/DBDDialogueSubsystem.h"

void UDBDDialogueSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	PopulateLines();
}

UWorld* UDBDDialogueSubsystem::GetTickableGameObjectWorld() const
{
	const UGameInstance* GI = GetGameInstance();
	return GI ? GI->GetWorld() : nullptr;
}

bool UDBDDialogueSubsystem::IsTickable() const
{
	return SubtitleTimeRemaining > 0.0f || CaptionTimeRemaining > 0.0f || CombatTimeRemaining > 0.0f;
}

TStatId UDBDDialogueSubsystem::GetStatId() const
{
	RETURN_QUICK_DECLARE_CYCLE_STAT(UDBDDialogueSubsystem, STATGROUP_Tickables);
}

void UDBDDialogueSubsystem::Tick(float DeltaTime)
{
	if (SubtitleTimeRemaining > 0.0f)
	{
		SubtitleTimeRemaining -= DeltaTime;
		if (SubtitleTimeRemaining <= 0.0f)
		{
			SubtitleTimeRemaining = 0.0f;
			CurrentSubtitlePriority = -1;
			OnSubtitleChanged.Broadcast(FText::GetEmpty());
		}
	}

	if (CaptionTimeRemaining > 0.0f)
	{
		CaptionTimeRemaining -= DeltaTime;
		if (CaptionTimeRemaining <= 0.0f)
		{
			CaptionTimeRemaining = 0.0f;
			OnCaptionChanged.Broadcast(FText::GetEmpty(), nullptr);
		}
	}

	if (CombatTimeRemaining > 0.0f)
	{
		CombatTimeRemaining = FMath::Max(0.0f, CombatTimeRemaining - DeltaTime);
	}
}

float UDBDDialogueSubsystem::HoldSeconds(const FText& Text)
{
	// DIALOGUE.md 0.2: 0.35s + 0.055s per character, minimum 2.0s.
	return FMath::Max(2.0f, 0.35f + 0.055f * static_cast<float>(Text.ToString().Len()));
}

bool UDBDDialogueSubsystem::TriggerLine(FName Id, float RepentanceNormalized, AActor* AtActor, bool bIgnoreCombatState)
{
	const FDBDDialogueLine* Line = Lines.Find(Id);
	if (!Line || Line->Text.IsEmpty())
	{
		return false;
	}

	if (Line->bOnce && FiredOnce.Contains(Id))
	{
		return false;
	}

	if (RepentanceNormalized >= 0.0f)
	{
		if (Line->MinRepentance >= 0.0f && RepentanceNormalized < Line->MinRepentance) return false;
		if (Line->MaxRepentance >= 0.0f && RepentanceNormalized > Line->MaxRepentance) return false;
	}

	if (Line->bCaption)
	{
		if (!AtActor) return false;
		CaptionTimeRemaining = HoldSeconds(Line->Text);
		OnCaptionChanged.Broadcast(Line->Text, AtActor);
	}
	else
	{
		// Lines never appear while Auren is in combat, and a held line only yields to a
		// strictly higher-priority one.
		if (!bIgnoreCombatState && CombatTimeRemaining > 0.0f) return false;
		if (SubtitleTimeRemaining > 0.0f && Line->Priority < CurrentSubtitlePriority) return false;

		SubtitleTimeRemaining = HoldSeconds(Line->Text);
		CurrentSubtitlePriority = Line->Priority;
		OnSubtitleChanged.Broadcast(Line->Text);
	}

	UE_LOG(LogTemp, Log, TEXT("Dialogue [%s]: %s"), *Id.ToString(), *Line->Text.ToString());

	if (Line->bOnce)
	{
		FiredOnce.Add(Id);
	}
	return true;
}

FText UDBDDialogueSubsystem::GetDeathLine(const FString& Cause) const
{
	// DIALOGUE.md 5.1 - matched loosely against the DamageCause string each attacker already passes
	// (e.g. "LurkerLunge", "SorenStrike", "LightDepleted").
	FName Id = TEXT("Death.Unknown");
	if (Cause.Contains(TEXT("Lurker")))       Id = TEXT("Death.Lurker");
	else if (Cause.Contains(TEXT("Soren")))   Id = TEXT("Death.Soren");
	else if (Cause.Contains(TEXT("Corrupt"))) Id = TEXT("Death.Corrupt");
	else if (Cause.Contains(TEXT("Fall")))    Id = TEXT("Death.Fall");
	else if (Cause.IsEmpty() || Cause.Contains(TEXT("Light"))) Id = TEXT("Death.Light");

	const FDBDDialogueLine* Line = Lines.Find(Id);
	return Line ? Line->Text : FText::GetEmpty();
}

void UDBDDialogueSubsystem::PlayDeathScreen(const FString& Cause, int32 DeathCount)
{
	// DIALOGUE.md 5.3 - deaths 1-3 get the full black-frame beat, death 4+ just fades the line in.
	const bool bFullBeat = DeathCount <= 3;
	const FText Line = GetDeathLine(Cause);
	UE_LOG(LogTemp, Log, TEXT("DeathScreen (%s, death #%d): %s"), bFullBeat ? TEXT("full") : TEXT("fade"), DeathCount, *Line.ToString());
	OnDeathLine.Broadcast(Line, bFullBeat);
}

void UDBDDialogueSubsystem::PopulateLines()
{
	auto Add = [this](const TCHAR* Id, const TCHAR* Text, int32 Priority, bool bOnce, bool bCaption = false,
	                   float MinRep = -1.0f, float MaxRep = -1.0f)
	{
		FDBDDialogueLine Line;
		Line.Id = FName(Id);
		Line.Text = FText::FromString(Text);
		Line.Priority = Priority;
		Line.bOnce = bOnce;
		Line.bCaption = bCaption;
		Line.MinRepentance = MinRep;
		Line.MaxRepentance = MaxRep;
		Lines.Add(Line.Id, MoveTemp(Line));
	};

	// ── 2. Veilwood ──────────────────────────────────────────────────────────
	Add(TEXT("Veil.Soren.01"), TEXT("He can't be reached. Not anymore. Neither could you."), 10, true);
	Add(TEXT("Veil.Soren.02"), TEXT("You spend your light on them. It doesn't come back."), 0, true);
	Add(TEXT("Veil.Soren.03"), TEXT("That one was quicker. Do you feel it?"), 0, false);
	Add(TEXT("Veil.Soren.04"), TEXT("I used to stand where the light was. It never once asked what it cost."), 0, false);
	Add(TEXT("Veil.Soren.05"), TEXT("You keep coming back to the same place. So did I."), 5, false);
	Add(TEXT("Veil.Soren.06"), TEXT("You've left a trail. Follow it, if you want to see what you are."), 5, true, false, -1.0f, 0.4f);
	Add(TEXT("Veil.Soren.07"), TEXT("You carried them. Why?"), 5, true, false, 0.6f, -1.0f);
	Add(TEXT("Veil.Restore.01"), TEXT("...thank you."), 0, true, true);

	// ── 3. Cathedral of Silence ─────────────────────────────────────────────
	Add(TEXT("Cath.Soren.01"), TEXT("You didn't fail trying to save me. You failed because you thought you could."), 20, true);
	Add(TEXT("Cath.Soren.02"), TEXT("The resurrection - it wasn't earned. You know that. Something sent you back. Not because you deserved it."), 20, true);
	Add(TEXT("Cath.Soren.03"), TEXT("I refused to pass through. They couldn't."), 20, true);
	Add(TEXT("Cath.Soren.04"), TEXT("You came back. None of it follows any rule I can find."), 20, true);
	Add(TEXT("Cath.Soren.05"), TEXT("...I did not do that."), 15, true);
	Add(TEXT("Cath.Soren.06"), TEXT("The last of it is out there. It's brighter than I remember."), 10, true);

	// ── 4. The Breaking Dawn ────────────────────────────────────────────────
	Add(TEXT("Dawn.Soren.01"), TEXT("Whatever sent you back - it won't matter. Nothing here passes through."), 25, true);
	Add(TEXT("Dawn.Soren.02"), TEXT("There it is. The part of you that can't hold."), 15, true);
	Add(TEXT("Dawn.Soren.03"), TEXT("Still. After all of this."), 15, false);
	Add(TEXT("Dawn.Soren.04"), TEXT("That isn't mine."), 25, true);

	Add(TEXT("End.Pass.01"), TEXT("I don't know what this is."), 30, true);
	Add(TEXT("End.Pass.02"), TEXT("It's warm."), 30, true);
	Add(TEXT("End.Pass.03"), TEXT("Auren - go on. I'll follow."), 30, true);
	Add(TEXT("End.Dest.01"), TEXT("You could have stopped."), 30, true);
	Add(TEXT("End.Dest.02"), TEXT("...so could I."), 30, true);

	// ── 5.1 Death screen ─────────────────────────────────────────────────────
	Add(TEXT("Death.Lurker"), TEXT("The dark was hungry, and he was the only light left."), 0, false);
	Add(TEXT("Death.Corrupt"), TEXT("It remembered being an angel too late."), 0, false);
	Add(TEXT("Death.Light"), TEXT("The last of the light went out on its own."), 0, false);
	Add(TEXT("Death.Fall"), TEXT("The world did not catch him."), 0, false);
	Add(TEXT("Death.Soren"), TEXT("He was not stopped. He chose to stop."), 0, false);
	Add(TEXT("Death.Unknown"), TEXT("It did not matter how."), 0, false);
}
