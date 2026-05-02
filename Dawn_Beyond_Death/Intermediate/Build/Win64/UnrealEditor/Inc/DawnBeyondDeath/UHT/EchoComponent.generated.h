// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "Components/EchoComponent.h"

#ifdef DAWNBEYONDDEATH_EchoComponent_generated_h
#error "EchoComponent.generated.h already included, missing '#pragma once' in EchoComponent.h"
#endif
#define DAWNBEYONDDEATH_EchoComponent_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
struct FEchoRecord;

// ********** Begin ScriptStruct FEchoRecord *******************************************************
struct Z_Construct_UScriptStruct_FEchoRecord_Statics;
#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_EchoComponent_h_11_GENERATED_BODY \
	friend struct ::Z_Construct_UScriptStruct_FEchoRecord_Statics; \
	DAWNBEYONDDEATH_API static class UScriptStruct* StaticStruct();


struct FEchoRecord;
// ********** End ScriptStruct FEchoRecord *********************************************************

// ********** Begin Delegate FOnEchoRecorded *******************************************************
#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_EchoComponent_h_20_DELEGATE \
DAWNBEYONDDEATH_API void FOnEchoRecorded_DelegateWrapper(const FMulticastScriptDelegate& OnEchoRecorded, FEchoRecord Echo);


// ********** End Delegate FOnEchoRecorded *********************************************************

// ********** Begin Class UEchoComponent ***********************************************************
#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_EchoComponent_h_31_RPC_WRAPPERS_NO_PURE_DECLS \
	DECLARE_FUNCTION(execClearEchoes); \
	DECLARE_FUNCTION(execGetLatestEcho); \
	DECLARE_FUNCTION(execRecordDeathEcho);


struct Z_Construct_UClass_UEchoComponent_Statics;
DAWNBEYONDDEATH_API UClass* Z_Construct_UClass_UEchoComponent_NoRegister();

#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_EchoComponent_h_31_INCLASS_NO_PURE_DECLS \
private: \
	static void StaticRegisterNativesUEchoComponent(); \
	friend struct ::Z_Construct_UClass_UEchoComponent_Statics; \
	static UClass* GetPrivateStaticClass(); \
	friend DAWNBEYONDDEATH_API UClass* ::Z_Construct_UClass_UEchoComponent_NoRegister(); \
public: \
	DECLARE_CLASS2(UEchoComponent, UActorComponent, COMPILED_IN_FLAGS(0 | CLASS_Config), CASTCLASS_None, TEXT("/Script/DawnBeyondDeath"), Z_Construct_UClass_UEchoComponent_NoRegister) \
	DECLARE_SERIALIZER(UEchoComponent)


#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_EchoComponent_h_31_ENHANCED_CONSTRUCTORS \
	/** Deleted move- and copy-constructors, should never be used */ \
	UEchoComponent(UEchoComponent&&) = delete; \
	UEchoComponent(const UEchoComponent&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, UEchoComponent); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(UEchoComponent); \
	DEFINE_DEFAULT_CONSTRUCTOR_CALL(UEchoComponent) \
	NO_API virtual ~UEchoComponent();


#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_EchoComponent_h_28_PROLOG
#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_EchoComponent_h_31_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_EchoComponent_h_31_RPC_WRAPPERS_NO_PURE_DECLS \
	FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_EchoComponent_h_31_INCLASS_NO_PURE_DECLS \
	FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_EchoComponent_h_31_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class UEchoComponent;

// ********** End Class UEchoComponent *************************************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_EchoComponent_h

PRAGMA_ENABLE_DEPRECATION_WARNINGS
