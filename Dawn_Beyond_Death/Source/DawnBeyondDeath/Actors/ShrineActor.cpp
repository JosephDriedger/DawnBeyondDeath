#include "Actors/ShrineActor.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/DawnLightComponent.h"
#include "Components/DeathSystemComponent.h"
#include "Components/GraceComponent.h"
#include "Components/RepentanceComponent.h"
#include "Game/DBDGameInstance.h"
#include "Characters/AurenCharacter.h"
#include "Engine/StaticMesh.h"
#include "Game/DBDAssets.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

AShrineActor::AShrineActor()
{
	PrimaryActorTick.bCanEverTick = false;

	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Root")));

	// The shrine itself: a pillar of light at the centre of its platform (the region builds the platform and its ring).
	// It is what E finds (Auren's interact trace runs at chest height, so it stands above it): the class had no mesh,
	// and no shrine could be knelt at. Its own component, so its scale does not scale the glow sphere or the light.
	ShrineMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ShrineMesh"));
	ShrineMesh->SetupAttachment(GetRootComponent());
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Pillar(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	if (Pillar.Succeeded()) ShrineMesh->SetStaticMesh(Pillar.Object);
	ShrineMesh->SetRelativeLocation(FVector(0.0f, 0.0f, 50.0f));       // root at ground + 60: from the ground to ground + 220
	ShrineMesh->SetRelativeScale3D(FVector(1.2f, 1.2f, 2.2f));
	ShrineMesh->SetCollisionProfileName(TEXT("BlockAll"));
	ShrineMesh->SetCastShadow(false);

	ShrineLight = CreateDefaultSubobject<UPointLightComponent>(TEXT("ShrineLight"));
	ShrineLight->SetupAttachment(GetRootComponent());
	ShrineLight->SetRelativeLocation(FVector(0.0f, 0.0f, 180.0f));
	// Faint until Auren first kneels, then full: a shrine never knelt at was dark, and could not be seen from the road.
	ShrineLight->SetIntensity(UnlitIntensity);
	ShrineLight->SetLightColor(FLinearColor(1.0f, 0.88f, 0.55f));
	ShrineLight->SetAttenuationRadius(1200.0f);
	ShrineLight->SetCastShadows(false);

	GraceSphere = CreateDefaultSubobject<USphereComponent>(TEXT("GraceSphere"));
	GraceSphere->SetupAttachment(GetRootComponent());
	GraceSphere->SetSphereRadius(GraceRadius);
	GraceSphere->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	GraceSphere->SetGenerateOverlapEvents(true);
}

void AShrineActor::BeginPlay()
{
	Super::BeginPlay();

	// Apply radius from editable property (constructor default may differ)
	GraceSphere->SetSphereRadius(GraceRadius);

	GraceSphere->OnComponentBeginOverlap.AddDynamic(this, &AShrineActor::OnGraceSphereOverlapBegin);
	GraceSphere->OnComponentEndOverlap.AddDynamic(this, &AShrineActor::OnGraceSphereOverlapEnd);

	ShrineLight->SetIntensity(UnlitIntensity);
	PillarGlow = DBDAssets::MakeGlow(this, DBDPalette::Gold, UnlitGlow);
	if (PillarGlow) ShrineMesh->SetMaterial(0, PillarGlow);

	// Restore activated state if this shrine was already touched in a prior level
	if (UDBDGameInstance* GI = Cast<UDBDGameInstance>(GetGameInstance()))
	{
		if (GI->WasShrineAlreadyTouched(ShrineId))
		{
			bFirstTouchDone = true;
			bActivated      = true;
			ShrineLight->SetIntensity(LitIntensity);
			if (PillarGlow) PillarGlow->SetScalarParameterValue(TEXT("Strength"), LitGlow);
		}
	}

	// Actors that spawn inside the sphere don't fire OnComponentBeginOverlap
	TArray<AActor*> AlreadyInside;
	GraceSphere->GetOverlappingActors(AlreadyInside);
	for (AActor* Actor : AlreadyInside)
	{
		if (UDawnLightComponent* Light = Actor->FindComponentByClass<UDawnLightComponent>())
		{
			Light->SetAtShrine(true);
		}
	}
}

// ── IInteractable ─────────────────────────────────────────────────────────────

bool AShrineActor::CanInteract_Implementation(AActor* Interactor) const
{
	return Interactor != nullptr;
}

FText AShrineActor::GetInteractPromptText_Implementation() const
{
	return NSLOCTEXT("DawnBeyondDeath", "ShrinePrompt", "Kneel");
}

void AShrineActor::OnInteract_Implementation(AActor* Interactor)
{
	if (!Interactor) return;

	// He kneels at the shrine until he chooses to walk on
	if (AAurenCharacter* Auren = Cast<AAurenCharacter>(Interactor))
	{
		Auren->BeginKneel();
	}

	// Set resurrection anchor — Auren returns here on next death
	if (UDeathSystemComponent* Death = Interactor->FindComponentByClass<UDeathSystemComponent>())
	{
		Death->SetShrineLocation(GetActorLocation());
	}

	// Award grace — full amount on first touch, reduced on repeat visits
	if (UGraceComponent* Grace = Interactor->FindComponentByClass<UGraceComponent>())
	{
		Grace->AddGrace(bFirstTouchDone ? RepeatGrace : FirstTouchGrace);
	}

	// Prayer at the shrine lightens the burden of past failures
	if (URepentanceComponent* Rep = Interactor->FindComponentByClass<URepentanceComponent>())
	{
		Rep->ResolveRepentance(RepentanceReduction);
	}

	if (!bFirstTouchDone)
	{
		bFirstTouchDone = true;
		bActivated      = true;
		ShrineLight->SetIntensity(LitIntensity);
			if (PillarGlow) PillarGlow->SetScalarParameterValue(TEXT("Strength"), LitGlow);

		if (UDBDGameInstance* GI = Cast<UDBDGameInstance>(GetGameInstance()))
		{
			GI->RegisterShrineTouched(ShrineId);
			// Shrines are already "a resurrection anchor" in the fiction - a natural, quiet checkpoint.
			GI->WriteSaveGame();
		}

		OnShrineActivated.Broadcast();
		OnFirstActivation();
	}
	else if (UDBDGameInstance* GI = Cast<UDBDGameInstance>(GetGameInstance()))
	{
		// Kneeling again is a rest as much as the first time: it becomes the place Continue returns to, and the journey is written.
		GI->RegisterShrineTouched(ShrineId);
		GI->WriteSaveGame();
	}
}

// ── Proximity ─────────────────────────────────────────────────────────────────

void AShrineActor::OnGraceSphereOverlapBegin(UPrimitiveComponent* Comp, AActor* OtherActor,
                                              UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
                                              bool bFromSweep, const FHitResult& SweepResult)
{
	if (UDawnLightComponent* Light = OtherActor->FindComponentByClass<UDawnLightComponent>())
	{
		Light->SetAtShrine(true);
	}
}

void AShrineActor::OnGraceSphereOverlapEnd(UPrimitiveComponent* Comp, AActor* OtherActor,
                                            UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (UDawnLightComponent* Light = OtherActor->FindComponentByClass<UDawnLightComponent>())
	{
		Light->SetAtShrine(false);
	}
}
