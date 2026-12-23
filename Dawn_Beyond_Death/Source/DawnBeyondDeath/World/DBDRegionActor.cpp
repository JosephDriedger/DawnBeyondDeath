#include "World/DBDRegionActor.h"

#include "Actors/ShrineActor.h"
#include "Async/Async.h"
#include "Characters/AurenCharacter.h"
#include "Characters/CorruptCharacter.h"
#include "Characters/LurkerCharacter.h"
#include "Components/DawnLightComponent.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Components/PostProcessComponent.h"
#include "Components/SkyLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "Camera/PlayerCameraManager.h"
#include "Misc/Paths.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "ProceduralMeshComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "World/DBDRegionGate.h"
#include "World/DBDSealedPassage.h"
#include "World/DBDAmbush.h"
#include "World/DBDCatastrophe.h"
#include "Game/DBDHUD.h"
#include "Game/DBDTravel.h"
#include "World/DBDDialogueTrigger.h"
#include "World/DBDSorenAppearScene.h"
#include "World/DBDLightGraceEvent.h"
#include "World/DBDCorruptGraceScene.h"
#include "World/DBDMemoryEchoScene.h"
#include "World/DBDEchoShore.h"
#include "Game/DBDMemories.h"
#include "Game/DBDGameInstance.h"
#include "Game/DBDAssets.h"
#include "HAL/IConsoleManager.h"
#include "Algo/Reverse.h"
#include "Async/ParallelFor.h"
#include "Anim/DBDAnimLibrary.h"
#include "Misc/ScopeExit.h"
#include "ProfilingDebugging/CsvProfiler.h"
#include "TimerManager.h"

using namespace DBDWorld;

// The region's own work in a CSV profile (csvprofile start/stop): DBD/CommitChunk, DBD/SpawnEncounters, ...
CSV_DEFINE_CATEGORY(DBD, true);

static TAutoConsoleVariable<int32> CVarDBDShadowRadiusChunks(
	TEXT("dbd.ShadowRadiusChunks"), -1,
	TEXT("Override ADBDRegionActor::ShadowRadiusChunks (chunks around the player that cast shadows). -1 uses the actor's value."),
	ECVF_Default);

namespace
{
	/** Half-open containment so a point on a chunk edge belongs to exactly one chunk */
	bool InChunk(const FBox2D& B, const FVector2D& P) { return P.X >= B.Min.X && P.X < B.Max.X && P.Y >= B.Min.Y && P.Y < B.Max.Y; }
}

ADBDRegionActor::ADBDRegionActor()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	Fog = CreateDefaultSubobject<UExponentialHeightFogComponent>(TEXT("Fog"));
	Fog->SetupAttachment(Root);
	Sun = CreateDefaultSubobject<UDirectionalLightComponent>(TEXT("Sun"));
	Sun->SetupAttachment(Root);
	Fill = CreateDefaultSubobject<UDirectionalLightComponent>(TEXT("Fill"));
	Fill->SetupAttachment(Root);
	Fill->SetMobility(EComponentMobility::Movable);
	Fill->SetCastShadows(false);
	SkyLight = CreateDefaultSubobject<USkyLightComponent>(TEXT("SkyLight"));
	SkyLight->SetupAttachment(Root);
	PostProcess = CreateDefaultSubobject<UPostProcessComponent>(TEXT("PostProcess"));
	PostProcess->SetupAttachment(Root);
	PostProcess->bUnbound = true;
	SkyDome = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("SkyDome"));
	SkyDome->SetupAttachment(Root);
	Particles = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("Particles"));
	Particles->SetupAttachment(Root);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> Sphere(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	if (Sphere.Succeeded())
	{
		SkyDome->SetStaticMesh(Sphere.Object);
	}
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Plane(TEXT("/Engine/BasicShapes/Plane.Plane"));
	if (Plane.Succeeded())
	{
		Particles->SetStaticMesh(Plane.Object);
	}
	SkyDome->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	SkyDome->SetCastShadow(false);
	SkyDome->bAffectDistanceFieldLighting = false;
	Particles->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Particles->SetCastShadow(false);
	Particles->bAffectDistanceFieldLighting = false;
	Particles->SetCanEverAffectNavigation(false);
	Particles->NumCustomDataFloats = 0;

	Sun->SetMobility(EComponentMobility::Movable);
	SkyLight->SetMobility(EComponentMobility::Movable);
	Fog->SetMobility(EComponentMobility::Movable);
	SkyDome->SetMobility(EComponentMobility::Movable);
	Particles->SetMobility(EComponentMobility::Movable);
}

FIntPoint ADBDRegionActor::ChunkOf(const FVector& P)
{
	return FIntPoint(FMath::FloorToInt(P.X / ChunkSize), FMath::FloorToInt(P.Y / ChunkSize));
}

FBox2D ADBDRegionActor::ChunkBounds(const FIntPoint& C)
{
	return FBox2D(FVector2D(C.X * ChunkSize, C.Y * ChunkSize), FVector2D((C.X + 1) * ChunkSize, (C.Y + 1) * ChunkSize));
}

bool ADBDRegionActor::ChunkInRegion(const FIntPoint& C) const
{
	const FBox2D B = ChunkBounds(C);
	return Def.IsValid() && B.Max.X > -Def->HalfExtent.X && B.Min.X < Def->HalfExtent.X && B.Max.Y > -Def->HalfExtent.Y && B.Min.Y < Def->HalfExtent.Y;
}

float ADBDRegionActor::GetGroundHeight(float X, float Y) const
{
	return Def.IsValid() ? Def->Height(X, Y) : 0.0f;
}

// ─────────────────────────────────────────────────────────────────────────────
void ADBDRegionActor::BeginPlay()
{
	Super::BeginPlay();
	StartRegion();
}

void ADBDRegionActor::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	for (FPendingChunk& P : Pending)
	{
		P.Future.Wait();
	}
	Pending.Empty();
	if (UDBDGameInstance* GI = Cast<UDBDGameInstance>(GetGameInstance()))
	{
		GI->OnStoryBeatFired.RemoveAll(this);
	}
	Super::EndPlay(EndPlayReason);
}

