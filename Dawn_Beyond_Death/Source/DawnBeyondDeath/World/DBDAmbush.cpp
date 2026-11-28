#include "World/DBDAmbush.h"

#include "Characters/AurenCharacter.h"
#include "Characters/CorruptCharacter.h"
#include "Characters/LurkerCharacter.h"
#include "Components/DawnLightComponent.h"
#include "Components/DeathSystemComponent.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "ProceduralMeshComponent.h"
#include "World/DBDMeshBuilder.h"
#include "Components/PointLightComponent.h"
#include "Engine/StaticMesh.h"
#include "EngineUtils.h"
#include "Game/DBDAssets.h"
#include "Game/DBDAudio.h"
#include "Game/DBDGameInstance.h"
#include "Game/DBDHUD.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "World/DBDImpactShake.h"
#include "World/DBDRegionActor.h"

TWeakObjectPtr<ADBDAmbush> ADBDAmbush::Active;

namespace DBDAmbushTuning
{
	/** Auren this far inside the ring's edge (cm) starts it: well inside, so the thorns never rise through him. */
	constexpr float TriggerInset = 350.0f;
	constexpr float RiseSeconds = 1.1f;
	constexpr float SinkSeconds = 2.2f;
	/** Between the ring closing and the first wave, and between a wave and the next. */
	constexpr float FirstWaveDelay = 1.0f;
	constexpr float NextWaveDelay = 2.5f;
	/** Between one of a wave clawing up and the next. */
	constexpr float RiseInterval = 0.6f;
	/** Risen Lurkers take this many times the usual to put down (the dark that raised them holds them up). */
	constexpr float RisenHealth = 1.6f;
	/** Auren comes into the ring with at least this much Light (it rises, and a breath of Light meets it). */
	constexpr float MinStartLight = 0.5f;
	/** Fallen here this many times and the thorns stay down: the dark lets him pass. Nobody is held at one ring forever. */
	constexpr int32 PassAfterFalls = 3;
	/** The next wave rises when this many of the last are still standing. */
	constexpr int32 NextWaveWhenStanding = 1;
	/** Light back when the ring falls, and from the Grace after two falls. */
	constexpr float ClearLight = 0.35f;
	constexpr float GraceLight = 0.25f;
	/** Out of the ring by more than this (cm) while it stands (it should not happen: the wall is solid) - it lets go. */
	constexpr float LeftBehind = 1500.0f;
	constexpr int32 ThornCount = 44;
	constexpr int32 InnerThornCount = 30;
	constexpr int32 WallSegments = 32;
}

namespace
{
	/** The saved beat for the Nth fall at an ambush: Amb.<Id>.Fell, .Fell2, .Fell3 (the first two kept from before). */
	FName DBDAmbushFallBeat(const FString& Base, int32 N)
	{
		return FName(*(N <= 1 ? Base + TEXT(".Fell") : FString::Printf(TEXT("%s.Fell%d"), *Base, N)));
	}

	int32 DBDAmbushFalls(const UDBDGameInstance* GI, const FString& Base)
	{
		int32 N = 0;
		while (GI && N < DBDAmbushTuning::PassAfterFalls && GI->HasStoryBeatFired(DBDAmbushFallBeat(Base, N + 1))) ++N;
		return N;
	}
}

ADBDAmbush::ADBDAmbush()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.TickInterval = 0.2f;     // only watching for Auren until it rises

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);
	RingRoot = CreateDefaultSubobject<USceneComponent>(TEXT("RingRoot"));
	RingRoot->SetupAttachment(Root);

	Thorns = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("Thorns"));
	Thorns->SetupAttachment(RingRoot);
	Thorns->SetMobility(EComponentMobility::Movable);
	Thorns->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Thorns->SetCastShadow(true);

	Veins = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("Veins"));
	Veins->SetupAttachment(RingRoot);
	Veins->SetMobility(EComponentMobility::Movable);
	Veins->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Veins->SetCastShadow(false);

	Wall = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("Wall"));
	Wall->SetupAttachment(RingRoot);
	Wall->SetMobility(EComponentMobility::Movable);
	Wall->SetHiddenInGame(true);
	Wall->SetCastShadow(false);
	Wall->SetCollisionProfileName(TEXT("BlockAll"));
	Wall->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);     // the camera may look over it
	Wall->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	Glow = CreateDefaultSubobject<UPointLightComponent>(TEXT("Glow"));
	Glow->SetupAttachment(Root);
	Glow->SetRelativeLocation(FVector(0.0f, 0.0f, 350.0f));
	Glow->SetLightColor(DBDPalette::Violet);
	Glow->SetAttenuationRadius(2600.0f);
	Glow->SetCastShadows(false);
	Glow->SetIntensity(0.0f);
}

