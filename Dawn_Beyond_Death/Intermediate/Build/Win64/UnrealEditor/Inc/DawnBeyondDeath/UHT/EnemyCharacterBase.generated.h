// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "Characters/EnemyCharacterBase.h"

#ifdef DAWNBEYONDDEATH_EnemyCharacterBase_generated_h
#error "EnemyCharacterBase.generated.h already included, missing '#pragma once' in EnemyCharacterBase.h"
#endif
#define DAWNBEYONDDEATH_EnemyCharacterBase_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS

// ********** Begin Class AEnemyCharacterBase ******************************************************
#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_EnemyCharacterBase_h_16_RPC_WRAPPERS_NO_PURE_DECLS \
	DECLARE_FUNCTION(execOnStopFleeing); \
	DECLARE_FUNCTION(execOnStartFleeing); \
	DECLARE_FUNCTION(execReactToLight);


#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_EnemyCharacterBase_h_16_CALLBACK_WRAPPERS
struct Z_Construct_UClass_AEnemyCharacterBase_Statics;
DAWNBEYONDDEATH_API UClass* Z_Construct_UClass_AEnemyCharacterBase_NoRegister();

#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_EnemyCharacterBase_h_16_INCLASS_NO_PURE_DECLS \
private: \
	static void StaticRegisterNativesAEnemyCharacterBase(); \
	friend struct ::Z_Construct_UClass_AEnemyCharacterBase_Statics; \
	static UClass* GetPrivateStaticClass(); \
	friend DAWNBEYONDDEATH_API UClass* ::Z_Construct_UClass_AEnemyCharacterBase_NoRegister(); \
public: \
	DECLARE_CLASS2(AEnemyCharacterBase, ADBDCharacterBase, COMPILED_IN_FLAGS(CLASS_Abstract | CLASS_Config), CASTCLASS_None, TEXT("/Script/DawnBeyondDeath"), Z_Construct_UClass_AEnemyCharacterBase_NoRegister) \
	DECLARE_SERIALIZER(AEnemyCharacterBase)


#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_EnemyCharacterBase_h_16_ENHANCED_CONSTRUCTORS \
	/** Deleted move- and copy-constructors, should never be used */ \
	AEnemyCharacterBase(AEnemyCharacterBase&&) = delete; \
	AEnemyCharacterBase(const AEnemyCharacterBase&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, AEnemyCharacterBase); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(AEnemyCharacterBase); \
	DEFINE_ABSTRACT_DEFAULT_CONSTRUCTOR_CALL(AEnemyCharacterBase) \
	NO_API virtual ~AEnemyCharacterBase();


#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_EnemyCharacterBase_h_13_PROLOG
#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_EnemyCharacterBase_h_16_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_EnemyCharacterBase_h_16_RPC_WRAPPERS_NO_PURE_DECLS \
	FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_EnemyCharacterBase_h_16_CALLBACK_WRAPPERS \
	FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_EnemyCharacterBase_h_16_INCLASS_NO_PURE_DECLS \
	FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_EnemyCharacterBase_h_16_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class AEnemyCharacterBase;

// ********** End Class AEnemyCharacterBase ********************************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_EnemyCharacterBase_h

PRAGMA_ENABLE_DEPRECATION_WARNINGS