void ADBDRegionActor::StartRegion()
{
	Def = DBDCreateRegion(Region);

	// Resume at the last touched shrine (Auren's resurrection anchor) if a save was just loaded
	// and asked for it - set once by UDBDGameInstance::LoadSaveGameAndTravel, consumed here either
	// way so ordinary in-session region-to-region travel through a gate is never affected.
	if (UDBDGameInstance* GI = Cast<UDBDGameInstance>(GetGameInstance()))
	{
		if (GI->bShouldResumeAtLastShrine)
		{
			if (!GI->LastShrineId.IsNone())
			{
				for (const FDBDShrineSpawn& S : Def->Shrines)
				{
					if (S.Id == GI->LastShrineId)
					{
						StartOverride = S.Pos;
						break;
					}
				}
			}
			GI->bShouldResumeAtLastShrine = false;
			bResumedFromSave = true;
		}

		// Safety net (FINALE.md §2): entering a region always has the earlier regions' abilities,
		// even if their Grace moment was missed or the region was entered directly (tests, debug).
		// They are named on the HUD a few seconds in, like any other unlock, so a player who went round the
		// Debris Arch still learns the key.
		auto Grant = [this, GI](EDBDAbility Ability)
		{
			if (GI->HasAbility(Ability)) return;
			GI->UnlockAbility(Ability, false);
			UnannouncedAbilities.Add(Ability);
		};
		switch (Region)
		{
		case EDBDRegion::BreakingDawn: Grant(EDBDAbility::Sanctum); [[fallthrough]];
		case EDBDRegion::Cathedral:    Grant(EDBDAbility::LightStep); [[fallthrough]];
		case EDBDRegion::Veilwood:     Grant(EDBDAbility::Beam); break;
		default: break;
		}
		Algo::Reverse(UnannouncedAbilities);   // in the order they are earned
		if (UnannouncedAbilities.Num() > 0)
		{
			GetWorldTimerManager().SetTimer(AnnounceTimer, this, &ADBDRegionActor::AnnounceNextAbility, TitleDelay + 8.0f, false);   // after the region's title has faded
		}
		GI->OnStoryBeatFired.AddUObject(this, &ADBDRegionActor::HandleStoryBeat);
	}

	BuildMaterials();
	BuildAtmosphere();
	BuildFarTerrain();
	BuildBeacon();
	BuildWayOn();
	ConfigureLight();
	// Arriving: up out of black, and the place's name a moment later
	if (UGameplayStatics::GetPlayerPawn(this, 0)) DBDTravel::FadeIn(this);
	// GDD 11: progress is saved at region gates - so arriving in a region (or starting a new game) writes the save, a moment
	// in, once Auren has taken what the run carried. Only kneeling at a shrine (which no one could do) and Leave wrote it.
	if (UGameplayStatics::GetPlayerPawn(this, 0) && !bResumedFromSave)
	{
		GetWorldTimerManager().SetTimer(SaveTimer, FTimerDelegate::CreateWeakLambda(this, [this]()
		{
			if (UDBDGameInstance* SaveGI = Cast<UDBDGameInstance>(GetGameInstance())) SaveGI->WriteSaveGame();
		}), 3.0f, false);
	}
	// The place's name, a moment after arriving (not behind the main menu: no one is playing there).
	GetWorldTimerManager().SetTimer(TitleTimer, this, &ADBDRegionActor::ShowTitle, TitleDelay, false);

	if (Def->bCatastrophe)
	{
		GetWorld()->SpawnActor<ADBDCatastrophe>(ADBDCatastrophe::StaticClass(), GetActorLocation(), FRotator::ZeroRotator);
	}

	if (bSpawnEncounters)
	{
		PreloadEncounterAssets();
	}

	// Generate the ground under the start immediately so Auren never falls through an unbuilt world.
	FVector2D Start = StartOverride.IsNearlyZero() ? Def->PlayerStart : StartOverride;
	StreamChunks(FVector(Start.X, Start.Y, 0.0f), /*bBlocking=*/true);
	PlacePlayer();
	bStarted = true;
}