void ADBDAmbush::Configure(const FDBDAmbushSpawn& InSpawn)
{
	Spawn = InSpawn;
}

FName ADBDAmbush::ClearedBeat() const
{
	return FName(*FString::Printf(TEXT("Amb.%s"), *Spawn.Id.ToString()));
}

ADBDAmbush* ADBDAmbush::GetActive(const UWorld* World)
{
	ADBDAmbush* A = Active.Get();
	return A && A->GetWorld() == World && A->IsActive() ? A : nullptr;
}

AAurenCharacter* ADBDAmbush::GetAuren() const
{
	return Cast<AAurenCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));
}

FVector ADBDAmbush::GroundAt(float X, float Y) const
{
	for (TActorIterator<ADBDRegionActor> It(GetWorld()); It; ++It)
	{
		return FVector(X, Y, It->GetGroundHeight(X, Y));
	}
	return FVector(X, Y, GetActorLocation().Z);
}

void ADBDAmbush::BeginPlay()
{
	Super::BeginPlay();

	const UDBDGameInstance* GI = Cast<UDBDGameInstance>(GetGameInstance());
	if (GI && !Spawn.Id.IsNone() && GI->HasStoryBeatFired(ClearedBeat()))
	{
		Destroy();      // driven back before (this run, or the run a Continue resumed)
		return;
	}
	BuildRing();
	SetRingRaise(0.0f);
}

void ADBDAmbush::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	// streamed out (or the level ends) while it stands: the risen go with it
	for (const TWeakObjectPtr<AEnemyCharacterBase>& E : Risen)
	{
		if (E.IsValid()) E->Destroy();
	}
	Risen.Reset();
	if (Active.Get() == this) Active.Reset();
	Super::EndPlay(EndPlayReason);
}

