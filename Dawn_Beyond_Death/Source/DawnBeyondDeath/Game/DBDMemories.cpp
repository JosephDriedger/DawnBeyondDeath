#include "Game/DBDMemories.h"

#include "Characters/AurenCharacter.h"
#include "Components/PointLightComponent.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "EngineUtils.h"
#include "Game/DBDCutBuilders.h"
#include "Game/DBDDialogueSubsystem.h"
#include "Game/DBDGameInstance.h"
#include "Game/DBDStoryDirector.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"

// ─────────────────────────────────────────────────────────────────────────────
// The memories (SOREN.md §2-3). Positions are in the stage's space: X forward, Y left.
// ─────────────────────────────────────────────────────────────────────────────
namespace
{
	// B · Laughing (Ember Quarter, the fountain plaza). The street was full of lit windows; Auren does a
	// small foolish thing with his light and Soren laughs - the first time the player sees him happy.
	FDBDCutActDef MemLaughing()
	{
		FDBDCutActDef A;
		A.Id = TEXT("Laughing");
		A.Duration = 12.0f;

		A.Figures.Add(Ghost(EDBDCutFigure::Auren, FVector(0.0f, 0.0f, 0.0f), 0.0f));         // 0
		A.Figures.Add(YoungSoren(FVector(260.0f, -40.0f, 0.0f), 180.0f));    // 1
		A.Figures[1].Idle = TEXT("Idle");
		A.Figures[1].Glow = WithA(Gold, 0.14f);

		// The windows of the street, lit.
		for (int32 i = 0; i < 6; ++i)
		{
			const float Side = i % 2 == 0 ? 1.0f : -1.0f;
			A.Props.Add(Light(EDBDCutShape::Box, FVector(-380.0f + 190.0f * (i / 2), Side * 520.0f, 210.0f), FVector(8.0f, 70.0f, 90.0f), Gold, 1.6f, 1800.0f, 1100.0f));
		}

		// Auren lets a little light go; it drifts up; Soren, who has been serious all day, laughs.
		A.Actions.Add(Clip(1.2f, 0, TEXT("Pulse")));
		A.Actions.Add(Glow(1.7f, 1, WithA(WarmWhite, 0.5f), 0.4f));
		A.Actions.Add(Clip(2.2f, 1, TEXT("Laugh")));
		A.Actions.Add(Glow(2.3f, 1, WithA(Gold, 0.14f), 2.0f));
		A.Actions.Add(Face(3.0f, 0, 1));
		A.Actions.Add(Walk(5.2f, 1, FVector(110.0f, -30.0f, 0.0f), 90.0f));
		A.Actions.Add(Face(6.8f, 1, 0));
		return A;
	}

	// A · The Oath (Veilwood, the Drowned Chapel). Two young Angels light one lantern from each other's light
	// and keep it between them. The same beat the old walk-and-fade Echo stood for, now with hands.
	FDBDCutActDef MemOath()
	{
		FDBDCutActDef A;
		A.Id = TEXT("Oath");
		A.Duration = 13.0f;

		A.Figures.Add(Ghost(EDBDCutFigure::Auren, FVector(0.0f, 0.0f, 0.0f), 0.0f));          // 0
		A.Figures.Add(YoungSoren(FVector(200.0f, 0.0f, 0.0f), 180.0f));       // 1
		A.Figures[1].Glow = WithA(Gold, 0.14f);
		const int32 LanternProp = A.Props.Add(Lantern(1, false));                               // in Sorens hand, unlit
		A.Props[LanternProp].Strength = 0.0f;
		A.Props[LanternProp].Light = 0.0f;

		A.Actions.Add(PropGlow(0.0f, LanternProp, 0.0f, 0.1f));
		A.Actions.Add(Clip(1.4f, 0, TEXT("Pulse")));                       // Auren gives a little of his light
		A.Actions.Add(PropGlow(1.9f, LanternProp, 3.0f, 1.2f));            // and the lantern takes it
		A.Actions.Add(PropLight(1.9f, LanternProp, 900.0f, 1.2f));
		A.Actions.Add(Clip(4.6f, 1, TEXT("HandOver")));                    // Soren holds it out
		A.Actions.Add(Clip(5.0f, 0, TEXT("TakeLantern")));                 // Auren takes it...
		A.Actions.Add(Hand(5.6f, 0, LanternProp, 1.0f));
		A.Actions.Add(Face(8.5f, 1, 0));
		return A;
	}