void ADBDRegionActor::PreloadEncounterAssets()
{
	// Loaded while the region fades in, not the moment the first of each appears: the first Corrupt (or Soren) to
	// spawn used to stop the game for tens of milliseconds while its Blueprint, mesh and clips loaded.
	auto Load = [this](const TCHAR* ClassPath, EDBDAnimCharacter Kind)
	{
		if (UClass* C = LoadClass<AActor>(nullptr, ClassPath)) Preloaded.Add(C);
		UDBDAnimLibrary::PreloadClips(Kind, Preloaded);
	};
	if (Def->Nests.Num() > 0 || Def->SorenScenes.Num() > 0)
	{
		Load(TEXT("/Game/Characters/Lurker/BP_Lurker.BP_Lurker_C"), EDBDAnimCharacter::Lurker);
	}
	if (Def->Corrupts.Num() > 0 || Def->CorruptGraceScenes.Num() > 0)
	{
		Load(TEXT("/Game/Characters/Corrupt/BP_Corrupt.BP_Corrupt_C"), EDBDAnimCharacter::Corrupt);
	}
	if (Def->SorenScenes.Num() > 0 || Def->MemoryEchoScenes.Num() > 0)
	{
		Load(TEXT("/Game/Characters/Soren/BP_Soren.BP_Soren_C"), EDBDAnimCharacter::Soren);
	}
	if (Def->MemoryEchoScenes.Num() > 0)
	{
		Load(TEXT("/Game/Characters/Echo/BP_EchoActor.BP_EchoActor_C"), EDBDAnimCharacter::Auren);
	}
	if (Def->MemoryEchoScenes.Num() > 0 || Def->EchoShores.Num() > 0)
	{
		if (UObject* Ghost = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Characters/Echo/MI_EchoGhost.MI_EchoGhost"))) Preloaded.Add(Ghost);
	}
}

void ADBDRegionActor::BuildMaterials()
{
	TArray<FString> Paths;
	Def->MaterialPaths(Paths);
	Materials.Reset();
	for (const FString& P : Paths)
	{
		UMaterialInterface* M = P.IsEmpty() ? nullptr : LoadObject<UMaterialInterface>(nullptr, *(P + TEXT(".") + FPaths::GetBaseFilename(P)));
		if (!M && !P.IsEmpty())
		{
			UE_LOG(LogTemp, Warning, TEXT("DBDRegion: missing material %s"), *P);
		}
		Materials.Add(M);
	}
	// The lamps that mark the way are the lantern's gold everywhere, not a region colour (WORLDS.md 0.4).
	Materials.SetNum(DBDSection::Count);
	if (!Materials[DBDSection::Lamp])
	{
		Materials[DBDSection::Lamp] = DBDAssets::MakeGlow(this, DBDPalette::WarmLight, LampGlowStrength);
	}
	if (!Materials[DBDSection::Smoke])
	{
		if (UMaterialInterface* Smoke = LoadObject<UMaterialInterface>(nullptr, DBDAssets::SmokeMaterialPath))
		{
			UMaterialInstanceDynamic* MID = UMaterialInstanceDynamic::Create(Smoke, this);
			MID->SetScalarParameterValue(TEXT("Density"), SmokeDensity);
			Materials[DBDSection::Smoke] = MID;
		}
	}
}

void ADBDRegionActor::BuildAtmosphere()
{
	const FDBDAtmosphere A = Def->Atmosphere();

	Fog->SetFogDensity(A.FogDensity);
	Fog->SetFogHeightFalloff(A.FogHeightFalloff);
	Fog->SetFogInscatteringColor(A.FogColor);
	Fog->SetStartDistance(A.FogStartDistance);
	Fog->SetFogMaxOpacity(A.FogMaxOpacity);
	Fog->SetFogCutoffDistance(700000.0f);
	Fog->SetVolumetricFog(false);
	Fog->SetFogHeightFalloff(A.FogHeightFalloff);

	Sun->SetLightColor(A.SunColor);
	Sun->SetIntensity(A.SunIntensity);
	Sun->SetWorldRotation(A.SunRotation);
	Sun->SetCastShadows(true);
	// Two directional lights: the sun is the one forward shading (translucency, fog, water) uses.
	Sun->SetForwardShadingPriority(1);

	Fill->SetLightColor(A.FillColor);
	Fill->SetIntensity(A.FillIntensity);
	Fill->SetWorldRotation(A.FillRotation);
	Fill->SetCastShadows(false);
	Fill->SetForwardShadingPriority(0);
	SkyLight->SetLightColor(A.SkyLightColor);
	SkyLight->SetIntensity(A.SkyLightIntensity);
	// Real-time capture only works with a SkyAtmosphere or an IsSky material, and the sky dome has
	// neither - so it captured black. Capture the scene instead; the dome is past the capture distance.
	SkyLight->SetRealTimeCaptureEnabled(false);
	SkyLight->RecaptureSky();

	// exposure pinned so the world reads the same whatever the light does
	FPostProcessSettings& S = PostProcess->Settings;
	S.bOverride_AutoExposureMethod = true;
	S.AutoExposureMethod = AEM_Histogram;
	S.bOverride_AutoExposureMinBrightness = true;
	S.AutoExposureMinBrightness = 0.6f;
	S.bOverride_AutoExposureMaxBrightness = true;
	S.AutoExposureMaxBrightness = 0.6f;
	S.bOverride_AutoExposureBias = true;
	S.AutoExposureBias = A.ExposureBias;

	// sky dome
	if (UMaterialInterface* SkyMat = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/World/Materials/M_DBD_Sky.M_DBD_Sky")))
	{
		SkyMID = UMaterialInstanceDynamic::Create(SkyMat, this);
		SkyMID->SetVectorParameterValue(TEXT("ZenithColor"), A.SkyZenith);
		SkyMID->SetVectorParameterValue(TEXT("HorizonColor"), A.SkyHorizon);
		SkyMID->SetVectorParameterValue(TEXT("GroundColor"), A.SkyGround);
		SkyMID->SetVectorParameterValue(TEXT("GlowColor"), A.GlowColor);
		SkyMID->SetVectorParameterValue(TEXT("GlowDir"), FLinearColor(A.GlowDirection.GetSafeNormal()));
		SkyMID->SetScalarParameterValue(TEXT("GlowPower"), A.GlowPower);
		SkyMID->SetScalarParameterValue(TEXT("GlowStrength"), A.GlowStrength);
		SkyDome->SetMaterial(0, SkyMID);
	}
	SkyDome->SetRelativeScale3D(FVector(16000.0f));       // engine sphere r=50cm -> an 8 km dome

	// ambient particles: drifting motes around the player, moved on the CPU so culling stays correct
	if (UMaterialInterface* PM = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/World/Materials/M_DBD_Particle.M_DBD_Particle")))
	{
		UMaterialInstanceDynamic* Mid = UMaterialInstanceDynamic::Create(PM, this);
		Mid->SetVectorParameterValue(TEXT("Color"), A.ParticleColor);
		Particles->SetMaterial(0, Mid);
	}
	Particles->ClearInstances();
	for (int32 i = 0; i < A.ParticleCount; ++i)
	{
		Particles->AddInstance(FTransform(FRotator::ZeroRotator, FVector::ZeroVector, FVector(A.ParticleSize / 100.0f)), true);
	}
}

void ADBDRegionActor::BuildFarTerrain()
{
	FarTerrain = NewObject<UProceduralMeshComponent>(this, TEXT("FarTerrain"));
	FarTerrain->SetupAttachment(Root);
	FarTerrain->bUseAsyncCooking = false;
	FarTerrain->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	FarTerrain->SetCastShadow(false);
	FarTerrain->RegisterComponent();

	FDBDMeshBuilder B;
	const FDBDRegionDef& D = *Def;
	const float Drop = D.FarTerrainDrop;
	const int32 Res = 160;
	B.TerrainGrid(DBDSection::Terrain, -D.HalfExtent, D.HalfExtent, Res,
	              [&D, Drop](float X, float Y) { return D.Height(X, Y) - Drop; },
	              [&D](float X, float Y, float Z, const FVector& N) { return D.TerrainColour(X, Y, Z, N); }, 1200.0f);
	ApplyBuilder(FarTerrain, B, false, false);
}

void ADBDRegionActor::BuildBeacon()
{
	Beacon = NewObject<UProceduralMeshComponent>(this, TEXT("Beacon"));
	Beacon->SetupAttachment(Root);
	Beacon->bUseAsyncCooking = false;
	Beacon->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Beacon->SetCastShadow(false);
	Beacon->RegisterComponent();
	FDBDMeshBuilder B;
	Def->BuildBeacon(B);
	ApplyBuilder(Beacon, B, false, false);
}

bool ADBDRegionActor::HasRoomToStand(const FVector& P) const
{
	// A Lurker-sized capsule against the world's static geometry (the chunk's collision has cooked by now: encounters
	// wait for it, see PendingSpawnTimer).
	FCollisionQueryParams Params(SCENE_QUERY_STAT(DBDRoomToStand), false);
	return !GetWorld()->OverlapBlockingTestByChannel(P + FVector(0, 0, 20.0f), FQuat::Identity, ECC_Pawn, FCollisionShape::MakeCapsule(50.0f, 90.0f), Params);
}

void ADBDRegionActor::BuildWayOn()
{
	// The way on is where pale light rises: Breaking Dawn's pillar at the end of the world, and one like it over every
	// gate. A gate that waits on a story beat keeps its pillar dark until then (HandleStoryBeat lights it).
	for (const FDBDGateSpawn& G : Def->Gates)
	{
		UProceduralMeshComponent* Pillar = NewObject<UProceduralMeshComponent>(this);
		Pillar->SetupAttachment(Root);
		Pillar->bUseAsyncCooking = false;
		Pillar->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Pillar->SetCastShadow(false);
		Pillar->RegisterComponent();
		FDBDMeshBuilder B;
		B.Cylinder(DBDSection::Beam, Def->GroundAt(G.Pos.X, G.Pos.Y, -200.0f), WayOnBaseRadius, WayOnTopRadius, WayOnHeight, 20, DBDColor(255, 0, 0), false);
		ApplyBuilder(Pillar, B, false, false);
		Pillar->SetVisibility(IsGateOpen(G));
		WayOnPillars.Add(Pillar);
	}
}

bool ADBDRegionActor::IsGateOpen(const FDBDGateSpawn& Gate) const
{
	const UDBDGameInstance* GI = Cast<UDBDGameInstance>(GetGameInstance());
	return Gate.RequiresBeat.IsNone() || (GI && GI->HasStoryBeatFired(Gate.RequiresBeat));
}

void ADBDRegionActor::HandleStoryBeat(FName BeatId)
{
	for (int32 i = 0; i < Def->Gates.Num() && i < WayOnPillars.Num(); ++i)
	{
		if (Def->Gates[i].RequiresBeat == BeatId && WayOnPillars[i])
		{
			WayOnPillars[i]->SetVisibility(true);
			UE_LOG(LogTemp, Display, TEXT("DBDRegion: the way on is open (%s)"), *BeatId.ToString());
		}
	}
}

void ADBDRegionActor::ShowTitle()
{
	APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0);
	ADBDHUD* HUD = PC && PC->GetPawn() ? Cast<ADBDHUD>(PC->GetHUD()) : nullptr;
	if (!HUD || Def->DisplayName.IsEmpty()) return;
	static const TCHAR* Numerals[] = {TEXT("I"), TEXT("II"), TEXT("III"), TEXT("IV")};
	const int32 Index = static_cast<int32>(Region);
	HUD->ShowRegionTitle(FText::FromString(Index >= 0 && Index < UE_ARRAY_COUNT(Numerals) ? Numerals[Index] : TEXT("")), Def->DisplayName);
}

void ADBDRegionActor::AnnounceNextAbility()
{
	UDBDGameInstance* GI = Cast<UDBDGameInstance>(GetGameInstance());
	if (!GI || UnannouncedAbilities.Num() == 0) return;
	GI->AnnounceAbility(UnannouncedAbilities[0]);
	UnannouncedAbilities.RemoveAt(0);
	if (UnannouncedAbilities.Num() > 0)
	{
		GetWorldTimerManager().SetTimer(AnnounceTimer, this, &ADBDRegionActor::AnnounceNextAbility, 5.0f, false);
	}
}

void ADBDRegionActor::ApplyBuilder(UProceduralMeshComponent* Mesh, FDBDMeshBuilder& Builder, bool bCollision, bool bSyncCollision)
{
	for (int32 S = 0; S < DBDSection::Count; ++S)
	{
		FDBDSectionData& D = Builder.Sections[S];
		if (D.IsEmpty())
		{
			continue;
		}
		const bool bCollide = bCollision && S != DBDSection::Glow && S != DBDSection::Water && S != DBDSection::Beam && S != DBDSection::Lamp && S != DBDSection::Smoke;
		TArray<FProcMeshTangent> NoTangents;
		Mesh->CreateMeshSection(S, D.Verts, D.Tris, D.Normals, D.UVs, D.Colors, NoTangents, bCollide);
		if (Materials.IsValidIndex(S) && Materials[S])
		{
			Mesh->SetMaterial(S, Materials[S]);
		}
	}
}

void ADBDRegionActor::ConfigureLight()
{
	APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0);
	if (!PC)
	{
		return;
	}
	if (APawn* Pawn = PC->GetPawn())
	{
		if (UDawnLightComponent* Light = Pawn->FindComponentByClass<UDawnLightComponent>())
		{
			Light->AmbientDrainRate = Def->AmbientDrain;
			Light->DrainRateInDarkness = Def->DarknessDrain;
		}
	}
}

void ADBDRegionActor::PlacePlayer()
{
	if (!bMovePlayerToStart)
	{
		return;
	}
	APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0);
	APawn* Pawn = PC ? PC->GetPawn() : nullptr;
	if (!Pawn)
	{
		return;
	}
	const FVector2D Start = StartOverride.IsNearlyZero() ? Def->PlayerStart : StartOverride;
	const FVector P = Def->GroundAt(Start.X, Start.Y, 120.0f);
	Pawn->SetActorLocationAndRotation(P, FRotator(0, Def->PlayerStartYaw, 0), false, nullptr, ETeleportType::TeleportPhysics);
	PC->SetControlRotation(FRotator(-8.0f, Def->PlayerStartYaw, 0));
	if (ACharacter* Char = Cast<ACharacter>(Pawn))
	{
		Char->GetCharacterMovement()->Velocity = FVector::ZeroVector;
	}
	bPlayerPlaced = true;
	ConfigureLight();
}