void ADBDAmbush::BuildRing()
{
	using namespace DBDAmbushTuning;
	if (bBuilt) return;
	bBuilt = true;

	// The thorns: curved spikes of the region's dark stone, leaning out, each on the ground under it (the ring crosses slopes
	// and steps). The veins: thin threads of violet light up their inner faces, and a line of it on the ground at their foot -
	// Soren's wounds, grown out of the earth. (Procedural meshes: the region's materials are not built for instancing.)
	FDBDMeshBuilder Stone;
	FDBDMeshBuilder Light;
	FRandomStream R(GetTypeHash(Spawn.Id) ^ 0x5eed);     // the same thorns every time for the same place
	const float Rad = Spawn.Radius;
	const FVector Centre = GetActorLocation();
	const FColor StoneCol = DBDColor(40, 0, 160);          // dark tint, no ember, sooted
	const FColor VeinCol(140, 76, 255, 255);
	auto GroundZ = [&](const FVector& Dir, float AtRadius)
	{
		return GroundAt(Centre.X + Dir.X * AtRadius, Centre.Y + Dir.Y * AtRadius).Z - Centre.Z;
	};
	auto Thorn = [&](float Angle, float AtRadius, float Height, float Width, float LeanDeg, bool bVeined)
	{
		const FVector Dir(FMath::Cos(Angle), FMath::Sin(Angle), 0.0f);
		const FVector Base(Dir.X * AtRadius, Dir.Y * AtRadius, GroundZ(Dir, AtRadius) - 40.0f);
		const float Lean = FMath::Tan(FMath::DegreesToRadians(LeanDeg));
		const FVector Mid = Base + FVector(0, 0, Height * 0.55f) + Dir * (Height * 0.55f * Lean * 0.6f);
		const FVector Tip = Base + FVector(0, 0, Height) + Dir * (Height * Lean);
		Stone.Tube(DBDSection::DarkStone, {Base, Mid, Tip}, {Width * 0.5f, Width * 0.26f, 3.0f}, 7, StoneCol, 0.12f, R.GetUnsignedInt(), true, false);
		if (!bVeined) return;
		// a thread up the face that looks in at him, standing just off the stone
		const FVector In = -Dir;
		const FVector Side = FVector::CrossProduct(Dir, FVector::UpVector) * R.FRandRange(-0.2f, 0.2f);
		auto OnFace = [&](const FVector& P, float HalfWidth) { return P + (In + Side) * (HalfWidth + 2.0f); };
		Light.Tube(DBDSection::Glow, {OnFace(Base + FVector(0, 0, 40), Width * 0.5f), OnFace(Mid, Width * 0.26f), OnFace(FMath::Lerp(Mid, Tip, 0.6f), 8.0f)},
		           {5.0f, 3.5f, 1.5f}, 4, VeinCol, 0.0f, R.GetUnsignedInt(), false, false);
	};
	for (int32 i = 0; i < ThornCount; ++i)
	{
		const float A = 2.0f * PI * (i + R.FRandRange(-0.3f, 0.3f)) / ThornCount;
		Thorn(A, Rad + R.FRandRange(-60.0f, 60.0f), R.FRandRange(320.0f, ThornHeight), R.FRandRange(110.0f, 170.0f), R.FRandRange(8.0f, 22.0f), true);
	}
	for (int32 i = 0; i < InnerThornCount; ++i)
	{
		const float A = 2.0f * PI * (i + 0.5f + R.FRandRange(-0.4f, 0.4f)) / InnerThornCount;
		Thorn(A, Rad - R.FRandRange(80.0f, 200.0f), R.FRandRange(120.0f, 240.0f), R.FRandRange(60.0f, 100.0f), R.FRandRange(18.0f, 38.0f), i % 2 == 0);
	}
	// the line on the ground where the ring stands
	{
		TArray<FVector> Line;
		TArray<float> Radii;
		const int32 N = 72;
		for (int32 i = 0; i <= N; ++i)
		{
			const float A = 2.0f * PI * i / N;
			const FVector Dir(FMath::Cos(A), FMath::Sin(A), 0.0f);
			const float At = Rad - 140.0f;
			Line.Add(FVector(Dir.X * At, Dir.Y * At, GroundZ(Dir, At) + 6.0f));
			Radii.Add(7.0f);
		}
		Light.Tube(DBDSection::Glow, Line, Radii, 4, VeinCol, 0.0f, 1, false, false);
	}

	auto Commit = [](UProceduralMeshComponent* Mesh, FDBDMeshBuilder& B, UMaterialInterface* Material)
	{
		int32 Index = 0;
		for (int32 S = 0; S < DBDSection::Count; ++S)
		{
			FDBDSectionData& D = B.Sections[S];
			if (D.IsEmpty()) continue;
			Mesh->CreateMeshSection(Index, D.Verts, D.Tris, D.Normals, D.UVs, D.Colors, TArray<FProcMeshTangent>(), false);
			if (Material) Mesh->SetMaterial(Index, Material);
			++Index;
		}
	};
	Commit(Thorns, Stone, StoneMaterial ? StoneMaterial.Get() : LoadObject<UMaterialInterface>(nullptr, DBDAssets::DarkStoneMaterialPath));
	Commit(Veins, Light, DBDAssets::MakeGlow(this, DBDPalette::Violet, 4.0f));

	// The wall: overlapping slabs round the circle, tall enough not to jump, on the ground under each. Never seen.
	Wall->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube")));
	const float SegLen = 2.0f * PI * Rad / WallSegments * 1.2f;
	for (int32 i = 0; i < WallSegments; ++i)
	{
		const float A = 2.0f * PI * i / WallSegments;
		const FVector Dir(FMath::Cos(A), FMath::Sin(A), 0.0f);
		const FRotator Rot(0.0f, FMath::RadiansToDegrees(A) + 90.0f, 0.0f);
		Wall->AddInstance(FTransform(Rot, FVector(Dir.X * Rad, Dir.Y * Rad, GroundZ(Dir, Rad) + 250.0f), FVector(SegLen / 100.0f, 0.6f, 9.0f)));
	}
}

