#include "Anim/DBDAnimLibrary.h"

#include "Animation/AnimSequence.h"
#include "Anim/DBDAnimInstance.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/Character.h"

namespace
{
	struct FManifestEvent
	{
		float Time;
		const TCHAR* Name;
	};

	struct FManifestEntry
	{
		const TCHAR* Character;
		const TCHAR* Asset;
		float Duration;
		bool bLoop;
		float Speed;
		int32 NumEvents;
		FManifestEvent Events[4];
	};

	const FManifestEntry GManifest[] =
	{
#include "Anim/DBDAnimManifest.inl"
	};

	const TCHAR* CharacterName(EDBDAnimCharacter Kind)
	{
		switch (Kind)
		{
		case EDBDAnimCharacter::Auren:   return TEXT("Auren");
		case EDBDAnimCharacter::Corrupt: return TEXT("Corrupt");
		case EDBDAnimCharacter::Lurker:  return TEXT("Lurker");
		default:                         return TEXT("Soren");
		}
	}

	const FManifestEntry* FindEntry(EDBDAnimCharacter Kind, const TCHAR* Asset)
	{
		for (const FManifestEntry& E : GManifest)
		{
			if (FCString::Strcmp(E.Character, CharacterName(Kind)) == 0 && FCString::Strcmp(E.Asset, Asset) == 0)
			{
				return &E;
			}
		}
		return nullptr;
	}

	/** How one named clip maps onto a baked asset, and how it blends. */
	struct FClipDef
	{
		const TCHAR* Key;
		const TCHAR* Asset;
		float BlendIn;
		float BlendOut;
		bool bLoop;
		bool bHold;
		bool bUpperWhenMoving;
	};

	struct FCharacterDef
	{
		const TCHAR* IdleKey = TEXT("Idle");
		const TCHAR* FallKey = nullptr;            // may be null
		TArray<TPair<const TCHAR*, float>> Moves;   // clip key -> natural speed (filled from the manifest)
		TArray<FClipDef> Clips;
	};

	void AddMove(FCharacterDef& Def, EDBDAnimCharacter Kind, const TCHAR* Key, const TCHAR* Asset, float Fallback, bool bLoop = true)
	{
		const float Speed = UDBDAnimLibrary::GetManifestSpeed(Kind, Asset);
		Def.Moves.Add(TPair<const TCHAR*, float>(Key, Speed > 1.0f ? Speed : Fallback));
		Def.Clips.Add({Key, Asset, 0.2f, 0.2f, bLoop, false, false});
	}