// ─────────────────────────────────────────────────────────────────────────────
// streaming
// ─────────────────────────────────────────────────────────────────────────────
TSharedPtr<ADBDRegionActor::FChunkResult> ADBDRegionActor::BuildChunkData(TSharedPtr<FDBDRegionDef> Definition, FIntPoint Coord)
{
	TSharedPtr<FChunkResult> R = MakeShared<FChunkResult>();
	R->Coord = Coord;
	const FBox2D Bounds = ChunkBounds(Coord);
	R->Builder.SetClip(Bounds);
	const FDBDRegionDef& D = *Definition;
	R->Builder.TerrainGrid(DBDSection::Terrain, Bounds.Min, Bounds.Max, ChunkRes,
	                       [&D](float X, float Y) { return D.Height(X, Y); },
	                       [&D](float X, float Y, float Z, const FVector& N) { return D.TerrainColour(X, Y, Z, N); }, 200.0f);
	D.BuildChunk(Coord, Bounds, R->Builder);
	return R;
}

void ADBDRegionActor::StartChunkBuild(const FIntPoint& Coord)
{
	Queued.Add(Coord);
	FPendingChunk P;
	P.Coord = Coord;
	TSharedPtr<FDBDRegionDef> DefCopy = Def;
	P.Future = Async(EAsyncExecution::ThreadPool, [DefCopy, Coord]() { return BuildChunkData(DefCopy, Coord); });
	Pending.Add(MoveTemp(P));
}

void ADBDRegionActor::CommitChunk(TSharedPtr<FChunkResult> Result, bool bSyncCollision)
{
	CSV_SCOPED_TIMING_STAT(DBD, CommitChunk);
	const FIntPoint Coord = Result->Coord;
	Queued.Remove(Coord);
	if (Loaded.Contains(Coord))
	{
		return;
	}
	UProceduralMeshComponent* Mesh = NewObject<UProceduralMeshComponent>(this);
	Mesh->SetupAttachment(Root);
	Mesh->bUseAsyncCooking = !bSyncCollision;
	Mesh->bUseComplexAsSimpleCollision = true;
	Mesh->SetCollisionProfileName(TEXT("BlockAll"));
	Mesh->SetCastShadow(ChunkCastsShadow(Coord));
	Mesh->RegisterComponent();
	ApplyBuilder(Mesh, Result->Builder, true, bSyncCollision);

	FLoadedChunk& C = Loaded.Add(Coord);
	C.Mesh = Mesh;
	C.PendingSpawnTimer = bSyncCollision ? 0.2f : 1.0f;      // let collision cook before anything stands on it
}

int32 ADBDRegionActor::EffectiveShadowRadius() const
{
	const int32 Override = CVarDBDShadowRadiusChunks.GetValueOnGameThread();
	return Override >= 0 ? Override : ShadowRadiusChunks;
}

bool ADBDRegionActor::ChunkCastsShadow(const FIntPoint& C) const
{
	// Before the first tick there is no centre yet: the blocking start-up ring (radius 2) all casts.
	if (ShadowCentre.X == MAX_int32)
	{
		return true;
	}
	return FMath::Max(FMath::Abs(C.X - ShadowCentre.X), FMath::Abs(C.Y - ShadowCentre.Y)) <= ShadowRadiusApplied;
}

void ADBDRegionActor::UpdateShadowCasters(const FIntPoint& Mid)
{
	const int32 Radius = EffectiveShadowRadius();
	if (Mid == ShadowCentre && Radius == ShadowRadiusApplied)
	{
		return;
	}
	CSV_SCOPED_TIMING_STAT(DBD, ShadowCasters);
	ShadowCentre = Mid;
	ShadowRadiusApplied = Radius;
	for (TPair<FIntPoint, FLoadedChunk>& P : Loaded)
	{
		if (P.Value.Mesh)
		{
			P.Value.Mesh->SetCastShadow(ChunkCastsShadow(P.Key));   // no-op unless it changed
		}
	}
}

void ADBDRegionActor::UnloadChunk(const FIntPoint& Coord)
{
	CSV_SCOPED_TIMING_STAT(DBD, UnloadChunk);
	if (FLoadedChunk* C = Loaded.Find(Coord))
	{
		for (TWeakObjectPtr<AActor>& A : C->Spawned)
		{
			if (A.IsValid())
			{
				A->Destroy();
			}
		}
		if (C->Mesh)
		{
			C->Mesh->DestroyComponent();
		}
		Loaded.Remove(Coord);
	}
}