void ADBDAmbush::SetRingRaise(float Alpha)
{
	// below the ground when down (and hidden, so nothing pokes through a slope), up when risen
	const float A = FMath::Clamp(Alpha, 0.0f, 1.0f);
	RingRoot->SetRelativeLocation(FVector(0.0f, 0.0f, -(ThornHeight + 80.0f) * (1.0f - A)));
	Thorns->SetVisibility(A > 0.0f);
	Veins->SetVisibility(A > 0.0f);
	Glow->SetIntensity(5000.0f * A);
}

void ADBDAmbush::SetWallSolid(bool bSolid)
{
	Wall->SetCollisionEnabled(bSolid ? ECollisionEnabled::QueryAndPhysics : ECollisionEnabled::NoCollision);
}

void ADBDAmbush::Trigger()
{
	if (State == EState::Waiting) Begin();
}

void ADBDAmbush::Begin()
{
	ADBDAmbush* Other = Active.Get();
	if (Other && Other != this && Other->IsActive()) return;      // one at a time

	AAurenCharacter* Auren = GetAuren();
	UDBDGameInstance* GI = Cast<UDBDGameInstance>(GetGameInstance());
	const FString Base = ClearedBeat().ToString();
	const int32 Falls = DBDAmbushFalls(GI, Base);

	// Fallen here three times: the thorns stay down. The ring counts as driven back (no Light for it), and the road goes on.
	if (Falls >= DBDAmbushTuning::PassAfterFalls)
	{
		if (GI && !Spawn.Id.IsNone()) GI->RegisterStoryBeatFired(ClearedBeat());
		DBDAudio::Play(this, TEXT("Grace"), 0.6f, 0.9f);
		if (APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0))
		{
			if (ADBDHUD* HUD = PC->GetHUD<ADBDHUD>())
			{
				HUD->ShowHint(NSLOCTEXT("DBDAmbush", "PassTitle", "Grace"), NSLOCTEXT("DBDAmbush", "PassHint", "The thorns stir, and stay down. The dark lets you pass."));
			}
		}
		UE_LOG(LogTemp, Display, TEXT("DBDAmbush PASS %s: fallen %d times, the ring stays down"), *Spawn.Id.ToString(), Falls);
		State = EState::Done;
		Destroy();
		return;
	}

	Active = this;
	State = EState::Rising;
	StateTime = 0.0f;
	NextWave = 0;
	Queue.Reset();
	RiseCount = 0;
	NextRiseAt = 0.0f;
	NextWaveAt = DBDAmbushTuning::RiseSeconds + DBDAmbushTuning::FirstWaveDelay;
	StartedAt = GetWorld()->GetTimeSeconds();
	PrimaryActorTick.TickInterval = 0.0f;
	DeathsAtStart = Auren && Auren->GetDeathSystem() ? Auren->GetDeathSystem()->DeathCount : 0;
	LightAtStart = Auren && Auren->DawnLight ? Auren->DawnLight->GetLightNormalized() : 0.0f;
	if (Auren && Auren->DawnLight && LightAtStart < DBDAmbushTuning::MinStartLight)
	{
		Auren->DawnLight->RestoreLight(DBDAmbushTuning::MinStartLight - LightAtStart);
	}

	// The Grace after two falls here: the last wave never rises, those that do are no stronger than any other, and the
	// light comes down on him.
	LastWave = Spawn.Waves.Num() - 1;
	bGraced = Falls >= 2;
	if (bGraced)
	{
		LastWave = FMath::Max(0, Spawn.Waves.Num() - 2);
		if (Auren && Auren->DawnLight) Auren->DawnLight->RestoreLight(DBDAmbushTuning::GraceLight);
		DBDAudio::Play(this, TEXT("Grace"));
		if (APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0))
		{
			if (ADBDHUD* HUD = PC->GetHUD<ADBDHUD>())
			{
				HUD->ShowHint(NSLOCTEXT("DBDAmbush", "GraceTitle", "Grace"), NSLOCTEXT("DBDAmbush", "GraceHint", "Light falls through the thorns. The dark is fewer here."));
			}
		}
		UE_LOG(LogTemp, Display, TEXT("DBDAmbush GRACE %s: the last wave will not rise"), *Spawn.Id.ToString());
	}

	SetWallSolid(true);
	DBDAudio::Play(this, TEXT("Soren_Wrath"), 0.8f, 0.8f);
	DBDAudio::Play(this, TEXT("Rumble"), 0.9f, 0.9f);
	if (APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0))
	{
		if (UDBDImpactShake* Shake = UDBDImpactShake::Get(PC)) Shake->Kick(0.45f);
	}
	UE_LOG(LogTemp, Display, TEXT("DBDAmbush START %s waves=%d light=%.2f"), *Spawn.Id.ToString(), LastWave + 1, LightAtStart);
}

