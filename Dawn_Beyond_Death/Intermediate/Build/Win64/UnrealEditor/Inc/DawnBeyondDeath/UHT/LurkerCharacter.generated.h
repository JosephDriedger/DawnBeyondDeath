// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "Characters/LurkerCharacter.h"

#ifdef DAWNBEYONDDEATH_LurkerCharacter_generated_h
#error "LurkerCharacter.generated.h already included, missing '#pragma once' in LurkerCharacter.h"
#endif
#define DAWNBEYONDDEATH_LurkerCharacter_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS

// ********** Begin Class ALurkerCharacter *********************************************************
struct Z_Construct_UClass_ALurkerCharacter_Statics;
DAWNBEYONDDEATH_API UClass* Z_Construct_UClass_ALurkerCharacter_NoRegister();

#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_LurkerCharacter_h_24_INCLASS_NO_PURE_DECLS \
private: \
	static void StaticRegisterNativesALurkerCharacter(); \
	friend struct ::Z_Construct_UClass_ALurkerCharacter_Statics; \
	static UClass* GetPrivateStaticClass(); \
	friend DAWNBEYONDDEATH_API UClass* ::Z_Construct_UClass_ALurkerCharacter_NoRegister(); \
public: \
	DECLARE_CLASS2(ALurkerCharacter, AEnemyCharacterBase, COMPILED_IN_FLAGS(0 | CLASS_Config), CASTCLASS_None, TEXT("/Script/DawnBeyondDeath"), Z_Construct_UClass_ALurkerCharacter_NoRegister) \
	DECLARE_SERIALIZER(ALurkerCharacter)


#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_LurkerCharacter_h_24_ENHANCED_CONSTRUCTORS \
	/** Deleted move- and copy-constructors, should never be used */ \
	ALurkerCharacter(ALurkerCharacter&&) = delete; \
	ALurkerCharacter(const ALurkerCharacter&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, ALurkerCharacter); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(ALurkerCharacter); \
	DEFINE_DEFAULT_CONSTRUCTOR_CALL(ALurkerCharacter) \
	NO_API virtual ~ALurkerCharacter();


#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_LurkerCharacter_h_21_PROLOG
#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_LurkerCharacter_h_24_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_LurkerCharacter_h_24_INCLASS_NO_PURE_DECLS \
	FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_LurkerCharacter_h_24_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class ALurkerCharacter;

// ********** End Class ALurkerCharacter ***********************************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_LurkerCharacter_h

PRAGMA_ENABLE_DEPRECATION_WARNINGS