void ADBDRegionActor::StreamChunks(const FVector& Centre, bool bBlocking, int32 BlockingRadius)
{
	const FIntPoint Mid = ChunkOf(Centre);
	const int32 Radius = bBlocking ? BlockingRadius : LoadRadiusChunks;

	// collect wanted chunks nearest first
	TArray<FIntPoint> Wanted;
	for (int32 dy = -Radius; dy <= Radius; ++dy)
	{
		for (int32 dx = -Radius; dx <= Radius; ++dx)
		{
			const FIntPoint C(Mid.X + dx, Mid.Y + dy);
			if (ChunkInRegion(C) && !Loaded.Contains(C) && !Queued.Contains(C))
			{
				Wanted.Add(C);
			}
		}
	}
	Wanted.Sort([Mid](const FIntPoint& A, const FIntPoint& B)
	{
		return FVector2D::DistSquared(FVector2D(A), FVector2D(Mid)) < FVector2D::DistSquared(FVector2D(B), FVector2D(Mid));
	});

	if (bBlocking)
	{
		CSV_SCOPED_TIMING_STAT(DBD, BlockingBuild);
		// Built side by side on the worker threads, then put into the world here. Only the ground he stands on
		// and next to needs its collision now; the rest cooks in the background like any streamed chunk.
		TArray<TSharedPtr<FChunkResult>> Built;
		Built.SetNum(Wanted.Num());
		const TSharedPtr<FDBDRegionDef> DefCopy = Def;
		ParallelFor(Wanted.Num(), [&Built, &Wanted, &DefCopy](int32 i) { Built[i] = BuildChunkData(DefCopy, Wanted[i]); });
		for (const TSharedPtr<FChunkResult>& R : Built)
		{
			const bool bUnderFoot = FMath::Max(FMath::Abs(R->Coord.X - Mid.X), FMath::Abs(R->Coord.Y - Mid.Y)) <= 1;
			CommitChunk(R, bUnderFoot);
		}
		return;
	}

	for (const FIntPoint& C : Wanted)
	{
		if (Pending.Num() >= MaxChunksInFlight)
		{
			break;
		}
		StartChunkBuild(C);
	}
}

void ADBDRegionActor::EnsureGroundAt(const FVector& Pos)
{
	if (!bStarted || !Def) return;
	CSV_SCOPED_TIMING_STAT(DBD, EnsureGroundAt);
	// Builds already under way for the ground he lands on are waited for; the others finish in their own time.
	const FIntPoint Mid = ChunkOf(Pos);
	for (int32 i = Pending.Num() - 1; i >= 0; --i)
	{
		const FIntPoint C = Pending[i].Coord;
		if (FMath::Max(FMath::Abs(C.X - Mid.X), FMath::Abs(C.Y - Mid.Y)) <= EnsureGroundRadius)
		{
			TSharedPtr<FChunkResult> R = Pending[i].Future.Get();
			Pending.RemoveAtSwap(i);
			CommitChunk(R, /*bSyncCollision=*/true);
		}
	}
	StreamChunks(FVector(Pos.X, Pos.Y, 0.0f), /*bBlocking=*/true, EnsureGroundRadius);
}

void ADBDRegionActor::HoldGroundAt(const FVector& Pos, float Seconds)
{
	EnsureGroundAt(Pos);
	HeldChunk = ChunkOf(Pos);
	HeldUntil = RegionTime + Seconds;
}

void ADBDRegionActor::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (!bStarted)
	{
		return;
	}
	CSV_SCOPED_TIMING_STAT(DBD, RegionTick);
	RegionTime += DeltaSeconds;

	APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0);
	APawn* Pawn = PC ? PC->GetPawn() : nullptr;
	if (Pawn && !bPlayerPlaced)
	{
		PlacePlayer();
	}
	// The world streams around Auren - or, with no Auren (the main menu's backdrop), around whatever the camera sees.
	const FVector2D Start = StartOverride.IsNearlyZero() ? Def->PlayerStart : StartOverride;
	FVector PlayerPos = FVector(Start.X, Start.Y, 0.0f);
	if (Pawn) PlayerPos = Pawn->GetActorLocation();
	else if (PC && PC->PlayerCameraManager && PC->GetViewTarget() != PC) PlayerPos = PC->PlayerCameraManager->GetCameraLocation();

	// commit finished builds (a couple per frame)
	int32 Committed = 0;
	for (int32 i = Pending.Num() - 1; i >= 0 && Committed < 2; --i)
	{
		if (Pending[i].Future.IsReady())
		{
			TSharedPtr<FChunkResult> R = Pending[i].Future.Get();
			Pending.RemoveAtSwap(i);
			CommitChunk(R, false);
			++Committed;
		}
	}

	// drop chunks that fell out of range
	const FIntPoint Mid = ChunkOf(PlayerPos);
	TArray<FIntPoint> ToUnload;
	for (const TPair<FIntPoint, FLoadedChunk>& P : Loaded)
	{
		const bool bHeld = RegionTime < HeldUntil
			&& FMath::Max(FMath::Abs(P.Key.X - HeldChunk.X), FMath::Abs(P.Key.Y - HeldChunk.Y)) <= EnsureGroundRadius;
		if (!bHeld && FMath::Max(FMath::Abs(P.Key.X - Mid.X), FMath::Abs(P.Key.Y - Mid.Y)) > LoadRadiusChunks + 1)
		{
			ToUnload.Add(P.Key);
		}
	}
	for (int32 i = 0; i < ToUnload.Num() && i < 3; ++i)
	{
		UnloadChunk(ToUnload[i]);
	}

	UpdateShadowCasters(Mid);
	StreamChunks(PlayerPos, false);

	// delayed encounter spawns, one chunk's worth a frame: arriving somewhere new readies a whole ring of chunks at
	// once, and spawning all their enemies together was a visible hitch.
	int32 SpawnBudget = EncounterChunksPerFrame;
	// (Spawning can build ground and so change Loaded - e.g. Soren's scene - so it is not done while iterating the map.)
	TArray<FIntPoint, TInlineAllocator<4>> ToSpawn;
	for (TPair<FIntPoint, FLoadedChunk>& P : Loaded)
	{
		if (P.Value.PendingSpawnTimer >= 0.0f)
		{
			P.Value.PendingSpawnTimer -= DeltaSeconds;
			if (P.Value.PendingSpawnTimer < 0.0f)
			{
				if (SpawnBudget <= 0)
				{
					P.Value.PendingSpawnTimer = 0.0f;     // next frame
					continue;
				}
				--SpawnBudget;
				P.Value.PendingSpawnTimer = -1.0f;
				if (bSpawnEncounters)
				{
					ToSpawn.Add(P.Key);
				}
			}
		}
	}
	for (const FIntPoint& Coord : ToSpawn)
	{
		if (FLoadedChunk* Chunk = Loaded.Find(Coord))
		{
			SpawnEncounters(Coord, *Chunk);
		}
	}

	UpdateMaterialParameters(PlayerPos, DeltaSeconds);
}

