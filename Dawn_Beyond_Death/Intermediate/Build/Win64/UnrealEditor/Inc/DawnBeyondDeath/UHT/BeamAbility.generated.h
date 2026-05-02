// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "Abilities/BeamAbility.h"

#ifdef DAWNBEYONDDEATH_BeamAbility_generated_h
#error "BeamAbility.generated.h already included, missing '#pragma once' in BeamAbility.h"
#endif
#define DAWNBEYONDDEATH_BeamAbility_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS

// ********** Begin Delegate FOnBeamStateChanged ***************************************************
#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Abilities_BeamAbility_h_56_DELEGATE \
static void FOnBeamStateChanged_DelegateWrapper(const FMulticastScriptDelegate& OnBeamStateChanged, bool bActive);


// ********** End Delegate FOnBeamStateChanged *****************************************************

// ********** Begin Class UBeamAbility *************************************************************
#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Abilities_BeamAbility_h_23_RPC_WRAPPERS_NO_PURE_DECLS \
	DECLARE_FUNCTION(execStopBeam); \
	DECLARE_FUNCTION(execStartBeam);


struct Z_Construct_UClass_UBeamAbility_Statics;
DAWNBEYONDDEATH_API UClass* Z_Construct_UClass_UBeamAbility_NoRegister();

#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Abilities_BeamAbility_h_23_INCLASS_NO_PURE_DECLS \
private: \
	static void StaticRegisterNativesUBeamAbility(); \
	friend struct ::Z_Construct_UClass_UBeamAbility_Statics; \
	static UClass* GetPrivateStaticClass(); \
	friend DAWNBEYONDDEATH_API UClass* ::Z_Construct_UClass_UBeamAbility_NoRegister(); \
public: \
	DECLARE_CLASS2(UBeamAbility, UActorComponent, COMPILED_IN_FLAGS(0 | CLASS_Config), CASTCLASS_None, TEXT("/Script/DawnBeyondDeath"), Z_Construct_UClass_UBeamAbility_NoRegister) \
	DECLARE_SERIALIZER(UBeamAbility)


#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Abilities_BeamAbility_h_23_ENHANCED_CONSTRUCTORS \
	/** Deleted move- and copy-constructors, should never be used */ \
	UBeamAbility(UBeamAbility&&) = delete; \
	UBeamAbility(const UBeamAbility&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, UBeamAbility); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(UBeamAbility); \
	DEFINE_DEFAULT_CONSTRUCTOR_CALL(UBeamAbility) \
	NO_API virtual ~UBeamAbility();


#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Abilities_BeamAbility_h_20_PROLOG
#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Abilities_BeamAbility_h_23_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Abilities_BeamAbility_h_23_RPC_WRAPPERS_NO_PURE_DECLS \
	FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Abilities_BeamAbility_h_23_INCLASS_NO_PURE_DECLS \
	FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Abilities_BeamAbility_h_23_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class UBeamAbility;

// ********** End Class UBeamAbility ***************************************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Abilities_BeamAbility_h

PRAGMA_ENABLE_DEPRECATION_WARNINGS
