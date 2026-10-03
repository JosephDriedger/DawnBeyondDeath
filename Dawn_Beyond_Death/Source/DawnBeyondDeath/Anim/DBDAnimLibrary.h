#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "DBDAnimLibrary.generated.h"

class ACharacter;
class UDBDAnimInstance;

UENUM(BlueprintType)
enum class EDBDAnimCharacter : uint8
{
	Auren,
	Corrupt,
	Lurker,
	Soren,
};

/**
 * UDBDAnimLibrary
 * Knows which baked sequence each named clip uses for every character (see Tools/anim), how it blends, and which
 * events it fires (generated into DBDAnimManifest.inl by Tools/anim/export_clips.py).
 */
UCLASS()
class DAWNBEYONDDEATH_API UDBDAnimLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	/**
	 * Replace the character's Animation Blueprint with the native layer and load its clips.
	 * Returns the configured instance (null if the character has no mesh).
	 */
	UFUNCTION(BlueprintCallable, Category="Dawn|Animation")
	static UDBDAnimInstance* InstallNativeAnimation(ACharacter* Character, EDBDAnimCharacter Kind);

	/** Loads every clip Kind uses and adds them to Out (keep Out referenced): the first of that character to spawn
	 *  then finds them in memory instead of stopping the game to load them. */
	static void PreloadClips(EDBDAnimCharacter Kind, TArray<TObjectPtr<UObject>>& Out);

	/** Natural ground speed (cm/s) of a locomotion asset, from the bake manifest. 0 if unknown. */
	static float GetManifestSpeed(EDBDAnimCharacter Kind, const TCHAR* Asset);
	static float GetManifestDuration(EDBDAnimCharacter Kind, const TCHAR* Asset);
};
