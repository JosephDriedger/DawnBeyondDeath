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

AShrineActor::AShrineActor()
{
	PrimaryActorTick.bCanEverTick = false;

	ShrineMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ShrineMesh"));
	SetRootComponent(ShrineMesh);

	ShrineLight = CreateDefaultSubobject<UPointLightComponent>(TEXT("ShrineLight"));
	ShrineLight->SetupAttachment(ShrineMesh);
	// Faint until Auren first kneels, then full: a shrine never knelt at was dark, and could not be seen from the road.
	ShrineLight->SetIntensity(UnlitIntensity);
	ShrineLight->SetLightColor(FLinearColor(1.0f, 0.88f, 0.55f));
	ShrineLight->SetAttenuationRadius(1200.0f);
	ShrineLight->SetCastShadows(false);

	GraceSphere = CreateDefaultSubobject<USphereComponent>(TEXT("GraceSphere"));
	GraceSphere->SetupAttachment(ShrineMesh);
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

	// Restore activated state if this shrine was already touched in a prior level
	if (UDBDGameInstance* GI = Cast<UDBDGameInstance>(GetGameInstance()))
	{
		if (GI->WasShrineAlreadyTouched(ShrineId))
		{
			bFirstTouchDone = true;
			bActivated      = true;
			ShrineLight->SetIntensity(LitIntensity);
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

		if (UDBDGameInstance* GI = Cast<UDBDGameInstance>(GetGameInstance()))
		{
			GI->RegisterShrineTouched(ShrineId);
			// Shrines are already "a resurrection anchor" in the fiction - a natural, quiet checkpoint.
			GI->WriteSaveGame();
		}

		OnShrineActivated.Broadcast();
		OnFirstActivation();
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
