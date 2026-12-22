#include "World/DBDEchoShore.h"

#include "Animation/AnimSequence.h"
#include "Characters/AurenCharacter.h"
#include "Components/CapsuleComponent.h"
#include "Components/DeathSystemComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/SkeletalMesh.h"
#include "Game/DBDAssets.h"
#include "Camera/PlayerCameraManager.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"

namespace
{
	constexpr float EchoWalkSpeed = 125.0f;        // the walk clip's own pace (cm/s), so no foot slides
	constexpr float EchoSpacing = 1200.0f;         // between one and the next, while there is room
	constexpr float EchoFadeLength = 900.0f;       // of the shore, at each end
	constexpr float EchoComeNear = 32000.0f;       // they set out when Auren is this close to the middle of the shore
	constexpr float EchoFadeInSeconds = 4.0f;
	constexpr float EchoGlow = 0.55f;              // beside one: pale, seen through
	constexpr float EchoGlowFar = 3.0f;            // across the water: bright enough to find at a glance
	constexpr float EchoSizeFar = 1.6f;            // and looming a little: life size again by the time he is among them
	constexpr float EchoNearDist = 2500.0f, EchoFarDist = 9000.0f;
	constexpr float EchoCountEvery = 1.0f;

	/** A steady -1..1 for figure Index: its own small stray from the line. */
	float EchoStray(int32 Index, int32 Salt)
	{
		return FMath::Frac(FMath::Sin(Index * 12.9898f + Salt * 78.233f) * 43758.5453f) * 2.0f - 1.0f;
	}
}

ADBDEchoShore::ADBDEchoShore()
{
	PrimaryActorTick.bCanEverTick = true;
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Root")));
}

void ADBDEchoShore::BeginPlay()
{
	Super::BeginPlay();

	Along.Reset();
	Length = 0.0f;
	for (int32 i = 0; i < Path.Num(); ++i)
	{
		if (i > 0) Length += FVector::Dist(Path[i - 1], Path[i]);
		Along.Add(Length);
	}

	if (UClass* Class = LoadClass<ACharacter>(nullptr, TEXT("/Game/Characters/Auren/BP_Auren.BP_Auren_C")))
	{
		const ACharacter* CDO = Class->GetDefaultObject<ACharacter>();
		const USkeletalMeshComponent* From = CDO ? CDO->GetMesh() : nullptr;
		if (From)
		{
			AurenMesh = From->GetSkeletalMeshAsset();
			// The Blueprint hangs the mesh from the capsule's middle; these have no capsule and stand on the ground.
			MeshOffset = From->GetRelativeTransform();
			MeshOffset.AddToTranslation(FVector(0, 0, CDO->GetCapsuleComponent()->GetUnscaledCapsuleHalfHeight()));
		}
	}
	WalkClip = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/Characters/Auren/Animations/Auren_Unarmed_Walk_Fwd.Auren_Unarmed_Walk_Fwd"));
	GhostMaterial = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Characters/Echo/MI_EchoGhost.MI_EchoGhost"));

	if (Path.Num() < 2 || Length < 1.0f || !AurenMesh || !WalkClip || !GhostMaterial)
	{
		UE_LOG(LogTemp, Warning, TEXT("DBDEchoShore: nothing to show (path %d, mesh %d, clip %d, ghost %d)"), Path.Num(), int32(AurenMesh != nullptr), int32(WalkClip != nullptr), int32(GhostMaterial != nullptr));
		SetActorTickEnabled(false);
	}
}

int32 ADBDEchoShore::FallsNow() const
{
	const AAurenCharacter* Auren = Cast<AAurenCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));
	const UDeathSystemComponent* Death = Auren ? Auren->GetDeathSystem() : nullptr;
	return Death ? Death->DeathCount : 0;
}

void ADBDEchoShore::AddFigure()
{
	const int32 Index = Figures.Num();
	USkeletalMeshComponent* M = NewObject<USkeletalMeshComponent>(this);
	M->SetMobility(EComponentMobility::Movable);
	M->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	M->SetGenerateOverlapEvents(false);
	M->SetCanEverAffectNavigation(false);
	M->SetCastShadow(false);
	M->VisibilityBasedAnimTickOption = EVisibilityBasedAnimTickOption::OnlyTickPoseWhenRendered;
	M->bEnableUpdateRateOptimizations = true;      // far off, a pose every few frames is plenty
	M->SetSkeletalMesh(AurenMesh);
	M->SetupAttachment(GetRootComponent());
	M->RegisterComponent();
	for (int32 i = 0; i < M->GetNumMaterials(); ++i) M->SetMaterial(i, GhostMaterial);
	UMaterialInstanceDynamic* Glow = DBDAssets::MakeGlow(this, DBDPalette::Cold, 0.0f);
	if (Glow) M->SetOverlayMaterial(Glow);
	M->PlayAnimation(WalkClip, true);
	M->SetPosition(WalkClip->GetPlayLength() * (EchoStray(Index, 3) * 0.5f + 0.5f), false);     // not in step
	M->SetVisibility(false);
	Figures.Add(M);
	Glows.Add(Glow);
}

