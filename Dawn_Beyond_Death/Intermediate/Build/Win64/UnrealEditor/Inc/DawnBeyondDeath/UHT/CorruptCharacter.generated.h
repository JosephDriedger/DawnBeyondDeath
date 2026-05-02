// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "Characters/CorruptCharacter.h"

#ifdef DAWNBEYONDDEATH_CorruptCharacter_generated_h
#error "CorruptCharacter.generated.h already included, missing '#pragma once' in CorruptCharacter.h"
#endif
#define DAWNBEYONDDEATH_CorruptCharacter_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS

// ********** Begin Delegate FOnPurificationStarted ************************************************
#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_CorruptCharacter_h_50_DELEGATE \
static void FOnPurificationStarted_DelegateWrapper(const FMulticastScriptDelegate& OnPurificationStarted);


// ********** End Delegate FOnPurificationStarted **************************************************

// ********** Begin Delegate FOnCorruptDestroyed ***************************************************
#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_CorruptCharacter_h_55_DELEGATE \
static void FOnCorruptDestroyed_DelegateWrapper(const FMulticastScriptDelegate& OnCorruptDestroyed);


// ********** End Delegate FOnCorruptDestroyed *****************************************************

// ********** Begin Class ACorruptCharacter ********************************************************
#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_CorruptCharacter_h_22_RPC_WRAPPERS_NO_PURE_DECLS \
	DECLARE_FUNCTION(execIsBeingBeamed); \
	DECLARE_FUNCTION(execSetBeingBeamed);


struct Z_Construct_UClass_ACorruptCharacter_Statics;
DAWNBEYONDDEATH_API UClass* Z_Construct_UClass_ACorruptCharacter_NoRegister();

#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_CorruptCharacter_h_22_INCLASS_NO_PURE_DECLS \
private: \
	static void StaticRegisterNativesACorruptCharacter(); \
	friend struct ::Z_Construct_UClass_ACorruptCharacter_Statics; \
	static UClass* GetPrivateStaticClass(); \
	friend DAWNBEYONDDEATH_API UClass* ::Z_Construct_UClass_ACorruptCharacter_NoRegister(); \
public: \
	DECLARE_CLASS2(ACorruptCharacter, AEnemyCharacterBase, COMPILED_IN_FLAGS(0 | CLASS_Config), CASTCLASS_None, TEXT("/Script/DawnBeyondDeath"), Z_Construct_UClass_ACorruptCharacter_NoRegister) \
	DECLARE_SERIALIZER(ACorruptCharacter)


#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_CorruptCharacter_h_22_ENHANCED_CONSTRUCTORS \
	/** Deleted move- and copy-constructors, should never be used */ \
	ACorruptCharacter(ACorruptCharacter&&) = delete; \
	ACorruptCharacter(const ACorruptCharacter&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, ACorruptCharacter); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(ACorruptCharacter); \
	DEFINE_DEFAULT_CONSTRUCTOR_CALL(ACorruptCharacter) \
	NO_API virtual ~ACorruptCharacter();


#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_CorruptCharacter_h_19_PROLOG
#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_CorruptCharacter_h_22_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_CorruptCharacter_h_22_RPC_WRAPPERS_NO_PURE_DECLS \
	FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_CorruptCharacter_h_22_INCLASS_NO_PURE_DECLS \
	FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_CorruptCharacter_h_22_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class ACorruptCharacter;

// ********** End Class ACorruptCharacter **********************************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_CorruptCharacter_h

PRAGMA_ENABLE_DEPRECATION_WARNINGS
