#include "World/DBDImpactShake.h"

#include "Camera/PlayerCameraManager.h"
#include "GameFramework/PlayerController.h"

void UDBDImpactShake::Kick(float Strength)
{
	Amount = FMath::Min(1.0f, Amount + FMath::Clamp(Strength, 0.0f, 1.0f));
}

UDBDImpactShake* UDBDImpactShake::Get(APlayerController* PC)
{
	APlayerCameraManager* Cam = PC ? PC->PlayerCameraManager.Get() : nullptr;
	if (!Cam) return nullptr;
	if (UDBDImpactShake* Existing = Cast<UDBDImpactShake>(Cam->FindCameraModifierByClass(UDBDImpactShake::StaticClass())))
	{
		return Existing;
	}
	return Cast<UDBDImpactShake>(Cam->AddNewCameraModifier(UDBDImpactShake::StaticClass()));
}

bool UDBDImpactShake::ModifyCamera(float DeltaTime, FMinimalViewInfo& InOutPOV)
{
	Super::ModifyCamera(DeltaTime, InOutPOV);
	if (Amount <= 0.001f) return false;

	// A rough, fast wobble (two unrelated frequencies per axis) that dies away.
	Phase += DeltaTime;
	const float D = MaxDegrees * Amount;
	InOutPOV.Rotation.Pitch += D * (0.7f * FMath::Sin(Phase * 47.0f) + 0.3f * FMath::Sin(Phase * 83.0f + 1.3f));
	InOutPOV.Rotation.Yaw += D * 0.6f * (0.6f * FMath::Sin(Phase * 39.0f + 0.7f) + 0.4f * FMath::Sin(Phase * 71.0f));
	InOutPOV.Location.Z += D * 6.0f * FMath::Sin(Phase * 55.0f);
	Amount = FMath::Max(0.0f, Amount - DeltaTime * Settle * FMath::Max(Amount, 0.25f));
	return false;
}
