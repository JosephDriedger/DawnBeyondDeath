// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "Components/DawnLightComponent.h"

#ifdef DAWNBEYONDDEATH_DawnLightComponent_generated_h
#error "DawnLightComponent.generated.h already included, missing '#pragma once' in DawnLightComponent.h"
#endif
#define DAWNBEYONDDEATH_DawnLightComponent_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS

// ********** Begin Delegate FOnLightLevelChanged **************************************************
#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_DawnLightComponent_h_7_DELEGATE \
DAWNBEYONDDEATH_API void FOnLightLevelChanged_DelegateWrapper(const FMulticastScriptDelegate& OnLightLevelChanged, float NewLevel);


// ********** End Delegate FOnLightLevelChanged ****************************************************

// ********** Begin Delegate FOnLightDepleted ******************************************************
#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_DawnLightComponent_h_8_DELEGATE \
DAWNBEYONDDEATH_API void FOnLightDepleted_DelegateWrapper(const FMulticastScriptDelegate& OnLightDepleted);


// ********** End Delegate FOnLightDepleted ********************************************************

// ********** Begin Delegate FOnLightRestored ******************************************************
#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_DawnLightComponent_h_9_DELEGATE \
DAWNBEYONDDEATH_API void FOnLightRestored_DelegateWrapper(const FMulticastScriptDelegate& OnLightRestored);


// ********** End Delegate FOnLightRestored ********************************************************

// ********** Begin Class UDawnLightComponent ******************************************************
#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_DawnLightComponent_h_19_RPC_WRAPPERS_NO_PURE_DECLS \
	DECLARE_FUNCTION(execSetAtShrine); \
	DECLARE_FUNCTION(execSetInDarkRegion); \
	DECLARE_FUNCTION(execRestoreLight); \
	DECLARE_FUNCTION(execConsumeLight); \
	DECLARE_FUNCTION(execGetLightNormalized);


struct Z_Construct_UClass_UDawnLightComponent_Statics;
DAWNBEYONDDEATH_API UClass* Z_Construct_UClass_UDawnLightComponent_NoRegister();

#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_DawnLightComponent_h_19_INCLASS_NO_PURE_DECLS \
private: \
	static void StaticRegisterNativesUDawnLightComponent(); \
	friend struct ::Z_Construct_UClass_UDawnLightComponent_Statics; \
	static UClass* GetPrivateStaticClass(); \
	friend DAWNBEYONDDEATH_API UClass* ::Z_Construct_UClass_UDawnLightComponent_NoRegister(); \
public: \
	DECLARE_CLASS2(UDawnLightComponent, UActorComponent, COMPILED_IN_FLAGS(0 | CLASS_Config), CASTCLASS_None, TEXT("/Script/DawnBeyondDeath"), Z_Construct_UClass_UDawnLightComponent_NoRegister) \
	DECLARE_SERIALIZER(UDawnLightComponent)


#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_DawnLightComponent_h_19_ENHANCED_CONSTRUCTORS \
	/** Deleted move- and copy-constructors, should never be used */ \
	UDawnLightComponent(UDawnLightComponent&&) = delete; \
	UDawnLightComponent(const UDawnLightComponent&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, UDawnLightComponent); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(UDawnLightComponent); \
	DEFINE_DEFAULT_CONSTRUCTOR_CALL(UDawnLightComponent) \
	NO_API virtual ~UDawnLightComponent();


#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_DawnLightComponent_h_16_PROLOG
#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_DawnLightComponent_h_19_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_DawnLightComponent_h_19_RPC_WRAPPERS_NO_PURE_DECLS \
	FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_DawnLightComponent_h_19_INCLASS_NO_PURE_DECLS \
	FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_DawnLightComponent_h_19_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class UDawnLightComponent;

// ********** End Class UDawnLightComponent ********************************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_DawnLightComponent_h

PRAGMA_ENABLE_DEPRECATION_WARNINGS
