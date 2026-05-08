#include "Actors/SanctuaryVolume.h"
#include "Components/BoxComponent.h"
#include "Components/DawnLightComponent.h"

ASanctuaryVolume::ASanctuaryVolume()
{
	PrimaryActorTick.bCanEverTick = false;

	SanctuaryBox = CreateDefaultSubobject<UBoxComponent>(TEXT("SanctuaryBox"));
	SetRootComponent(SanctuaryBox);

	SanctuaryBox->SetBoxExtent(FVector(400.0f, 400.0f, 200.0f));
	SanctuaryBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	SanctuaryBox->SetCollisionResponseToAllChannels(ECR_Ignore);
	SanctuaryBox->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	SanctuaryBox->SetGenerateOverlapEvents(true);
}

void ASanctuaryVolume::BeginPlay()
{
	Super::BeginPlay();
	SanctuaryBox->OnComponentBeginOverlap.AddDynamic(this, &ASanctuaryVolume::OnOverlapBegin);
	SanctuaryBox->OnComponentEndOverlap.AddDynamic(this, &ASanctuaryVolume::OnOverlapEnd);

	// OnComponentBeginOverlap never fires for actors that spawn inside the volume.
	// Check immediately so Auren is protected if his Player Start is inside the box.
	TArray<AActor*> AlreadyInside;
	SanctuaryBox->GetOverlappingActors(AlreadyInside);
	for (AActor* Actor : AlreadyInside)
	{
		if (UDawnLightComponent* Light = GetAurenLight(Actor))
		{
			bAurenInside = true;
			Light->SetAtShrine(true);
			OnSanctuaryEntered.Broadcast();
			break;
		}
	}
}

void ASanctuaryVolume::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
                                       UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
                                       bool bFromSweep, const FHitResult& SweepResult)
{
	if (!bIsActive) return;

	UDawnLightComponent* Light = GetAurenLight(OtherActor);
	if (!Light) return;

	bAurenInside = true;
	Light->SetAtShrine(true);
	OnSanctuaryEntered.Broadcast();
}

void ASanctuaryVolume::OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
                                     UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (!bIsActive) return;

	UDawnLightComponent* Light = GetAurenLight(OtherActor);
	if (!Light) return;

	bAurenInside = false;
	Light->SetAtShrine(false);
	OnSanctuaryLeft.Broadcast();
	OnGraceWithdrawn();

	if (bOneShot)
	{
		bIsActive = false;
		SanctuaryBox->SetGenerateOverlapEvents(false);
	}
}

UDawnLightComponent* ASanctuaryVolume::GetAurenLight(AActor* Actor) const
{
	if (!Actor) return nullptr;
	return Actor->FindComponentByClass<UDawnLightComponent>();
}