void ADBDAmbush::SpawnWave(int32 Index)
{
	if (!Spawn.Waves.IsValidIndex(Index)) return;
	const FDBDAmbushWave& W = Spawn.Waves[Index];
	// they claw up one after another (Tick), not all at once: Lurkers first, then the Spitters, the Corrupts last
	for (int32 i = 0; i < W.Lurkers; ++i) Queue.Add(0);
	for (int32 i = 0; i < W.Spitters; ++i) Queue.Add(1);
	for (int32 i = 0; i < W.Corrupts; ++i) Queue.Add(2);
	DBDAudio::Play(this, W.Corrupts == 0 ? TEXT("Rumble") : TEXT("Corrupt_Moan"), 0.6f, 1.1f);
	UE_LOG(LogTemp, Display, TEXT("DBDAmbush WAVE %s %d/%d: %d lurkers, %d spitters, %d corrupts"), *Spawn.Id.ToString(), Index + 1, LastWave + 1, W.Lurkers, W.Spitters, W.Corrupts);
}

void ADBDAmbush::SpawnOne(uint8 Kind)
{
	const bool bCorrupt = Kind == 2;
	const bool bSpitter = Kind == 1;
	UClass* Class = LoadClass<AActor>(nullptr, bCorrupt ? TEXT("/Game/Characters/Corrupt/BP_Corrupt.BP_Corrupt_C") : TEXT("/Game/Characters/Lurker/BP_Lurker.BP_Lurker_C"));
	if (!Class) return;
	AAurenCharacter* Auren = GetAuren();
	const FVector Centre = GetActorLocation();
	const FVector AurenAt = Auren ? Auren->GetActorLocation() : Centre;

	// round the inside of the ring (each a golden-angle step from the last, so they come from all sides), not on top of
	// him, and somewhere with room to stand
	FRandomStream R(GetTypeHash(Spawn.Id) + RiseCount * 7919 + int32(GetWorld()->GetTimeSeconds() * 10.0f));
	const float Base = RiseCount++ * 2.39996f;
	FVector P = FVector::ZeroVector;
	for (int32 Try = 0; Try < 10; ++Try)
	{
		const float A = Base + R.FRandRange(-0.3f, 0.3f) + Try * 0.9f;
		const float D = Spawn.Radius * R.FRandRange(0.55f, 0.8f);
		P = GroundAt(Centre.X + FMath::Cos(A) * D, Centre.Y + FMath::Sin(A) * D) + FVector(0.0f, 0.0f, 130.0f);
		if (FVector::Dist2D(P, AurenAt) < 450.0f) continue;
		FCollisionQueryParams Q(SCENE_QUERY_STAT(DBDAmbushRoom), false);
		if (!GetWorld()->OverlapBlockingTestByChannel(P + FVector(0, 0, 20.0f), FQuat::Identity, ECC_Pawn, FCollisionShape::MakeCapsule(50.0f, 90.0f), Q)) break;
	}
	const FRotator FaceYaw(0.0f, (AurenAt - P).Rotation().Yaw, 0.0f);
	AActor* A = GetWorld()->SpawnActorDeferred<AActor>(Class, FTransform(FaceYaw, P), nullptr, nullptr, ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn);
	AEnemyCharacterBase* E = Cast<AEnemyCharacterBase>(A);
	if (!E)
	{
		if (A) A->Destroy();
		return;
	}
	// Risen by the dark itself: they know where he is, his Light does not drive them off, and they take more to put down.
	E->DetectionRadius = 6000.0f;
	E->MinDetectionRange = 6000.0f;
	E->LightFleeThreshold = 2.0f;
	E->Tags.Add(TEXT("DBDAmbush"));
	if (ALurkerCharacter* L = Cast<ALurkerCharacter>(E))
	{
		L->bSpitter = bSpitter;
		if (bSpitter)
		{
			// the ring is 11 m across from the middle: in the open a Spitter holds 8-13 m off, here it would back into the
			// thorns out of reach. It keeps a nearer band and throws a little slower.
			L->SpitMinRange = 450.0f;
			L->SpitMaxRange = 850.0f;
			L->SpitInterval = 4.0f;
		}
		if (!bGraced && !bSpitter) L->MaxHealth *= DBDAmbushTuning::RisenHealth;      // a Spitter keeps its distance: hard enough to reach
	}
	// A Corrupt rises alone, last, and kneeling: the fight is done, and what is left is the choice to purify or destroy it
	if (ACorruptCharacter* C = Cast<ACorruptCharacter>(E)) C->bStartKneeling = true;
	E->FinishSpawning(FTransform(FaceYaw, P));
	Risen.Add(E);
	DBDAudio::PlayAt(this, TEXT("Impact"), P, 0.5f, R.FRandRange(0.6f, 0.8f));
}