	FCharacterDef MakeDef(EDBDAnimCharacter Kind)
	{
		FCharacterDef D;
		switch (Kind)
		{
		case EDBDAnimCharacter::Auren:
			D.IdleKey = TEXT("Idle");
			D.FallKey = TEXT("Fall");
			D.Clips.Add({TEXT("Idle"), TEXT("Auren_Idle"), 0.2f, 0.2f, true, false, false});
			D.Clips.Add({TEXT("Fall"), TEXT("Auren_Fall_Loop"), 0.2f, 0.2f, true, false, false});
			AddMove(D, Kind, TEXT("Walk"), TEXT("Auren_Unarmed_Walk_Fwd"), 125.0f);
			AddMove(D, Kind, TEXT("Jog"), TEXT("Auren_Unarmed_Jog_Fwd"), 400.0f);
			AddMove(D, Kind, TEXT("Sprint"), TEXT("Auren_Sprint"), 700.0f);
			D.Clips.Add({TEXT("Jump"), TEXT("Auren_Jump"), 0.05f, 0.25f, false, false, false});
			D.Clips.Add({TEXT("Land"), TEXT("Auren_Land"), 0.04f, 0.25f, false, false, true});
			D.Clips.Add({TEXT("Pulse"), TEXT("Auren_Pulse"), 0.08f, 0.22f, false, false, true});
			D.Clips.Add({TEXT("Beam"), TEXT("Auren_Beam_Loop"), 0.15f, 0.20f, true, false, true});
			D.Clips.Add({TEXT("Attack1"), TEXT("Auren_Attack_01"), 0.08f, 0.2f, false, false, true});
			D.Clips.Add({TEXT("Attack2"), TEXT("Auren_Attack_02"), 0.08f, 0.2f, false, false, true});
			D.Clips.Add({TEXT("Charged"), TEXT("Auren_ChargedAttack"), 0.1f, 0.25f, false, false, false});
			D.Clips.Add({TEXT("Dash"), TEXT("Auren_Dash"), 0.06f, 0.2f, false, false, false});
			D.Clips.Add({TEXT("HitFront"), TEXT("Auren_HitReact_Front_Lgt_01"), 0.05f, 0.2f, false, false, true});
			D.Clips.Add({TEXT("HitBack"), TEXT("Auren_HitReact_Back_Med_01"), 0.05f, 0.25f, false, false, true});
			D.Clips.Add({TEXT("Death"), TEXT("Auren_Death_Front_01"), 0.08f, 0.2f, false, true, false});
			D.Clips.Add({TEXT("KneelStart"), TEXT("Auren_Kneel_Start"), 0.2f, 0.2f, false, true, false});
			D.Clips.Add({TEXT("KneelLoop"), TEXT("Auren_Kneel_Loop"), 0.2f, 0.25f, true, false, false});
			D.Clips.Add({TEXT("KneelEnd"), TEXT("Auren_Kneel_End"), 0.15f, 0.25f, false, false, true});
			D.Clips.Add({TEXT("Resurrect"), TEXT("Auren_Resurrect"), 0.3f, 0.5f, false, false, false});
			D.Clips.Add({TEXT("TakeLantern"), TEXT("Auren_TakeLantern"), 0.3f, 0.4f, false, false, false});
			break;

		case EDBDAnimCharacter::Corrupt:
			D.IdleKey = TEXT("Idle");
			D.FallKey = nullptr;
			D.Clips.Add({TEXT("Idle"), TEXT("Corrupt_Idle"), 0.2f, 0.2f, true, false, false});
			AddMove(D, Kind, TEXT("Walk"), TEXT("Corrupt_Walking"), 150.0f);
			AddMove(D, Kind, TEXT("Run"), TEXT("Corrupt_Running"), 300.0f);
			D.Clips.Add({TEXT("Attack"), TEXT("Corrupt_Attack"), 0.12f, 0.25f, false, false, false});
			D.Clips.Add({TEXT("Hit"), TEXT("Corrupt_HIt"), 0.06f, 0.25f, false, false, false});
			D.Clips.Add({TEXT("Death"), TEXT("Corrupt_Death"), 0.1f, 0.2f, false, true, false});
			D.Clips.Add({TEXT("KneelLoop"), TEXT("Corrupt_Kneel_Loop"), 0.25f, 0.4f, true, false, false});
			D.Clips.Add({TEXT("Purify"), TEXT("Corrupt_Purify"), 0.3f, 0.5f, false, true, false});
			break;

		case EDBDAnimCharacter::Lurker:
			D.IdleKey = TEXT("Idle");
			D.FallKey = nullptr;
			D.Clips.Add({TEXT("Idle"), TEXT("Lurker_Idle"), 0.2f, 0.2f, true, false, false});
			AddMove(D, Kind, TEXT("Walk"), TEXT("Lurker_Walking"), 200.0f);
			AddMove(D, Kind, TEXT("Run"), TEXT("Lurker_Running"), 544.0f);
			D.Clips.Add({TEXT("Attack"), TEXT("Lurker_Attack"), 0.06f, 0.25f, false, false, false});
			D.Clips.Add({TEXT("Hit"), TEXT("Lurker_Hit"), 0.05f, 0.2f, false, false, false});
			D.Clips.Add({TEXT("Death"), TEXT("Lurker_Death"), 0.08f, 0.2f, false, true, false});
			break;

		case EDBDAnimCharacter::Soren:
		default:
			D.IdleKey = TEXT("Idle");
			D.FallKey = nullptr;
			D.Clips.Add({TEXT("Idle"), TEXT("Soren_Idle"), 0.3f, 0.3f, true, false, false});
			D.Clips.Add({TEXT("Watch"), TEXT("Soren_Watch"), 0.3f, 0.3f, true, false, false});
			AddMove(D, Kind, TEXT("Walk"), TEXT("Soren_Walk"), 200.0f);
			AddMove(D, Kind, TEXT("Run"), TEXT("Soren_Run"), 350.0f);
			D.Clips.Add({TEXT("Strike"), TEXT("Soren_Strike"), 0.1f, 0.25f, false, false, false});
			D.Clips.Add({TEXT("Wrath"), TEXT("Soren_Wrath"), 0.2f, 0.3f, false, false, false});
			D.Clips.Add({TEXT("Finishing"), TEXT("Soren_Finishing"), 0.25f, 0.4f, false, true, false});
			D.Clips.Add({TEXT("Kneel"), TEXT("Soren_Kneel"), 0.25f, 0.3f, false, true, false});
			// The memories (SOREN.md)
			D.Clips.Add({TEXT("Laugh"), TEXT("Soren_Laugh"), 0.3f, 0.4f, false, false, false});
			D.Clips.Add({TEXT("HandOver"), TEXT("Soren_HandOver"), 0.3f, 0.4f, false, false, false});
			D.Clips.Add({TEXT("HideHand"), TEXT("Soren_HideHand"), 0.3f, 0.4f, false, false, false});
			D.Clips.Add({TEXT("StepBack"), TEXT("Soren_StepBack"), 0.25f, 0.4f, false, false, false});
			D.Clips.Add({TEXT("KneelLoop"), TEXT("Soren_Kneel_Loop"), 0.3f, 0.4f, true, false, false});
			break;
		}
		return D;
	}
}

