#include "Characters/SorenCharacter.h"
#include "Characters/AurenCharacter.h"
#include "Components/GraceComponent.h"
#include "Components/DawnLightComponent.h"
#include "Components/RepentanceComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Anim/DBDAnimInstance.h"

ASorenCharacter::ASorenCharacter()
{
    PrimaryActorTick.bCanEverTick = true;

    // Soren is powerful — high health befitting a fallen Angel
    MaxHealth    = 250.0f;
    CurrentHealth = 250.0f;

    GetCharacterMovement()->MaxWalkSpeed = 350.0f;
}

void ASorenCharacter::BeginPlay()
{
    Super::BeginPlay();
    // Start in Cinematic phase — combat doesn't begin until BeginBossFight() is called
    Phase = ESorenPhase::Cinematic;

    if (bUseNativeAnimation)
    {
        NativeAnim = UDBDAnimLibrary::InstallNativeAnimation(this, EDBDAnimCharacter::Soren);
        if (NativeAnim)
        {
            NativeAnim->OnClipEvent.AddDynamic(this, &ASorenCharacter::HandleClipEvent);
            NativeAnim->OnClipFinished.AddDynamic(this, &ASorenCharacter::HandleClipFinished);
            NativeAnim->LatchExemptClips.Add(TEXT("Finishing"));
            NativeAnim->SetIdleClip(TEXT("Watch"));     // regional encounters: he watches
        }
    }
}

// ── Animation ────────────────────────────────────────────────────────────────

float ASorenCharacter::PlayStrikeAnimation()
{
    return NativeAnim ? NativeAnim->PlayClip(TEXT("Strike")) : 0.0f;
}

float ASorenCharacter::PlayWrathAnimation()
{
    return NativeAnim ? NativeAnim->PlayClip(TEXT("Wrath")) : 0.0f;
}

float ASorenCharacter::PlayKneelAnimation()
{
    if (!NativeAnim) return 0.0f;
    return NativeAnim->PlayClip(TEXT("Kneel"));
}

void ASorenCharacter::SetWatching(bool bWatching)
{
    if (NativeAnim)
    {
        NativeAnim->SetIdleClip(bWatching ? TEXT("Watch") : TEXT("Idle"));
    }
}

void ASorenCharacter::HandleClipEvent(FName ClipName, FName EventName)
{
    if (EventName == TEXT("Strike"))
    {
        OnSorenStrike.Broadcast();
        ApplyStrikeDamageToPlayer();
    }
    else if (EventName == TEXT("WrathRelease"))
    {
        OnSorenWrath.Broadcast();
        ApplyWrathDamageToPlayer();
    }
}

void ASorenCharacter::HandleClipFinished(FName ClipName)
{
    if (ClipName == TEXT("Finishing") && Phase == ESorenPhase::FinishingMove)
    {
        FinishingMoveComplete();
    }
    else if (ClipName == TEXT("Kneel") && NativeAnim)
    {
        NativeAnim->PlayClip(TEXT("KneelLoop"));
    }
}

// ── Phase Control ─────────────────────────────────────────────────────────────

void ASorenCharacter::BeginBossFight()
{
    if (Phase != ESorenPhase::Cinematic) return;

    Phase = ESorenPhase::Engaged;
    SetWatching(false);
    bLossTriggered = false;
    CurrentHealth  = MaxHealth; // Reset HP — the fight begins fresh

    UE_LOG(LogTemp, Log, TEXT("ASorenCharacter: Boss fight begun."));
}

void ASorenCharacter::FinishingMoveComplete()
{
    if (Phase != ESorenPhase::FinishingMove) return;

    Phase = ESorenPhase::Resolved;
    ResolveWithDawn();
}

// ── Damage Override ───────────────────────────────────────────────────────────

void ASorenCharacter::ApplyDamage(float Amount, AActor* DamageCauser, const FString& DamageCause)
{
    // Only take damage while the fight is active
    if (Phase != ESorenPhase::Engaged) return;

    Super::ApplyDamage(Amount, DamageCauser, DamageCause);

    // Check scripted-loss threshold
    if (!bLossTriggered && GetHealthNormalized() <= ScriptedLossThreshold)
    {
        TriggerScriptedLoss();
    }
}