	// C · Teaching (Veilwood, the Standing Stones - twelve monoliths carved with angels, "a promise made").
	// Soren stands behind Auren and holds the Beam steady with him: a hand over his hand, the light going up to the stars.
	FDBDCutActDef MemTeaching()
	{
		FDBDCutActDef A;
		A.Id = TEXT("Teaching");
		A.Duration = 12.0f;

		A.Figures.Add(Ghost(EDBDCutFigure::Auren, FVector(0.0f, 0.0f, 0.0f), 0.0f));          // 0
		A.Figures.Add(YoungSoren(FVector(-95.0f, -22.0f, 0.0f), 0.0f));       // 1, just behind
		A.Figures[1].Glow = WithA(Gold, 0.14f);

		FDBDCutPropDef Ray = Light(EDBDCutShape::Cylinder, FVector(190.0f, 0.0f, 260.0f), FVector(10.0f, 10.0f, 520.0f), Gold, 0.0f, 0.0f);
		Ray.Rotation = FRotator(0.0f, 0.0f, 55.0f);   // leaning up and away from the two of them
		const int32 RayProp = A.Props.Add(Ray);

		A.Actions.Add(Clip(0.8f, 0, TEXT("Beam")));
		A.Actions.Add(PropGlow(1.0f, RayProp, 0.5f, 0.6f));              // it wobbles at first
		A.Actions.Add(PropGlow(2.6f, RayProp, 0.05f, 0.4f));
		A.Actions.Add(Clip(3.0f, 1, TEXT("HandOver")));                  // Soren steps in and steadies it
		A.Actions.Add(PropGlow(4.2f, RayProp, 2.2f, 1.0f));              // now it holds
		A.Actions.Add(PropGlow(10.0f, RayProp, 0.0f, 1.5f));
		A.Actions.Add(Face(10.0f, 1, 0));
		return A;
	}

	// F · The Sickness (Cathedral, the Library of Names). The first time the dark shows in him: a hand he hides
	// in his sleeve, a tremor, a straightening-up as if nothing were wrong - and Auren sees, and says nothing.
	FDBDCutActDef MemSickness()
	{
		FDBDCutActDef A;
		A.Id = TEXT("Sickness");
		A.Duration = 12.0f;

		A.Figures.Add(Ghost(EDBDCutFigure::Auren, FVector(0.0f, 0.0f, 0.0f), 0.0f));          // 0
		A.Figures.Add(YoungSoren(FVector(280.0f, 40.0f, 0.0f), 180.0f));      // 1
		A.Figures[1].Glow = WithA(Gold, 0.10f);
		A.Props.Add(Light(EDBDCutShape::Sphere, FVector(0.0f, 0.0f, 0.0f), FVector(9.0f), Violet, 0.0f, 0.0f));
		A.Props[0].Figure = 1;                 // held at his left hand
		A.Props[0].Bone = TEXT("LeftHand");

		A.Actions.Add(Clip(1.0f, 1, TEXT("HideHand")));
		A.Actions.Add(PropGlow(1.6f, 0, 2.2f, 1.2f));                    // the dark at his wrist
		A.Actions.Add(Glow(1.8f, 1, WithA(Violet, 0.22f), 1.2f));
		A.Actions.Add(Face(3.0f, 0, 1));
		A.Actions.Add(PropGlow(4.6f, 0, 0.0f, 1.0f));                    // he covers it
		A.Actions.Add(Glow(5.0f, 1, WithA(Gold, 0.10f), 1.5f));
		A.Actions.Add(Walk(7.0f, 1, FVector(150.0f, 20.0f, 0.0f), 80.0f));
		A.Actions.Add(Face(8.4f, 1, 0));
		return A;
	}
}

