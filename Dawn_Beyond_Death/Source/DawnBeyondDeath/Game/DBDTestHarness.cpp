#include "Game/DBDTestHarness.h"

#include "Anim/DBDAnimInstance.h"
#include "Characters/AurenCharacter.h"
#include "Characters/CorruptCharacter.h"
#include "Characters/LurkerCharacter.h"
#include "Characters/SorenCharacter.h"
#include "Engine/Engine.h"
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
	if (!Auren)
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

	// active walks (camera-space input)
	if (APlayerController* PC = Auren->GetController<APlayerController>())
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

	if (V == TEXT("shot"))
	{
		const FString Path = FPaths::ProjectSavedDir() / TEXT("Screenshots") / (TEXT("DBD_") + Step.Args + TEXT(".png"));
		FScreenshotRequest::RequestScreenshot(Path, false, false);
	}
	else if (V == TEXT("quit"))
	{
		FPlatformMisc::RequestExit(false);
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