// ── Scripted Loss ─────────────────────────────────────────────────────────────

void ASorenCharacter::TriggerScriptedLoss()
{
    if (bLossTriggered) return;

    bLossTriggered = true;
    Phase          = ESorenPhase::ScriptedLoss;

    // Stop Soren from taking further damage during the sequence
    // (Phase check in ApplyDamage handles this)

    // Broadcast — Blueprint plays Auren's "knocked down" sequence
    OnScriptedLossTriggered.Broadcast();

    UE_LOG(LogTemp, Log, TEXT("ASorenCharacter: Scripted loss triggered at %.0f%% HP."),
        GetHealthNormalized() * 100.0f);

    // Brief delay, then transition to finishing move
    // Blueprint is expected to call FinishingMoveStarted after Auren's fall anim
    FTimerHandle FinishingMoveTimer;
    GetWorld()->GetTimerManager().SetTimer(
        FinishingMoveTimer, this, &ASorenCharacter::BeginFinishingMove, 2.0f, false);
}

void ASorenCharacter::BeginFinishingMove()
{
    Phase = ESorenPhase::FinishingMove;
    OnFinishingMoveStarted.Broadcast();
    if (NativeAnim)
    {
        NativeAnim->PlayClip(TEXT("Finishing"));     // FinishingMoveComplete fires when the clip lands
    }

    UE_LOG(LogTemp, Log, TEXT("ASorenCharacter: Finishing move started."));
    // Blueprint drives: Soren plays finishing move anim, speaks final line,
    // then calls FinishingMoveComplete() from the anim notify.
}

void ASorenCharacter::ResolveWithDawn()
{
    // The dawn fires — find Auren and grant Grace
    if (AAurenCharacter* Auren = Cast<AAurenCharacter>(FindPlayer()))
    {
        // Full light restore — this is the Grace event, not earned healing
        if (UDawnLightComponent* Light = Auren->DawnLight)
        {
            Light->RestoreLight(1.0f);
        }

        // Grant Grace — this is the reason death exists in this world
        if (UGraceComponent* Grace = Auren->GetGraceSystem())
        {
            Grace->AddGrace(GraceOnResolution);
        }

        // Repentance resolves — Auren's journey through the region is complete
        if (URepentanceComponent* Rep = Auren->GetRepentanceSystem())
        {
            Rep->ResolveRepentance(100.0f); // Full resolve at journey's end
        }
    }

    OnFightResolved.Broadcast();
    UE_LOG(LogTemp, Log, TEXT("ASorenCharacter: Dawn resolved. Grace granted."));

    // Soren departs — doesn't die, doesn't despawn immediately (Blueprint controls this)
}

// ── Death Safety Net ──────────────────────────────────────────────────────────

void ASorenCharacter::OnDeath_Implementation(AActor* DamageCauser, const FString& Cause)
{
    // Soren cannot die from combat — if HP reaches zero without the threshold
    // firing (edge case), treat it as if the threshold was just crossed.
    if (!bLossTriggered)
    {
        TriggerScriptedLoss();
    }
    // Do NOT call Super — Soren has no death state, only resolution.
}

// ── Attack Helpers ────────────────────────────────────────────────────────────

void ASorenCharacter::ApplyStrikeDamageToPlayer()
{
    if (Phase != ESorenPhase::Engaged) return;

    if (ADBDCharacterBase* Player = Cast<ADBDCharacterBase>(FindPlayer()))
    {
        Player->ApplyDamage(StrikeDamage, this, TEXT("SorenStrike"));
    }
}

void ASorenCharacter::ApplyWrathDamageToPlayer()
{
    if (Phase != ESorenPhase::Engaged) return;

    if (ADBDCharacterBase* Player = Cast<ADBDCharacterBase>(FindPlayer()))
    {
        Player->ApplyDamage(WrathDamage, this, TEXT("SorenWrath"));
    }
}

// ── Utilities ─────────────────────────────────────────────────────────────────

AActor* ASorenCharacter::FindPlayer() const
{
    APlayerController* PC = GetWorld()->GetFirstPlayerController();
    return PC ? PC->GetPawn() : nullptr;
}