bool DBDMemories::Build(FName Id, const FVector& Origin, float Yaw, FDBDCutsceneDef& Out)
{
	FDBDCutActDef Act;
	if (Id == TEXT("Laughing"))
	{
		Act = MemLaughing();
	}
	else if (Id == TEXT("Oath"))
	{
		Act = MemOath();
	}
	else if (Id == TEXT("Teaching"))
	{
		Act = MemTeaching();
	}
	else if (Id == TEXT("Sickness"))
	{
		Act = MemSickness();
	}
	else
	{
		return false;
	}
	Act.Origin = Origin;
	Act.Yaw = Yaw;
	Act.FadeIn = 0.0f;
	Act.FadeOut = 0.0f;
	Out = FDBDCutsceneDef();
	Out.Id = Id;
	Out.bLockPlayer = false;
	Out.Acts.Add(Act);
	return true;
}

// ─────────────────────────────────────────────────────────────────────────────
// ADBDMemoryVignette
// ─────────────────────────────────────────────────────────────────────────────
ADBDMemoryVignette::ADBDMemoryVignette()
{
	PrimaryActorTick.bCanEverTick = false;
	Trigger = CreateDefaultSubobject<USphereComponent>(TEXT("Trigger"));
	SetRootComponent(Trigger);
	Trigger->SetSphereRadius(TriggerRadius);
	Trigger->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	Trigger->SetGenerateOverlapEvents(true);
}

void ADBDMemoryVignette::BeginPlay()
{
	Super::BeginPlay();
	Trigger->SetSphereRadius(TriggerRadius);
	Trigger->OnComponentBeginOverlap.AddDynamic(this, &ADBDMemoryVignette::OnOverlapBegin);
	CheckInside();
}

void ADBDMemoryVignette::CheckInside()
{
	TArray<AActor*> Inside;
	Trigger->UpdateOverlaps();
	Trigger->GetOverlappingActors(Inside, AAurenCharacter::StaticClass());
	for (AActor* A : Inside)
	{
		OnOverlapBegin(Trigger, A, nullptr, 0, false, FHitResult());
	}
}

void ADBDMemoryVignette::OnOverlapBegin(UPrimitiveComponent* Comp, AActor* Other, UPrimitiveComponent* OtherComp,
                                         int32 OtherBodyIndex, bool bFromSweep, const FHitResult& Sweep)
{
	if (bFired || !Cast<AAurenCharacter>(Other)) return;

	UGameInstance* GI = GetGameInstance();
	UDBDStoryDirector* Director = GI ? GI->GetSubsystem<UDBDStoryDirector>() : nullptr;
	if (!Director || !Director->TryFireBeat(BeatId)) return;

	bFired = true;
	Start();
}

void ADBDMemoryVignette::PlayNow()
{
	bFired = true;
	Start();
}

void ADBDMemoryVignette::Start()
{
	FDBDCutsceneDef Def;
	if (!DBDMemories::Build(MemoryId, GetActorLocation() + StageOffset, StageYaw, Def))
	{
		UE_LOG(LogTemp, Warning, TEXT("Memory vignette %s: no script called %s"), *BeatId.ToString(), *MemoryId.ToString());
		return;
	}
	if (ADBDCutscenePlayer* Player = GetWorld()->SpawnActor<ADBDCutscenePlayer>(ADBDCutscenePlayer::StaticClass(), GetActorLocation(), FRotator::ZeroRotator))
	{
		Player->Play(Def);
	}
}

// ─────────────────────────────────────────────────────────────────────────────
// ADBDKeepsakeLantern
// ─────────────────────────────────────────────────────────────────────────────
const FName ADBDKeepsakeLantern::CarryBeat(TEXT("Ash.TookLantern"));

