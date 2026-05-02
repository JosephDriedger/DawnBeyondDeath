// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "Abilities/PulseAbility.h"

#ifdef DAWNBEYONDDEATH_PulseAbility_generated_h
#error "PulseAbility.generated.h already included, missing '#pragma once' in PulseAbility.h"
#endif
#define DAWNBEYONDDEATH_PulseAbility_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS

// ********** Begin Delegate FOnPulseFired *********************************************************
#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Abilities_PulseAbility_h_52_DELEGATE \
static void FOnPulseFired_DelegateWrapper(const FMulticastScriptDelegate& OnPulseFired);


// ********** End Delegate FOnPulseFired ***********************************************************

// ********** Begin Class UPulseAbility ************************************************************
#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Abilities_PulseAbility_h_20_RPC_WRAPPERS_NO_PURE_DECLS \
	DECLARE_FUNCTION(execActivatePulse);


struct Z_Construct_UClass_UPulseAbility_Statics;
DAWNBEYONDDEATH_API UClass* Z_Construct_UClass_UPulseAbility_NoRegister();

#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Abilities_PulseAbility_h_20_INCLASS_NO_PURE_DECLS \
private: \
	static void StaticRegisterNativesUPulseAbility(); \
	friend struct ::Z_Construct_UClass_UPulseAbility_Statics; \
	static UClass* GetPrivateStaticClass(); \
	friend DAWNBEYONDDEATH_API UClass* ::Z_Construct_UClass_UPulseAbility_NoRegister(); \
public: \
	DECLARE_CLASS2(UPulseAbility, UActorComponent, COMPILED_IN_FLAGS(0 | CLASS_Config), CASTCLASS_None, TEXT("/Script/DawnBeyondDeath"), Z_Construct_UClass_UPulseAbility_NoRegister) \
	DECLARE_SERIALIZER(UPulseAbility)


#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Abilities_PulseAbility_h_20_ENHANCED_CONSTRUCTORS \
	/** Deleted move- and copy-constructors, should never be used */ \
	UPulseAbility(UPulseAbility&&) = delete; \
	UPulseAbility(const UPulseAbility&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, UPulseAbility); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(UPulseAbility); \
	DEFINE_DEFAULT_CONSTRUCTOR_CALL(UPulseAbility) \
	NO_API virtual ~UPulseAbility();


#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Abilities_PulseAbility_h_17_PROLOG
#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Abilities_PulseAbility_h_20_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Abilities_PulseAbility_h_20_RPC_WRAPPERS_NO_PURE_DECLS \
	FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Abilities_PulseAbility_h_20_INCLASS_NO_PURE_DECLS \
	FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Abilities_PulseAbility_h_20_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class UPulseAbility;

// ********** End Class UPulseAbility **************************************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Abilities_PulseAbility_h

PRAGMA_ENABLE_DEPRECATION_WARNINGS