float UDBDAnimLibrary::GetManifestSpeed(EDBDAnimCharacter Kind, const TCHAR* Asset)
{
	const FManifestEntry* E = FindEntry(Kind, Asset);
	return E ? E->Speed : 0.0f;
}

float UDBDAnimLibrary::GetManifestDuration(EDBDAnimCharacter Kind, const TCHAR* Asset)
{
	const FManifestEntry* E = FindEntry(Kind, Asset);
	return E ? E->Duration : 0.0f;
}

void UDBDAnimLibrary::PreloadClips(EDBDAnimCharacter Kind, TArray<TObjectPtr<UObject>>& Out)
{
	const FString Folder = FString::Printf(TEXT("/Game/Characters/%s/Animations"), CharacterName(Kind));
	for (const FClipDef& C : MakeDef(Kind).Clips)
	{
		if (UAnimSequence* Seq = LoadObject<UAnimSequence>(nullptr, *FString::Printf(TEXT("%s/%s.%s"), *Folder, C.Asset, C.Asset)))
		{
			Out.Add(Seq);
		}
	}
}

UDBDAnimInstance* UDBDAnimLibrary::InstallNativeAnimation(ACharacter* Character, EDBDAnimCharacter Kind)
{
	if (!Character || !Character->GetMesh())
	{
		return nullptr;
	}

	const FCharacterDef Def = MakeDef(Kind);
	const FString Folder = FString::Printf(TEXT("/Game/Characters/%s/Animations"), CharacterName(Kind));

	TMap<FName, FDBDClip> Clips;
	for (const FClipDef& C : Def.Clips)
	{
		const FString Path = FString::Printf(TEXT("%s/%s.%s"), *Folder, C.Asset, C.Asset);
		UAnimSequence* Seq = LoadObject<UAnimSequence>(nullptr, *Path);
		if (!Seq)
		{
			UE_LOG(LogTemp, Warning, TEXT("DBDAnim: missing sequence %s"), *Path);
			continue;
		}
		FDBDClip Clip;
		Clip.Sequence = Seq;
		Clip.BlendIn = C.BlendIn;
		Clip.BlendOut = C.BlendOut;
		Clip.bLoop = C.bLoop;
		Clip.bHoldLast = C.bHold;
		Clip.bUpperBodyWhenMoving = C.bUpperWhenMoving;
		if (const FManifestEntry* E = FindEntry(Kind, C.Asset))
		{
			for (int32 i = 0; i < E->NumEvents; ++i)
			{
				FDBDClipEvent Ev;
				Ev.Time = E->Events[i].Time;
				Ev.Name = FName(E->Events[i].Name);
				Clip.Events.Add(Ev);
			}
		}
		Clips.Add(C.Key, Clip);
	}

	TArray<FDBDMoveClip> Moves;
	for (const TPair<const TCHAR*, float>& M : Def.Moves)
	{
		if (Clips.Contains(M.Key))
		{
			FDBDMoveClip Move;
			Move.Clip = M.Key;
			Move.NaturalSpeed = M.Value;
			Moves.Add(Move);
		}
	}

	USkeletalMeshComponent* Mesh = Character->GetMesh();
	Mesh->SetAnimInstanceClass(UDBDAnimInstance::StaticClass());
	UDBDAnimInstance* Instance = Cast<UDBDAnimInstance>(Mesh->GetAnimInstance());
	if (!Instance)
	{
		UE_LOG(LogTemp, Warning, TEXT("DBDAnim: native anim instance was not created for %s"), *Character->GetName());
		return nullptr;
	}
	Instance->Configure(Clips, Def.IdleKey, Moves, Def.FallKey ? FName(Def.FallKey) : NAME_None, TEXT("Spine02"));
	return Instance;
}