ADBDKeepsakeLantern::ADBDKeepsakeLantern()
{
	PrimaryActorTick.bCanEverTick = false;
	USceneComponent* Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	Stone = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Stone"));
	Body = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Body"));
	Flame = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Flame"));
	Light = CreateDefaultSubobject<UPointLightComponent>(TEXT("Light"));
	for (UStaticMeshComponent* M : {Stone.Get(), Body.Get(), Flame.Get()})
	{
		M->SetupAttachment(Root);
		M->SetMobility(EComponentMobility::Movable);
		M->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		M->SetCastShadow(false);
	}
	Light->SetupAttachment(Root);
	Light->SetMobility(EComponentMobility::Movable);
	Light->SetCastShadows(false);

	Pick = CreateDefaultSubobject<USphereComponent>(TEXT("Pick"));
	Pick->SetupAttachment(Root);
	Pick->SetSphereRadius(90.0f);
	Pick->SetRelativeLocation(FVector(0.0f, 0.0f, 40.0f));
	Pick->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	Pick->SetCollisionResponseToAllChannels(ECR_Ignore);
	Pick->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Cylinder(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Sphere(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Cone(TEXT("/Engine/BasicShapes/Cone.Cone"));
	if (Cube.Succeeded()) Stone->SetStaticMesh(Cube.Object);
	if (Cylinder.Succeeded()) Body->SetStaticMesh(Cylinder.Object);
	if (Sphere.Succeeded()) Flame->SetStaticMesh(Sphere.Object);

	// A flat stone; on it an iron lantern: a squat base, four posts around the flame, a cone roof and a handle.
	Stone->SetRelativeLocation(FVector(0.0f, 0.0f, 3.0f));
	Stone->SetRelativeScale3D(FVector(0.9f, 0.7f, 0.06f));
	Body->SetRelativeLocation(FVector(0.0f, 0.0f, 9.0f));
	Body->SetRelativeScale3D(FVector(0.20f, 0.20f, 0.06f));
	Flame->SetRelativeLocation(FVector(0.0f, 0.0f, 24.0f));
	Flame->SetRelativeScale3D(FVector(0.09f, 0.09f, 0.14f));

	auto AddPart = [this, Root](const TCHAR* Name, UStaticMesh* Mesh, const FVector& Loc, const FVector& Scale)
	{
		UStaticMeshComponent* M = CreateDefaultSubobject<UStaticMeshComponent>(Name);
		M->SetupAttachment(Root);
		M->SetMobility(EComponentMobility::Movable);
		M->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		M->SetCastShadow(false);
		M->SetStaticMesh(Mesh);
		M->SetRelativeLocation(Loc);
		M->SetRelativeScale3D(Scale);
		Frame.Add(M);
	};
	UStaticMesh* CubeMesh = Cube.Succeeded() ? Cube.Object : nullptr;
	UStaticMesh* ConeMesh = Cone.Succeeded() ? Cone.Object : nullptr;
	UStaticMesh* SphereMesh = Sphere.Succeeded() ? Sphere.Object : nullptr;
	AddPart(TEXT("PostA"), CubeMesh, FVector(8.0f, 8.0f, 24.0f), FVector(0.025f, 0.025f, 0.30f));
	AddPart(TEXT("PostB"), CubeMesh, FVector(-8.0f, 8.0f, 24.0f), FVector(0.025f, 0.025f, 0.30f));
	AddPart(TEXT("PostC"), CubeMesh, FVector(8.0f, -8.0f, 24.0f), FVector(0.025f, 0.025f, 0.30f));
	AddPart(TEXT("PostD"), CubeMesh, FVector(-8.0f, -8.0f, 24.0f), FVector(0.025f, 0.025f, 0.30f));
	AddPart(TEXT("Roof"), ConeMesh, FVector(0.0f, 0.0f, 43.0f), FVector(0.24f, 0.24f, 0.14f));
	AddPart(TEXT("Handle"), SphereMesh, FVector(0.0f, 0.0f, 53.0f), FVector(0.05f, 0.05f, 0.05f));
}

void ADBDKeepsakeLantern::BeginPlay()
{
	Super::BeginPlay();

	// Only the cold lantern at the crater can be taken, and only once.
	const bool bTakeable = !bCarried && !bLit && Kind == EDBDKeepsake::Lantern;
	if (!bTakeable)
	{
		Pick->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
	if (bTakeable)
	{
		const UDBDGameInstance* GI = Cast<UDBDGameInstance>(GetGameInstance());
		if (GI && GI->HasStoryBeatFired(CarryBeat))
		{
			Destroy();   // he already has it
			return;
		}
	}

	if (bCarried)
	{
		// It hangs from his left hand, lit, small: a companion light, not a lamp for the world.
		Stone->SetVisibility(false);
		Pick->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		SetActorScale3D(FVector(0.8f));
		if (UMaterialInterface* Dark = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/World/Materials/MI_Ash_DarkStone.MI_Ash_DarkStone")))
		{
			Body->SetMaterial(0, Dark);
			for (UStaticMeshComponent* M : Frame) M->SetMaterial(0, Dark);
		}
		if (UMaterialInterface* GlowBase = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/World/Materials/M_DBD_Beam.M_DBD_Beam")))
		{
			UMaterialInstanceDynamic* MID = UMaterialInstanceDynamic::Create(GlowBase, this);
			MID->SetVectorParameterValue(TEXT("Color"), FLinearColor(1.0f, 0.82f, 0.48f));
			MID->SetScalarParameterValue(TEXT("Strength"), 3.0f);
			Flame->SetMaterial(0, MID);
		}
		Light->SetLightColor(FLinearColor(1.0f, 0.8f, 0.45f));
		Light->SetIntensityUnits(ELightUnits::Lumens);
		Light->SetIntensity(180.0f);
		Light->SetAttenuationRadius(520.0f);
		Light->SetRelativeLocation(FVector(0.0f, 0.0f, 28.0f));
		return;
	}

	SetActorRotation(FRotator(0.0f, Yaw, 0.0f));
	if (bLit)
	{
		SetActorScale3D(FVector(2.2f));   // a lit lantern has to read as a point of light along the Last Road
	}

	// Sit on the mesh that was actually built, searching only near the region height (a trace from high above would land on a ceiling or a raised platform).
	{
		FHitResult Hit;
		const FVector At = GetActorLocation();
		FCollisionQueryParams Params(SCENE_QUERY_STAT(DBDLanternGround), false, this);
		if (GetWorld()->LineTraceSingleByObjectType(Hit, At + FVector(0, 0, 200.0f), At - FVector(0, 0, 600.0f), FCollisionObjectQueryParams(ECC_WorldStatic), Params))
		{
			SetActorLocation(FVector(At.X, At.Y, Hit.ImpactPoint.Z));
		}
	}
	UE_LOG(LogTemp, Display, TEXT("Keepsake lantern (%s) at %s"), bLit ? TEXT("lit") : TEXT("cold"), *GetActorLocation().ToCompactString());

	if (UMaterialInterface* Dark = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/World/Materials/MI_Ash_DarkStone.MI_Ash_DarkStone")))
	{
		Stone->SetMaterial(0, Dark);
		Body->SetMaterial(0, Dark);
		for (UStaticMeshComponent* M : Frame) M->SetMaterial(0, Dark);
	}
	if (Kind == EDBDKeepsake::PostStone)
	{
		BuildPost();
		return;
	}
	if (Kind == EDBDKeepsake::PairedPlinths)
	{
		BuildPlinths();
		return;
	}
	if (UMaterialInterface* GlowBase = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/World/Materials/M_DBD_Beam.M_DBD_Beam")))
	{
		UMaterialInstanceDynamic* MID = UMaterialInstanceDynamic::Create(GlowBase, this);
		MID->SetVectorParameterValue(TEXT("Color"), bLit ? FLinearColor(1.0f, 0.82f, 0.48f) : FLinearColor(0.45f, 0.55f, 0.75f));
		MID->SetScalarParameterValue(TEXT("Strength"), bLit ? 3.0f : 0.12f);
		Flame->SetMaterial(0, MID);
	}
	Light->SetLightColor(bLit ? FLinearColor(1.0f, 0.8f, 0.45f) : FLinearColor(0.5f, 0.6f, 0.8f));
	Light->SetIntensityUnits(ELightUnits::Lumens);
	Light->SetIntensity(bLit ? 900.0f : 25.0f);
	Light->SetAttenuationRadius(bLit ? 900.0f : 220.0f);
	Light->SetRelativeLocation(FVector(0.0f, 0.0f, 28.0f));
}

bool ADBDKeepsakeLantern::CanInteract_Implementation(AActor* Interactor) const
{
	return Interactor != nullptr && !bCarried && !bLit && Kind == EDBDKeepsake::Lantern;
}

FText ADBDKeepsakeLantern::GetInteractPromptText_Implementation() const
{
	return NSLOCTEXT("DawnBeyondDeath", "TakeLanternPrompt", "Take the lantern");
}

void ADBDKeepsakeLantern::OnInteract_Implementation(AActor* Interactor)
{
	AAurenCharacter* Auren = Cast<AAurenCharacter>(Interactor);
	if (!Auren || bCarried) return;

	if (UDBDGameInstance* GI = Cast<UDBDGameInstance>(GetGameInstance()))
	{
		GI->RegisterStoryBeatFired(CarryBeat);
		if (UDBDDialogueSubsystem* Dialogue = GI->GetSubsystem<UDBDDialogueSubsystem>())
		{
			Dialogue->TriggerLine(TEXT("Ash.Lantern.Take"), -1.0f);
		}
	}
	RestoreCarried(Auren);
	Destroy();
}

void ADBDKeepsakeLantern::RestoreCarried(AAurenCharacter* Auren)
{
	UWorld* World = Auren ? Auren->GetWorld() : nullptr;
	UDBDGameInstance* GI = World ? Cast<UDBDGameInstance>(World->GetGameInstance()) : nullptr;
	if (!GI || !GI->HasStoryBeatFired(CarryBeat)) return;

	for (TActorIterator<ADBDKeepsakeLantern> It(World); It; ++It)
	{
		if (It->bCarried) return;   // already has it
	}

	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	Params.Owner = Auren;
	ADBDKeepsakeLantern* Held = World->SpawnActorDeferred<ADBDKeepsakeLantern>(ADBDKeepsakeLantern::StaticClass(), FTransform(Auren->GetActorLocation()), Auren, nullptr, ESpawnActorCollisionHandlingMethod::AlwaysSpawn);
	if (!Held) return;
	Held->bCarried = true;
	Held->FinishSpawning(FTransform(Auren->GetActorLocation()));

	// It rides on his left hand but always hangs upright (the bone's own orientation would lay it on its side);
	// the parts are shifted down so the handle, not the base, sits in the hand.
	USceneComponent* Root = Held->GetRootComponent();
	USkeletalMeshComponent* Mesh = Auren->GetMesh();
	if (Mesh && Mesh->GetBoneIndex(TEXT("LeftHand")) != INDEX_NONE)
	{
		Held->AttachToComponent(Mesh, FAttachmentTransformRules::SnapToTargetNotIncludingScale, TEXT("LeftHand"));
	}
	else
	{
		Held->AttachToActor(Auren, FAttachmentTransformRules::SnapToTargetNotIncludingScale);
		Held->SetActorRelativeLocation(FVector(30.0f, -35.0f, 60.0f));
	}
	Root->SetUsingAbsoluteRotation(true);
	Root->SetWorldRotation(FRotator::ZeroRotator);
	for (USceneComponent* Part : Root->GetAttachChildren())
	{
		Part->AddRelativeLocation(FVector(0.0f, 0.0f, -53.0f));
	}
}

void ADBDKeepsakeLantern::SetCarriedHidden(UWorld* World, bool bHidden)
{
	if (!World) return;
	for (TActorIterator<ADBDKeepsakeLantern> It(World); It; ++It)
	{
		if (It->bCarried) It->SetActorHiddenInGame(bHidden);
	}
}

UStaticMeshComponent* ADBDKeepsakeLantern::AddBlock(const FVector& Loc, const FRotator& Rot, const FVector& Scale, UMaterialInterface* Mat)
{
	UStaticMesh* Cube = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
	UStaticMeshComponent* M = NewObject<UStaticMeshComponent>(this);
	M->SetMobility(EComponentMobility::Movable);
	M->SetStaticMesh(Cube);
	M->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	M->SetCastShadow(true);
	if (Mat) M->SetMaterial(0, Mat);
	M->SetupAttachment(GetRootComponent());
	M->RegisterComponent();
	M->SetRelativeLocationAndRotation(Loc, Rot);
	M->SetRelativeScale3D(Scale);
	Extra.Add(M);
	return M;
}

// His post: a long low bench-stone on the ridge, worn down on the side he sat; a cairn of three stones at one end.
void ADBDKeepsakeLantern::BuildPost()
{
	for (UStaticMeshComponent* M : {Stone.Get(), Body.Get(), Flame.Get()}) M->SetVisibility(false);
	for (UStaticMeshComponent* M : Frame) M->SetVisibility(false);
	Light->SetVisibility(false);

	UMaterialInterface* Mat = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/World/Materials/MI_Ash_Stone.MI_Ash_Stone"));
	AddBlock(FVector(0.0f, 0.0f, 16.0f), FRotator(0.0f, 0.0f, 0.0f), FVector(2.6f, 0.55f, 0.32f), Mat);       // the bench
	AddBlock(FVector(0.0f, -26.0f, 8.0f), FRotator(0.0f, 0.0f, 12.0f), FVector(2.4f, 0.25f, 0.16f), Mat);       // worn lip, tilted down
	AddBlock(FVector(125.0f, 8.0f, 42.0f), FRotator(0.0f, 20.0f, 0.0f), FVector(0.34f, 0.34f, 0.22f), Mat);     // cairn
	AddBlock(FVector(125.0f, 8.0f, 60.0f), FRotator(0.0f, 50.0f, 0.0f), FVector(0.24f, 0.24f, 0.16f), Mat);
	AddBlock(FVector(125.0f, 8.0f, 72.0f), FRotator(0.0f, 10.0f, 0.0f), FVector(0.15f, 0.15f, 0.12f), Mat);
}

// Two plinths for two Angels; one has fallen, toward the other.
void ADBDKeepsakeLantern::BuildPlinths()
{
	for (UStaticMeshComponent* M : {Stone.Get(), Body.Get(), Flame.Get()}) M->SetVisibility(false);
	for (UStaticMeshComponent* M : Frame) M->SetVisibility(false);
	Light->SetVisibility(false);

	UMaterialInterface* Mat = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/World/Materials/MI_Cath_Stone.MI_Cath_Stone"));
	AddBlock(FVector(0.0f, 0.0f, 55.0f), FRotator(0.0f, 0.0f, 0.0f), FVector(0.9f, 0.9f, 1.1f), Mat);          // standing
	AddBlock(FVector(0.0f, -22.0f, 12.0f), FRotator(0.0f, 0.0f, 0.0f), FVector(1.15f, 1.15f, 0.24f), Mat);      // its base
	AddBlock(FVector(0.0f, 190.0f, 28.0f), FRotator(0.0f, 8.0f, 78.0f), FVector(0.9f, 0.9f, 1.1f), Mat);        // fallen toward it
	AddBlock(FVector(0.0f, 190.0f, 12.0f), FRotator(0.0f, 0.0f, 0.0f), FVector(1.15f, 1.15f, 0.24f), Mat);      // its base, empty
}
