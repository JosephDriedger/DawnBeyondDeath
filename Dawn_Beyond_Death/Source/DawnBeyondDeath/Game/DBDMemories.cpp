#include "Game/DBDMemories.h"

#include "Characters/AurenCharacter.h"
#include "Components/PointLightComponent.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Game/DBDCutBuilders.h"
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
		A.Figures.Add(Ghost(EDBDCutFigure::Soren, FVector(260.0f, -40.0f, 0.0f), 180.0f));    // 1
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
}

bool DBDMemories::Build(FName Id, const FVector& Origin, float Yaw, FDBDCutsceneDef& Out)
{
	FDBDCutActDef Act;
	if (Id == TEXT("Laughing"))
	{
		Act = MemLaughing();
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
	SetActorRotation(FRotator(0.0f, Yaw, 0.0f));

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