int32 ADBDAmbush::CountStanding() const
{
	int32 N = 0;
	for (const TWeakObjectPtr<AEnemyCharacterBase>& E : Risen)
	{
		if (E.IsValid() && E->IsAlive()) ++N;
	}
	return N;
}

int32 ADBDAmbush::GetRemaining() const
{
	int32 N = CountStanding() + Queue.Num();
	for (int32 i = NextWave; i <= LastWave && Spawn.Waves.IsValidIndex(i); ++i)
	{
		N += Spawn.Waves[i].Lurkers + Spawn.Waves[i].Spitters + Spawn.Waves[i].Corrupts;
	}
	return N;
}

void ADBDAmbush::Release(bool bFell)
{
	Queue.Reset();
	// the risen sink back into the ground; the ring falls and waits for him to come back
	for (const TWeakObjectPtr<AEnemyCharacterBase>& E : Risen)
	{
		if (E.IsValid()) E->Destroy();
	}
	Risen.Reset();
	const float Secs = GetWorld()->GetTimeSeconds() - StartedAt;
	if (bFell)
	{
		if (UDBDGameInstance* GI = Cast<UDBDGameInstance>(GetGameInstance()))
		{
			const FString Base = ClearedBeat().ToString();
			const int32 Falls = DBDAmbushFalls(GI, Base);
			if (Falls < DBDAmbushTuning::PassAfterFalls) GI->RegisterStoryBeatFired(DBDAmbushFallBeat(Base, Falls + 1));
		}
	}
	UE_LOG(LogTemp, Display, TEXT("DBDAmbush %s %s after %.0f s"), bFell ? TEXT("FELL") : TEXT("LEFT"), *Spawn.Id.ToString(), Secs);
	SetWallSolid(false);
	State = EState::Clearing;
	StateTime = 0.0f;
	bReturnToWaiting = true;
}