// ─────────────────────────────────────────────────────────────────────────────
// encounters
// ─────────────────────────────────────────────────────────────────────────────
void ADBDRegionActor::SpawnEncounters(const FIntPoint& Coord, FLoadedChunk& Chunk)
{
	CSV_SCOPED_TIMING_STAT(DBD, SpawnEncounters);
	const double SpawnStart = FPlatformTime::Seconds();
	ON_SCOPE_EXIT
	{
		const double Ms = (FPlatformTime::Seconds() - SpawnStart) * 1000.0;
		if (Ms > 8.0)
		{
			UE_LOG(LogTemp, Display, TEXT("DBDRegion: chunk (%d,%d) took %.1f ms to spawn %d actors"), Coord.X, Coord.Y, Ms, Chunk.Spawned.Num());
		}
	};
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}
	const FBox2D B = ChunkBounds(Coord);
	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	for (const FDBDShrineSpawn& S : Def->Shrines)
	{
		if (!InChunk(B, S.Pos)) continue;
		const FVector P = Def->GroundAt(S.Pos.X, S.Pos.Y, 60.0f);
		if (AShrineActor* Shrine = World->SpawnActor<AShrineActor>(AShrineActor::StaticClass(), P, FRotator::ZeroRotator, Params))
		{
			Shrine->ShrineId = S.Id;
			UE_LOG(LogTemp, Display, TEXT("DBDRegion: shrine %s at (%.0f,%.0f,%.0f)"), *S.Id.ToString(), P.X, P.Y, P.Z);
			Chunk.Spawned.Add(Shrine);
		}
	}

	UClass* LurkerClass = LoadClass<AActor>(nullptr, TEXT("/Game/Characters/Lurker/BP_Lurker.BP_Lurker_C"));
	UClass* CorruptClass = LoadClass<AActor>(nullptr, TEXT("/Game/Characters/Corrupt/BP_Corrupt.BP_Corrupt_C"));
	for (const FDBDNestSpawn& N : Def->Nests)
	{
		if (!InChunk(B, N.Pos) || !LurkerClass) continue;
		FDBDRng R(FMath::RoundToInt(N.Pos.X), FMath::RoundToInt(N.Pos.Y), Def->Seed);
		bool bNearShrine = false;
		for (const FDBDShrineSpawn& S : Def->Shrines)
		{
			bNearShrine |= FVector2D::Distance(S.Pos, N.Pos) < 4000.0f;
		}
		if (bNearShrine) continue;                                     // no nest within 40 m of a shrine
		for (int32 i = 0; i < N.Count; ++i)
		{
			// A few tries for a spot with room to stand: never inside a wall, a ruin or a landmark.
			FVector P = FVector::ZeroVector;
			bool bClear = false;
			for (int32 Try = 0; Try < 8 && !bClear; ++Try)
			{
				const float A = R.Range(0, 2 * PI);
				const float D = R.Range(200.0f, 1200.0f);
				P = Def->GroundAt(N.Pos.X + FMath::Cos(A) * D, N.Pos.Y + FMath::Sin(A) * D, 130.0f);
				bClear = HasRoomToStand(P);
			}
			if (!bClear) continue;
			const bool bSpit = N.Count >= 4 && i == N.Count - 1 && (Def->Id == TEXT("Veilwood") || Def->Id == TEXT("Cathedral"));
			const FRotator LYaw(0, R.Range(0, 360), 0);
			AActor* L = World->SpawnActorDeferred<AActor>(LurkerClass, FTransform(LYaw, P), nullptr, nullptr, Params.SpawnCollisionHandlingOverride);
			if (L)
			{
				if (bSpit)
				{
					if (ALurkerCharacter* Lk = Cast<ALurkerCharacter>(L)) Lk->bSpitter = true;
				}
				L->FinishSpawning(FTransform(LYaw, P));
				Chunk.Spawned.Add(L);
			}
		}
	}
	const UDBDGameInstance* RunGI = Cast<UDBDGameInstance>(World->GetGameInstance());
	for (const FDBDCorruptSpawn& C : Def->Corrupts)
	{
		if (!InChunk(B, C.Pos) || !CorruptClass) continue;
		// One Corrupt, one choice: freed or ended, it is not raised again when its ground streams back in (STORYPATH.md 1.5)
		const FName StoryId(*FString::Printf(TEXT("Corrupt.%s.%s"), *Def->Id.ToString(), *C.Scene.ToString()));
		if (RunGI && RunGI->HasStoryBeatFired(StoryId)) continue;
		const FVector P = Def->GroundAt(C.Pos.X, C.Pos.Y, 130.0f);
		AActor* A = World->SpawnActorDeferred<AActor>(CorruptClass, FTransform(FRotator(0, C.Yaw, 0), P), nullptr, nullptr, ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn);
		if (!A) continue;
		if (ACorruptCharacter* Cc = Cast<ACorruptCharacter>(A))
		{
			Cc->bStartKneeling = C.bKneeling;
			Cc->StoryId = StoryId;
		}
		A->FinishSpawning(FTransform(FRotator(0, C.Yaw, 0), P));
		Chunk.Spawned.Add(A);
	}
	for (const FDBDGateSpawn& G : Def->Gates)
	{
		if (!InChunk(B, G.Pos)) continue;
		const FVector P = Def->GroundAt(G.Pos.X, G.Pos.Y, 200.0f);
		if (ADBDRegionGate* Gate = World->SpawnActor<ADBDRegionGate>(ADBDRegionGate::StaticClass(), P, FRotator(0, G.Yaw, 0), Params))
		{
			Gate->Configure(G.NextLevel, G.Radius, G.RequiresBeat, G.ShutTitle, G.ShutHint);
			Chunk.Spawned.Add(Gate);
			UE_LOG(LogTemp, Display, TEXT("DBDRegion: gate -> %s at (%.0f,%.0f,%.0f)"), *G.NextLevel.ToString(), P.X, P.Y, P.Z);
		}
	}
	for (const FDBDSealSpawn& S : Def->Seals)
	{
		if (!InChunk(B, S.Pos)) continue;
		const FTransform Xf(FRotator(0.0f, S.Yaw, 0.0f), Def->GroundAt(S.Pos.X, S.Pos.Y));
		ADBDSealedPassage* Seal = World->SpawnActorDeferred<ADBDSealedPassage>(ADBDSealedPassage::StaticClass(), Xf, nullptr, nullptr, ESpawnActorCollisionHandlingMethod::AlwaysSpawn);
		if (!Seal) continue;
		Seal->Configure(S.OpenedBeat, S.OpenRadius, S.Extent);
		Seal->FinishSpawning(Xf);
		if (IsValid(Seal) && Materials.IsValidIndex(DBDSection::DarkStone) && Materials[DBDSection::DarkStone])
		{
			Seal->SetStoneMaterial(Materials[DBDSection::DarkStone]);     // the region's own dark stone (it may have opened already and gone)
		}
		Chunk.Spawned.Add(Seal);
	}
	for (const FDBDAmbushSpawn& S : Def->Ambushes)
	{
		if (!InChunk(B, S.Pos)) continue;
		const FTransform Xf(FRotator::ZeroRotator, Def->GroundAt(S.Pos.X, S.Pos.Y));
		ADBDAmbush* Ambush = World->SpawnActorDeferred<ADBDAmbush>(ADBDAmbush::StaticClass(), Xf, nullptr, nullptr, ESpawnActorCollisionHandlingMethod::AlwaysSpawn);
		if (!Ambush) continue;
		Ambush->Configure(S);
		if (Materials.IsValidIndex(DBDSection::DarkStone)) Ambush->SetStoneMaterial(Materials[DBDSection::DarkStone]);
		Ambush->FinishSpawning(Xf);
		if (IsValid(Ambush)) Chunk.Spawned.Add(Ambush);      // (it may have been driven back already, and gone)
	}
	for (const FDBDDialogueTriggerSpawn& T : Def->DialogueTriggers)
	{
		if (!InChunk(B, T.Pos)) continue;
		const FVector P = Def->GroundAt(T.Pos.X, T.Pos.Y, 100.0f);
		const FTransform Xf(FRotator::ZeroRotator, P);
		ADBDDialogueTrigger* Trigger = World->SpawnActorDeferred<ADBDDialogueTrigger>(
			ADBDDialogueTrigger::StaticClass(), Xf, nullptr, nullptr, ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn);
		if (!Trigger) continue;
		Trigger->LineId = T.LineId;
		Trigger->Radius = T.Radius;
		Trigger->bRearmOnExit = T.bRearmOnExit;
		Trigger->RequiresBeat = T.RequiresBeat;
		Trigger->FinishSpawning(Xf);
		Chunk.Spawned.Add(Trigger);
	}
	for (const FDBDSorenSceneSpawn& S : Def->SorenScenes)
	{
		if (!InChunk(B, S.TriggerPos)) continue;
		const FVector TriggerP = Def->GroundAt(S.TriggerPos.X, S.TriggerPos.Y, 100.0f);
		const FVector SorenP = Def->GroundAt(S.SorenPos.X, S.SorenPos.Y, 100.0f);
		const FTransform Xf(FRotator::ZeroRotator, TriggerP);
		ADBDSorenAppearScene* Scene = World->SpawnActorDeferred<ADBDSorenAppearScene>(
			ADBDSorenAppearScene::StaticClass(), Xf, nullptr, nullptr, ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn);
		if (!Scene) continue;
		Scene->BeatId = S.BeatId;
		Scene->LineId = S.LineId;
		Scene->ExtraLineIds = S.ExtraLineIds;
		Scene->LineIntervalSeconds = S.LineIntervalSeconds;
		Scene->bBeginBossFightAfterLines = S.bBeginBossFightAfterLines;
		Scene->TriggerRadius = S.TriggerRadius;
		Scene->StandSeconds = S.StandSeconds;
		Scene->HoldSeconds = S.HoldSeconds;
		Scene->WalkAwayDistance = S.WalkAwayDistance;
		Scene->SorenSpawnLocation = SorenP;
		Scene->SorenSpawnRotation = FRotator(0.0f, S.SorenYaw, 0.0f);
		UE_LOG(LogTemp, Display, TEXT("DBDRegion: Soren scene %s at (%.0f,%.0f), radius %.0f"), *S.BeatId.ToString(), S.TriggerPos.X, S.TriggerPos.Y, S.TriggerRadius);
		Scene->FinishSpawning(Xf);
		Chunk.Spawned.Add(Scene);
	}
	for (const FDBDGraceSpawn& Gr : Def->GraceEvents)
	{
		if (!InChunk(B, Gr.Pos)) continue;
		const FVector P = Def->GroundAt(Gr.Pos.X, Gr.Pos.Y, 100.0f);
		const FTransform Xf(FRotator::ZeroRotator, P);
		ADBDLightGraceEvent* GraceActor = World->SpawnActorDeferred<ADBDLightGraceEvent>(
			ADBDLightGraceEvent::StaticClass(), Xf, nullptr, nullptr, ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn);
		if (!GraceActor) continue;
		GraceActor->TriggerCondition = Gr.Condition;
		GraceActor->TriggerThreshold = Gr.Threshold;
		GraceActor->LightRestoreNormalized = Gr.LightRestore;
		GraceActor->LineId = Gr.LineId;
		GraceActor->GrantsAbility = Gr.GrantsAbility;
		GraceActor->FinishSpawning(Xf);
		Chunk.Spawned.Add(GraceActor);
	}
	for (const FDBDCorruptGraceSceneSpawn& C : Def->CorruptGraceScenes)
	{
		if (!InChunk(B, C.TriggerPos)) continue;
		const FVector TriggerP = Def->GroundAt(C.TriggerPos.X, C.TriggerPos.Y, 100.0f);
		const FVector StepP = Def->GroundAt(C.StepToPos.X, C.StepToPos.Y, 100.0f);
		const FTransform Xf(FRotator::ZeroRotator, TriggerP);
		ADBDCorruptGraceScene* Scene = World->SpawnActorDeferred<ADBDCorruptGraceScene>(
			ADBDCorruptGraceScene::StaticClass(), Xf, nullptr, nullptr, ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn);
		if (!Scene) continue;
		Scene->BeatId = C.BeatId;
		Scene->TriggerRadius = C.TriggerRadius;
		Scene->CorruptSearchRadius = C.CorruptSearchRadius;
		Scene->StepToLocation = StepP;
		Scene->FreezeLurkerRadius = C.FreezeLurkerRadius;
		Scene->HoldSeconds = C.HoldSeconds;
		Scene->GrantsAbility = C.GrantsAbility;
		Scene->FinishSpawning(Xf);
		Chunk.Spawned.Add(Scene);
	}
	for (const FDBDMemoryEchoSceneSpawn& Mem : Def->MemoryEchoScenes)
	{
		if (!InChunk(B, Mem.TriggerPos)) continue;
		const FVector TriggerP = Def->GroundAt(Mem.TriggerPos.X, Mem.TriggerPos.Y, 100.0f);
		const FVector StartP = Def->GroundAt(Mem.StartPos.X, Mem.StartPos.Y, 100.0f);
		const FVector EndP = Def->GroundAt(Mem.EndPos.X, Mem.EndPos.Y, 100.0f);
		const FTransform Xf(FRotator::ZeroRotator, TriggerP);
		ADBDMemoryEchoScene* Scene = World->SpawnActorDeferred<ADBDMemoryEchoScene>(
			ADBDMemoryEchoScene::StaticClass(), Xf, nullptr, nullptr, ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn);
		if (!Scene) continue;
		Scene->BeatId = Mem.BeatId;
		Scene->TriggerRadius = Mem.TriggerRadius;
		Scene->StartLocation = StartP;
		Scene->EndLocation = EndP;
		Scene->SorenSideOffset = Mem.SorenSideOffset;
		Scene->WalkSeconds = Mem.WalkSeconds;
		Scene->LingerSeconds = Mem.LingerSeconds;
		Scene->FinishSpawning(Xf);
		Chunk.Spawned.Add(Scene);
	}
	for (const FDBDMemoryVignetteSpawn& V : Def->MemoryVignettes)
	{
		if (!InChunk(B, V.Pos)) continue;
		const FVector P = Def->GroundAt(V.Pos.X, V.Pos.Y, 100.0f);
		const FTransform Xf(FRotator::ZeroRotator, P);
		ADBDMemoryVignette* Vignette = World->SpawnActorDeferred<ADBDMemoryVignette>(
			ADBDMemoryVignette::StaticClass(), Xf, nullptr, nullptr, ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn);
		if (!Vignette) continue;
		Vignette->BeatId = V.BeatId;
		Vignette->MemoryId = V.MemoryId;
		Vignette->TriggerRadius = V.TriggerRadius;
		Vignette->StageYaw = V.Yaw;
		Vignette->StageOffset = FVector(V.StageOffset.X, V.StageOffset.Y, 0.0f);
		Vignette->FinishSpawning(Xf);
		Chunk.Spawned.Add(Vignette);
	}
	for (const FDBDEchoShoreSpawn& E : Def->EchoShores)
	{
		if (E.Path.Num() < 2 || !InChunk(B, E.Path[E.Path.Num() / 2])) continue;
		const FVector2D& Mid = E.Path[E.Path.Num() / 2];
		const FTransform Xf(FRotator::ZeroRotator, Def->GroundAt(Mid.X, Mid.Y));
		ADBDEchoShore* Shore = World->SpawnActorDeferred<ADBDEchoShore>(ADBDEchoShore::StaticClass(), Xf, nullptr, nullptr, ESpawnActorCollisionHandlingMethod::AlwaysSpawn);
		if (!Shore) continue;
		for (const FVector2D& P : E.Path) Shore->Path.Add(Def->GroundAt(P.X, P.Y));
		Shore->FinishSpawning(Xf);
		Chunk.Spawned.Add(Shore);
	}
	for (const FDBDKeepsakeLanternSpawn& L : Def->KeepsakeLanterns)
	{
		if (!InChunk(B, L.Pos)) continue;
		const FVector P = Def->GroundAt(L.Pos.X, L.Pos.Y, 100.0f);
		const FTransform Xf(FRotator::ZeroRotator, P);
		ADBDKeepsakeLantern* Lantern = World->SpawnActorDeferred<ADBDKeepsakeLantern>(
			ADBDKeepsakeLantern::StaticClass(), Xf, nullptr, nullptr, ESpawnActorCollisionHandlingMethod::AlwaysSpawn);
		if (!Lantern) continue;
		Lantern->bLit = L.bLit;
		Lantern->Yaw = L.Yaw;
		Lantern->Kind = L.Kind;
		Lantern->FinishSpawning(Xf);
		Chunk.Spawned.Add(Lantern);
	}
}

