#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameUserSettings.h"
#include "DBDGameUserSettings.generated.h"

/**
 * UDBDGameUserSettings
 * The engine's user settings (resolution, window mode, scalability, VSync) plus the game's own
 * control options, all saved to GameUserSettings.ini by SaveSettings/ApplySettings.
 * Registered as GameUserSettingsClassName in DefaultEngine.ini.
 */
UCLASS(config = GameUserSettings, configdonotcheckdefaults)
class DAWNBEYONDDEATH_API UDBDGameUserSettings : public UGameUserSettings
{
	GENERATED_BODY()

public:
	/** Multiplier on mouse/stick look input (AAurenCharacter::Look). */
	UPROPERTY(config)
	float LookSensitivity = 1.0f;

	UPROPERTY(config)
	bool bInvertLook = false;

	/** Null only if DefaultEngine.ini's GameUserSettingsClassName stops pointing at this class. */
	static UDBDGameUserSettings* Get();
};
