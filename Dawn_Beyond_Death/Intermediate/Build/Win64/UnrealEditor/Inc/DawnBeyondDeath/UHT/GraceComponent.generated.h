// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "Components/GraceComponent.h"

#ifdef DAWNBEYONDDEATH_GraceComponent_generated_h
#error "GraceComponent.generated.h already included, missing '#pragma once' in GraceComponent.h"
#endif
#define DAWNBEYONDDEATH_GraceComponent_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS

// ********** Begin Delegate FOnGraceChanged *******************************************************
#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_GraceComponent_h_7_DELEGATE \
DAWNBEYONDDEATH_API void FOnGraceChanged_DelegateWrapper(const FMulticastScriptDelegate& OnGraceChanged, float NewGrace);


// ********** End Delegate FOnGraceChanged *********************************************************

// ********** Begin Delegate FOnGraceMaxReached ****************************************************
#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_GraceComponent_h_8_DELEGATE \
DAWNBEYONDDEATH_API void FOnGraceMaxReached_DelegateWrapper(const FMulticastScriptDelegate& OnGraceMaxReached);


// ********** End Delegate FOnGraceMaxReached ******************************************************

// ********** Begin Delegate FOnGraceLost **********************************************************
#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_GraceComponent_h_9_DELEGATE \
DAWNBEYONDDEATH_API void FOnGraceLost_DelegateWrapper(const FMulticastScriptDelegate& OnGraceLost);


// ********** End Delegate FOnGraceLost ************************************************************

// ********** Begin Class UGraceComponent **********************************************************
#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_GraceComponent_h_21_RPC_WRAPPERS_NO_PURE_DECLS \
	DECLARE_FUNCTION(execCanResurrect); \
	DECLARE_FUNCTION(execAttemptResurrection); \
	DECLARE_FUNCTION(execSpendGrace); \
	DECLARE_FUNCTION(execAddGrace); \
	DECLARE_FUNCTION(execGetGraceNormalized);


struct Z_Construct_UClass_UGraceComponent_Statics;
DAWNBEYONDDEATH_API UClass* Z_Construct_UClass_UGraceComponent_NoRegister();

#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_GraceComponent_h_21_INCLASS_NO_PURE_DECLS \
private: \
	static void StaticRegisterNativesUGraceComponent(); \
	friend struct ::Z_Construct_UClass_UGraceComponent_Statics; \
	static UClass* GetPrivateStaticClass(); \
	friend DAWNBEYONDDEATH_API UClass* ::Z_Construct_UClass_UGraceComponent_NoRegister(); \
public: \
	DECLARE_CLASS2(UGraceComponent, UActorComponent, COMPILED_IN_FLAGS(0 | CLASS_Config), CASTCLASS_None, TEXT("/Script/DawnBeyondDeath"), Z_Construct_UClass_UGraceComponent_NoRegister) \
	DECLARE_SERIALIZER(UGraceComponent)


#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_GraceComponent_h_21_ENHANCED_CONSTRUCTORS \
	/** Deleted move- and copy-constructors, should never be used */ \
	UGraceComponent(UGraceComponent&&) = delete; \
	UGraceComponent(const UGraceComponent&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, UGraceComponent); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(UGraceComponent); \
	DEFINE_DEFAULT_CONSTRUCTOR_CALL(UGraceComponent) \
	NO_API virtual ~UGraceComponent();


#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_GraceComponent_h_18_PROLOG
#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_GraceComponent_h_21_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_GraceComponent_h_21_RPC_WRAPPERS_NO_PURE_DECLS \
	FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_GraceComponent_h_21_INCLASS_NO_PURE_DECLS \
	FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_GraceComponent_h_21_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class UGraceComponent;

// ********** End Class UGraceComponent ************************************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_GraceComponent_h

PRAGMA_ENABLE_DEPRECATION_WARNINGS
