// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "Characters/DBDCharacterBase.h"

#ifdef DAWNBEYONDDEATH_DBDCharacterBase_generated_h
#error "DBDCharacterBase.generated.h already included, missing '#pragma once' in DBDCharacterBase.h"
#endif
#define DAWNBEYONDDEATH_DBDCharacterBase_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
class AActor;
class UDeathSystemComponent;
class UEchoComponent;
class UGraceComponent;
class URepentanceComponent;

// ********** Begin Class ADBDCharacterBase ********************************************************
#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_DBDCharacterBase_h_20_RPC_WRAPPERS_NO_PURE_DECLS \
	DECLARE_FUNCTION(execOnDeath); \
	DECLARE_FUNCTION(execGetRepentanceSystem); \
	DECLARE_FUNCTION(execGetEchoSystem); \
	DECLARE_FUNCTION(execGetGraceSystem); \
	DECLARE_FUNCTION(execGetDeathSystem); \
	DECLARE_FUNCTION(execHeal); \
	DECLARE_FUNCTION(execApplyDamage); \
	DECLARE_FUNCTION(execIsAlive); \
	DECLARE_FUNCTION(execGetHealthNormalized);


#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_DBDCharacterBase_h_20_CALLBACK_WRAPPERS
struct Z_Construct_UClass_ADBDCharacterBase_Statics;
DAWNBEYONDDEATH_API UClass* Z_Construct_UClass_ADBDCharacterBase_NoRegister();

#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_DBDCharacterBase_h_20_INCLASS_NO_PURE_DECLS \
private: \
	static void StaticRegisterNativesADBDCharacterBase(); \
	friend struct ::Z_Construct_UClass_ADBDCharacterBase_Statics; \
	static UClass* GetPrivateStaticClass(); \
	friend DAWNBEYONDDEATH_API UClass* ::Z_Construct_UClass_ADBDCharacterBase_NoRegister(); \
public: \
	DECLARE_CLASS2(ADBDCharacterBase, ACharacter, COMPILED_IN_FLAGS(CLASS_Abstract | CLASS_Config), CASTCLASS_None, TEXT("/Script/DawnBeyondDeath"), Z_Construct_UClass_ADBDCharacterBase_NoRegister) \
	DECLARE_SERIALIZER(ADBDCharacterBase)


#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_DBDCharacterBase_h_20_ENHANCED_CONSTRUCTORS \
	/** Deleted move- and copy-constructors, should never be used */ \
	ADBDCharacterBase(ADBDCharacterBase&&) = delete; \
	ADBDCharacterBase(const ADBDCharacterBase&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, ADBDCharacterBase); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(ADBDCharacterBase); \
	DEFINE_ABSTRACT_DEFAULT_CONSTRUCTOR_CALL(ADBDCharacterBase) \
	NO_API virtual ~ADBDCharacterBase();


#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_DBDCharacterBase_h_17_PROLOG
#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_DBDCharacterBase_h_20_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_DBDCharacterBase_h_20_RPC_WRAPPERS_NO_PURE_DECLS \
	FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_DBDCharacterBase_h_20_CALLBACK_WRAPPERS \
	FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_DBDCharacterBase_h_20_INCLASS_NO_PURE_DECLS \
	FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_DBDCharacterBase_h_20_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class ADBDCharacterBase;

// ********** End Class ADBDCharacterBase **********************************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_DBDCharacterBase_h

PRAGMA_ENABLE_DEPRECATION_WARNINGS
