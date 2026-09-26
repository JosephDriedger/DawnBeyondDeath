#include "Actors/DarkRegionVolume.h"
#include "Components/BoxComponent.h"
#include "Components/DawnLightComponent.h"
#include "Components/RepentanceComponent.h"

ADarkRegionVolume::ADarkRegionVolume()
{
	// Tick is enabled only while Auren is inside and RepentancePerSecond > 0
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;

	DarkBox = CreateDefaultSubobject<UBoxComponent>(TEXT("DarkBox"));
	SetRootComponent(DarkBox);

	DarkBox->SetBoxExtent(FVector(500.0f, 500.0f, 250.0f));
	DarkBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	DarkBox->SetCollisionResponseToAllChannels(ECR_Ignore);
	DarkBox->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	DarkBox->SetGenerateOverlapEvents(true);
}

void ADarkRegionVolume::BeginPlay()
{
	Super::BeginPlay();

	DarkBox->OnComponentBeginOverlap.AddDynamic(this, &ADarkRegionVolume::OnOverlapBegin);
	DarkBox->OnComponentEndOverlap.AddDynamic(this, &ADarkRegionVolume::OnOverlapEnd);

	// Actors spawning inside don't fire OnComponentBeginOverlap
	TArray<AActor*> AlreadyInside;
	DarkBox->GetOverlappingActors(AlreadyInside);
	for (AActor* Actor : AlreadyInside)
	{
		if (UDawnLightComponent* Light = GetAurenLight(Actor))
		{
			bAurenInside = true;
			TrackedAuren = Actor;
			Light->SetInDarkRegion(true);
			if (RepentancePerSecond > 0.0f) SetActorTickEnabled(true);
			OnAurenEnteredDark.Broadcast();
			break;
		}
	}
}

void ADarkRegionVolume::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!bAurenInside || RepentancePerSecond <= 0.0f) return;

	AActor* Auren = TrackedAuren.Get();
	if (!Auren) return;

	if (URepentanceComponent* Rep = Auren->FindComponentByClass<URepentanceComponent>())
	{
		Rep->AddRepentance(RepentancePerSecond * DeltaTime);
	}
}

void ADarkRegionVolume::OnOverlapBegin(UPrimitiveComponent* Comp, AActor* OtherActor,
                                        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
                                        bool bFromSweep, const FHitResult& SweepResult)
{
	UDawnLightComponent* Light = GetAurenLight(OtherActor);
	if (!Light) return;

	bAurenInside = true;
	TrackedAuren = OtherActor;
	Light->SetInDarkRegion(true);

	if (RepentancePerSecond > 0.0f) SetActorTickEnabled(true);

	OnAurenEnteredDark.Broadcast();
}

void ADarkRegionVolume::OnOverlapEnd(UPrimitiveComponent* Comp, AActor* OtherActor,
                                      UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	UDawnLightComponent* Light = GetAurenLight(OtherActor);
	if (!Light) return;

	bAurenInside = false;
	TrackedAuren.Reset();
	Light->SetInDarkRegion(false);
	SetActorTickEnabled(false);

	OnAurenLeftDark.Broadcast();
}

UDawnLightComponent* ADarkRegionVolume::GetAurenLight(AActor* Actor) const
{
	if (!Actor) return nullptr;
	return Actor->FindComponentByClass<UDawnLightComponent>();
}
