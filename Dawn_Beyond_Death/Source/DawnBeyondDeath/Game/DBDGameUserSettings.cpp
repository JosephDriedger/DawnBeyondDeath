#include "Game/DBDGameUserSettings.h"

UDBDGameUserSettings* UDBDGameUserSettings::Get()
{
	return Cast<UDBDGameUserSettings>(UGameUserSettings::GetGameUserSettings());
}