void ADBDEchoShore::MatchFalls(int32 Falls)
{
	const int32 Wanted = FMath::Clamp(Falls, 0, MaxEchoes);
	if (Wanted <= Figures.Num()) return;

	const bool bFirst = Figures.Num() == 0;
	while (Figures.Num() < Wanted) AddFigure();
	Spacing = FMath::Min(EchoSpacing, Length / Wanted);
	if (bFirst) Lead = Length * 0.5f + Spacing * (Wanted - 1) * 0.5f;
	UE_LOG(LogTemp, Display, TEXT("DBDEchoShore: %d Echoes on the far shore (%d falls), %.1f m apart"), Figures.Num(), Falls, Spacing / 100.0f);
}

void ADBDEchoShore::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	const APawn* Auren = UGameplayStatics::GetPlayerPawn(this, 0);
	if (!Auren) return;

	if (!bWalking)
	{
		if (FVector::DistSquared2D(Auren->GetActorLocation(), Path[Path.Num() / 2]) > FMath::Square(EchoComeNear)) return;
		bWalking = true;
	}
	CountIn -= DeltaTime;
	if (CountIn <= 0.0f)
	{
		CountIn = EchoCountEvery;
		MatchFalls(FallsNow());
	}
	if (Figures.Num() == 0) return;

	Presence = FMath::Min(1.0f, Presence + DeltaTime / EchoFadeInSeconds);
	Lead += EchoWalkSpeed * DeltaTime;
	PlaceFigures();
}

void ADBDEchoShore::PlaceFigures()
{
	const APlayerCameraManager* Camera = UGameplayStatics::GetPlayerCameraManager(this, 0);
	const FVector Eye = Camera ? Camera->GetCameraLocation() : GetActorLocation();
	for (int32 i = 0; i < Figures.Num(); ++i)
	{
		USkeletalMeshComponent* M = Figures[i];
		if (!M) continue;

		float S = FMath::Fmod(Lead - Spacing * (i + 0.18f * EchoStray(i, 1)), Length);
		if (S < 0.0f) S += Length;

		int32 K = 1;
		while (K + 1 < Path.Num() && Along[K] < S) ++K;
		const FVector& A = Path[K - 1];
		const FVector& B = Path[K];
		const FVector Dir = (B - A).GetSafeNormal2D();
		const FVector Side(-Dir.Y, Dir.X, 0.0f);
		// Turn over the second half of each stretch of the path into the next, or they would snap round at its corners.
		const FVector& C = Path[FMath::Min(K + 1, Path.Num() - 1)];
		const FVector Next = K + 1 < Path.Num() ? (C - B).GetSafeNormal2D() : Dir;
		const float T = (S - Along[K - 1]) / FMath::Max(Along[K] - Along[K - 1], 1.0f);
		const FVector Face = FMath::Lerp(Dir, Next, FMath::Clamp((T - 0.5f) * 2.0f, 0.0f, 1.0f)).GetSafeNormal();

		const float Shown = Presence * FMath::Clamp(FMath::Min(S, Length - S) / EchoFadeLength, 0.0f, 1.0f);
		M->SetVisibility(Shown > 0.05f);

		const FVector At = FMath::Lerp(A, B, FMath::Clamp(T, 0.0f, 1.0f)) + Side * (90.0f * EchoStray(i, 2));
		const float Far = FMath::SmoothStep(EchoNearDist, EchoFarDist, float(FVector::Dist(Eye, At)));
		if (Glows[i]) Glows[i]->SetScalarParameterValue(TEXT("Strength"), FMath::Lerp(EchoGlow, EchoGlowFar, Far) * Shown);
		M->SetWorldTransform(MeshOffset * FTransform(Face.Rotation(), At, FVector(FMath::Lerp(1.0f, EchoSizeFar, Far))));
	}
}
