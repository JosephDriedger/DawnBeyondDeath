// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "Game/DBDGameMode.h"

#ifdef DAWNBEYONDDEATH_DBDGameMode_generated_h
#error "DBDGameMode.generated.h already included, missing '#pragma once' in DBDGameMode.h"
#endif
#define DAWNBEYONDDEATH_DBDGameMode_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS

// ********** Begin Class ADBDGameMode *************************************************************
#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Game_DBDGameMode_h_15_RPC_WRAPPERS_NO_PURE_DECLS \
	DECLARE_FUNCTION(execOnPlayerDeparted); \
	DECLARE_FUNCTION(execOnRepentanceLevelChanged);


struct Z_Construct_UClass_ADBDGameMode_Statics;
DAWNBEYONDDEATH_API UClass* Z_Construct_UClass_ADBDGameMode_NoRegister();

#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Game_DBDGameMode_h_15_INCLASS_NO_PURE_DECLS \
private: \
	static void StaticRegisterNativesADBDGameMode(); \
	friend struct ::Z_Construct_UClass_ADBDGameMode_Statics; \
	static UClass* GetPrivateStaticClass(); \
	friend DAWNBEYONDDEATH_API UClass* ::Z_Construct_UClass_ADBDGameMode_NoRegister(); \
public: \
	DECLARE_CLASS2(ADBDGameMode, AGameModeBase, COMPILED_IN_FLAGS(0 | CLASS_Transient | CLASS_Config), CASTCLASS_None, TEXT("/Script/DawnBeyondDeath"), Z_Construct_UClass_ADBDGameMode_NoRegister) \
	DECLARE_SERIALIZER(ADBDGameMode)


#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Game_DBDGameMode_h_15_ENHANCED_CONSTRUCTORS \
	/** Deleted move- and copy-constructors, should never be used */ \
	ADBDGameMode(ADBDGameMode&&) = delete; \
	ADBDGameMode(const ADBDGameMode&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, ADBDGameMode); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(ADBDGameMode); \
	DEFINE_DEFAULT_CONSTRUCTOR_CALL(ADBDGameMode) \
	NO_API virtual ~ADBDGameMode();


#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Game_DBDGameMode_h_12_PROLOG
#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Game_DBDGameMode_h_15_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Game_DBDGameMode_h_15_RPC_WRAPPERS_NO_PURE_DECLS \
	FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Game_DBDGameMode_h_15_INCLASS_NO_PURE_DECLS \
	FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Game_DBDGameMode_h_15_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class ADBDGameMode;

// ********** End Class ADBDGameMode ***************************************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Game_DBDGameMode_h

PRAGMA_ENABLE_DEPRECATION_WARNINGS
