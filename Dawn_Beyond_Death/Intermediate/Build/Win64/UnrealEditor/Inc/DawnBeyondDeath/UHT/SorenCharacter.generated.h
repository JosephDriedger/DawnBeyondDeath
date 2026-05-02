// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "Characters/SorenCharacter.h"

#ifdef DAWNBEYONDDEATH_SorenCharacter_generated_h
#error "SorenCharacter.generated.h already included, missing '#pragma once' in SorenCharacter.h"
#endif
#define DAWNBEYONDDEATH_SorenCharacter_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS

// ********** Begin Delegate FOnScriptedLossTriggered **********************************************
#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_SorenCharacter_h_80_DELEGATE \
static void FOnScriptedLossTriggered_DelegateWrapper(const FMulticastScriptDelegate& OnScriptedLossTriggered);


// ********** End Delegate FOnScriptedLossTriggered ************************************************

// ********** Begin Delegate FOnFinishingMoveStarted ***********************************************
#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_SorenCharacter_h_85_DELEGATE \
static void FOnFinishingMoveStarted_DelegateWrapper(const FMulticastScriptDelegate& OnFinishingMoveStarted);


// ********** End Delegate FOnFinishingMoveStarted *************************************************

// ********** Begin Delegate FOnFightResolved ******************************************************
#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_SorenCharacter_h_90_DELEGATE \
static void FOnFightResolved_DelegateWrapper(const FMulticastScriptDelegate& OnFightResolved);


// ********** End Delegate FOnFightResolved ********************************************************

// ********** Begin Delegate FOnSorenStrike ********************************************************
#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_SorenCharacter_h_95_DELEGATE \
static void FOnSorenStrike_DelegateWrapper(const FMulticastScriptDelegate& OnSorenStrike);


// ********** End Delegate FOnSorenStrike **********************************************************

// ********** Begin Delegate FOnSorenWrath *********************************************************
#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_SorenCharacter_h_100_DELEGATE \
static void FOnSorenWrath_DelegateWrapper(const FMulticastScriptDelegate& OnSorenWrath);


// ********** End Delegate FOnSorenWrath ***********************************************************

// ********** Begin Class ASorenCharacter **********************************************************
#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_SorenCharacter_h_42_RPC_WRAPPERS_NO_PURE_DECLS \
	DECLARE_FUNCTION(execApplyWrathDamageToPlayer); \
	DECLARE_FUNCTION(execApplyStrikeDamageToPlayer); \
	DECLARE_FUNCTION(execFinishingMoveComplete); \
	DECLARE_FUNCTION(execBeginBossFight);


struct Z_Construct_UClass_ASorenCharacter_Statics;
DAWNBEYONDDEATH_API UClass* Z_Construct_UClass_ASorenCharacter_NoRegister();

#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_SorenCharacter_h_42_INCLASS_NO_PURE_DECLS \
private: \
	static void StaticRegisterNativesASorenCharacter(); \
	friend struct ::Z_Construct_UClass_ASorenCharacter_Statics; \
	static UClass* GetPrivateStaticClass(); \
	friend DAWNBEYONDDEATH_API UClass* ::Z_Construct_UClass_ASorenCharacter_NoRegister(); \
public: \
	DECLARE_CLASS2(ASorenCharacter, ADBDCharacterBase, COMPILED_IN_FLAGS(0 | CLASS_Config), CASTCLASS_None, TEXT("/Script/DawnBeyondDeath"), Z_Construct_UClass_ASorenCharacter_NoRegister) \
	DECLARE_SERIALIZER(ASorenCharacter)


#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_SorenCharacter_h_42_ENHANCED_CONSTRUCTORS \
	/** Deleted move- and copy-constructors, should never be used */ \
	ASorenCharacter(ASorenCharacter&&) = delete; \
	ASorenCharacter(const ASorenCharacter&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, ASorenCharacter); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(ASorenCharacter); \
	DEFINE_DEFAULT_CONSTRUCTOR_CALL(ASorenCharacter) \
	NO_API virtual ~ASorenCharacter();


#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_SorenCharacter_h_39_PROLOG
#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_SorenCharacter_h_42_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_SorenCharacter_h_42_RPC_WRAPPERS_NO_PURE_DECLS \
	FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_SorenCharacter_h_42_INCLASS_NO_PURE_DECLS \
	FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_SorenCharacter_h_42_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class ASorenCharacter;

// ********** End Class ASorenCharacter ************************************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_SorenCharacter_h

// ********** Begin Enum ESorenPhase ***************************************************************
#define FOREACH_ENUM_ESORENPHASE(op) \
	op(ESorenPhase::Cinematic) \
	op(ESorenPhase::Engaged) \
	op(ESorenPhase::ScriptedLoss) \
	op(ESorenPhase::FinishingMove) \
	op(ESorenPhase::Resolved) 

enum class ESorenPhase : uint8;
template<> struct TIsUEnumClass<ESorenPhase> { enum { Value = true }; };
template<> DAWNBEYONDDEATH_NON_ATTRIBUTED_API UEnum* StaticEnum<ESorenPhase>();
// ********** End Enum ESorenPhase *****************************************************************

PRAGMA_ENABLE_DEPRECATION_WARNINGS
