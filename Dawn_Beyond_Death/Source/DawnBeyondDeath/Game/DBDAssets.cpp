#include "Game/DBDAssets.h"

#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"

namespace
{
	UMaterialInstanceDynamic* MakeTinted(UObject* Outer, const TCHAR* Path, const FLinearColor& Color, float Strength)
	{
		UMaterialInterface* Base = LoadObject<UMaterialInterface>(nullptr, Path);
		if (!Base) return nullptr;
		UMaterialInstanceDynamic* MID = UMaterialInstanceDynamic::Create(Base, Outer);
		if (MID)
		{
			MID->SetVectorParameterValue(TEXT("Color"), Color);
			MID->SetScalarParameterValue(TEXT("Strength"), Strength);
		}
		return MID;
	}
}

UMaterialInstanceDynamic* DBDAssets::MakeGlow(UObject* Outer, const FLinearColor& Color, float Strength)
{
	return MakeTinted(Outer, GlowMaterialPath, Color, Strength);
}

UMaterialInstanceDynamic* DBDAssets::MakeCracks(UObject* Outer, const FLinearColor& Color, float Strength)
{
	return MakeTinted(Outer, CracksMaterialPath, Color, Strength);
}