// ─────────────────────────────────────────────────────────────────────────────
void ADBDRegionActor::UpdateMaterialParameters(const FVector& PlayerPos, float DeltaSeconds)
{
	if (SkyDome)
	{
		SkyDome->SetWorldLocation(PlayerPos);
	}

	// drifting motes around the player
	const FDBDAtmosphere A = Def->Atmosphere();
	const int32 N = Particles->GetInstanceCount();
	if (N > 0)
	{
		static TArray<FVector> Pos;
		static TArray<FVector> Vel;
		if (Pos.Num() != N)
		{
			FDBDRng R(Def->Seed);
			Pos.SetNum(N);
			Vel.SetNum(N);
			for (int32 i = 0; i < N; ++i)
			{
				Pos[i] = FVector(R.Range(-1, 1), R.Range(-1, 1), R.Range(-0.15f, 1.0f)) * A.ParticleRadius;
				Vel[i] = FVector(R.Range(-30, 60), R.Range(-30, 30), -A.ParticleFall * R.Range(0.5f, 1.4f));
			}
		}
		TArray<FTransform> Xf;
		Xf.SetNum(N);
		const float Box = A.ParticleRadius;
		const APlayerController* CamPC = GetWorld()->GetFirstPlayerController();
		const FVector EyePos = (CamPC && CamPC->PlayerCameraManager) ? CamPC->PlayerCameraManager->GetCameraLocation() : PlayerPos;
		for (int32 i = 0; i < N; ++i)
		{
			Pos[i] += Vel[i] * DeltaSeconds;
			// wrap in a box centred on the player (positions are relative to the player)
			for (int32 k = 0; k < 2; ++k)
			{
				if (Pos[i][k] > Box) Pos[i][k] -= 2 * Box;
				if (Pos[i][k] < -Box) Pos[i][k] += 2 * Box;
			}
			if (Pos[i].Z < -Box * 0.15f) Pos[i].Z += Box * 1.15f;
			if (Pos[i].Z > Box) Pos[i].Z -= Box * 1.15f;
			const float Twinkle = 1.0f + 0.5f * FMath::Sin(RegionTime * 2.3f + i);
			// a flake right at the lens filled a tenth of the screen as a flat white square: they shrink away inside 4 m of the camera
			const float NearFade = FMath::Clamp((FVector::Dist(PlayerPos + Pos[i], EyePos) - 150.0f) / 250.0f, 0.0f, 1.0f);
			Xf[i] = FTransform(FRotator(RegionTime * 40.0f + i * 13.0f, i * 29.0f, RegionTime * 30.0f), PlayerPos + Pos[i], FVector(A.ParticleSize / 100.0f * Twinkle * NearFade));
		}
		Particles->BatchUpdateInstancesTransforms(0, Xf, true, true, false);
	}
}