void ADBDAmbush::Clear()
{
	AAurenCharacter* Auren = GetAuren();
	const float Secs = GetWorld()->GetTimeSeconds() - StartedAt;
	const float LightBefore = Auren && Auren->DawnLight ? Auren->DawnLight->GetLightNormalized() : 0.0f;
	if (Auren && Auren->DawnLight) Auren->DawnLight->RestoreLight(DBDAmbushTuning::ClearLight);
	if (UDBDGameInstance* GI = Cast<UDBDGameInstance>(GetGameInstance()))
	{
		if (!Spawn.Id.IsNone()) GI->RegisterStoryBeatFired(ClearedBeat());
	}
	DBDAudio::Play(this, TEXT("Grace"), 0.8f, 1.0f);
	UE_LOG(LogTemp, Display, TEXT("DBDAmbush CLEAR %s after %.0f s: light %.2f -> %.2f (+%.2f back)"), *Spawn.Id.ToString(), Secs, LightAtStart, LightBefore, DBDAmbushTuning::ClearLight);
	SetWallSolid(false);
	State = EState::Clearing;
	StateTime = 0.0f;
	bReturnToWaiting = false;
}

void ADBDAmbush::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	using namespace DBDAmbushTuning;
	StateTime += DeltaSeconds;
	AAurenCharacter* Auren = GetAuren();

	switch (State)
	{
	case EState::Waiting:
	{
		if (!Auren || !Auren->InputEnabled() || !Auren->GetDeathSystem() || !Auren->GetDeathSystem()->IsAlive()) return;
		if (FVector::Dist2D(Auren->GetActorLocation(), GetActorLocation()) < Spawn.Radius - TriggerInset) Begin();
		return;
	}
	case EState::Rising:
	case EState::Fighting:
	{
		if (State == EState::Rising)
		{
			SetRingRaise(FMath::InterpEaseOut(0.0f, 1.0f, FMath::Clamp(StateTime / RiseSeconds, 0.0f, 1.0f), 3.0f));
			if (StateTime >= RiseSeconds) State = EState::Fighting;
		}
		// he fell here: let go, and count it
		if (!Auren || (Auren->GetDeathSystem() && Auren->GetDeathSystem()->DeathCount > DeathsAtStart))
		{
			Release(true);
			return;
		}
		if (FVector::Dist2D(Auren->GetActorLocation(), GetActorLocation()) > Spawn.Radius + LeftBehind)
		{
			Release(false);
			return;
		}
		const float Since = GetWorld()->GetTimeSeconds() - StartedAt;
		// the wave's risen claw up one after another
		if (Queue.Num() > 0)
		{
			// a Corrupt rises alone, once the rest are down: the choice to purify or destroy it is its own moment
			if (Since >= NextRiseAt && (Queue[0] != 2 || CountStanding() == 0))
			{
				SpawnOne(Queue[0]);
				Queue.RemoveAt(0);
				NextRiseAt = Since + RiseInterval;
			}
			return;
		}
		const int32 Standing = CountStanding();
		if (NextWave <= LastWave)
		{
			if (NextWaveAt < 0.0f && Standing <= (NextWave == 0 ? 0 : NextWaveWhenStanding))
			{
				NextWaveAt = Since + NextWaveDelay;
			}
			if (NextWaveAt >= 0.0f && Since >= NextWaveAt)
			{
				SpawnWave(NextWave++);
				NextWaveAt = -1.0f;
			}
		}
		else if (Standing == 0)
		{
			Clear();
		}
		return;
	}
	case EState::Clearing:
	{
		SetRingRaise(1.0f - FMath::InterpEaseIn(0.0f, 1.0f, FMath::Clamp(StateTime / SinkSeconds, 0.0f, 1.0f), 2.0f));
		if (StateTime < SinkSeconds) return;
		if (Active.Get() == this) Active.Reset();
		if (bReturnToWaiting)
		{
			State = EState::Waiting;
			StateTime = 0.0f;
			PrimaryActorTick.TickInterval = 0.2f;
		}
		else
		{
			State = EState::Done;
			Destroy();
		}
		return;
	}
	default:
		return;
	}
}