void ADBDRegionActor::SetBeaconVisible(bool bVisible)
{
	if (Beacon)
	{
		Beacon->SetVisibility(bVisible);
	}
}

void ADBDRegionActor::SetSkyOverride(const FLinearColor& Zenith, const FLinearColor& Horizon, float GlowScale, float SunScale)
{
	if (!Def) return;
	const FDBDAtmosphere A = Def->Atmosphere();
	if (SkyMID)
	{
		SkyMID->SetVectorParameterValue(TEXT("ZenithColor"), Zenith);
		SkyMID->SetVectorParameterValue(TEXT("HorizonColor"), Horizon);
		SkyMID->SetScalarParameterValue(TEXT("GlowStrength"), A.GlowStrength * GlowScale);
	}
	if (Sun) Sun->SetIntensity(A.SunIntensity * SunScale);
	if (Fill) Fill->SetIntensity(A.FillIntensity * SunScale);
}

void ADBDRegionActor::SetSkyGlowScale(float Scale)
{
	if (Def && SkyMID)
	{
		SkyMID->SetScalarParameterValue(TEXT("GlowStrength"), Def->Atmosphere().GlowStrength * Scale);
	}
}

void ADBDRegionActor::ClearSkyOverride()
{
	if (!Def) return;
	const FDBDAtmosphere A = Def->Atmosphere();
	if (SkyMID)
	{
		SkyMID->SetVectorParameterValue(TEXT("ZenithColor"), A.SkyZenith);
		SkyMID->SetVectorParameterValue(TEXT("HorizonColor"), A.SkyHorizon);
		SkyMID->SetScalarParameterValue(TEXT("GlowStrength"), A.GlowStrength);
	}
	if (Sun) Sun->SetIntensity(A.SunIntensity);
	if (Fill) Fill->SetIntensity(A.FillIntensity);
}

FVector ADBDRegionActor::GetSunriseDirection() const
{
	const FVector G = Def ? Def->Atmosphere().GlowDirection : FVector::ForwardVector;
	const FVector Flat(G.X, G.Y, 0.0f);
	return Flat.IsNearlyZero() ? FVector::ForwardVector : Flat.GetSafeNormal();
}

float ADBDRegionActor::GetExposureBias() const
{
	return Def ? Def->Atmosphere().ExposureBias : 0.0f;
}
