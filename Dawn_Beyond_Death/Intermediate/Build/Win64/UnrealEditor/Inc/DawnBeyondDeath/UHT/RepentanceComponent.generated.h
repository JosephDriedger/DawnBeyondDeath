// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "Components/RepentanceComponent.h"

#ifdef DAWNBEYONDDEATH_RepentanceComponent_generated_h
#error "RepentanceComponent.generated.h already included, missing '#pragma once' in RepentanceComponent.h"
#endif
#define DAWNBEYONDDEATH_RepentanceComponent_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
enum class ERepentanceLevel : uint8;

// ********** Begin Delegate FOnRepentanceLevelChanged *********************************************
#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_RepentanceComponent_h_17_DELEGATE \
DAWNBEYONDDEATH_API void FOnRepentanceLevelChanged_DelegateWrapper(const FMulticastScriptDelegate& OnRepentanceLevelChanged, ERepentanceLevel NewLevel);


// ********** End Delegate FOnRepentanceLevelChanged ***********************************************

// ********** Begin Delegate FOnRepentanceResolved *************************************************
#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_RepentanceComponent_h_18_DELEGATE \
DAWNBEYONDDEATH_API void FOnRepentanceResolved_DelegateWrapper(const FMulticastScriptDelegate& OnRepentanceResolved);


// ********** End Delegate FOnRepentanceResolved ***************************************************

// ********** Begin Class URepentanceComponent *****************************************************
#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_RepentanceComponent_h_29_RPC_WRAPPERS_NO_PURE_DECLS \
	DECLARE_FUNCTION(execFullResolution); \
	DECLARE_FUNCTION(execResolveRepentance); \
	DECLARE_FUNCTION(execAddRepentance); \
	DECLARE_FUNCTION(execGetRepentanceNormalized);


struct Z_Construct_UClass_URepentanceComponent_Statics;
DAWNBEYONDDEATH_API UClass* Z_Construct_UClass_URepentanceComponent_NoRegister();

#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_RepentanceComponent_h_29_INCLASS_NO_PURE_DECLS \
private: \
	static void StaticRegisterNativesURepentanceComponent(); \
	friend struct ::Z_Construct_UClass_URepentanceComponent_Statics; \
	static UClass* GetPrivateStaticClass(); \
	friend DAWNBEYONDDEATH_API UClass* ::Z_Construct_UClass_URepentanceComponent_NoRegister(); \
public: \
	DECLARE_CLASS2(URepentanceComponent, UActorComponent, COMPILED_IN_FLAGS(0 | CLASS_Config), CASTCLASS_None, TEXT("/Script/DawnBeyondDeath"), Z_Construct_UClass_URepentanceComponent_NoRegister) \
	DECLARE_SERIALIZER(URepentanceComponent)


#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_RepentanceComponent_h_29_ENHANCED_CONSTRUCTORS \
	/** Deleted move- and copy-constructors, should never be used */ \
	URepentanceComponent(URepentanceComponent&&) = delete; \
	URepentanceComponent(const URepentanceComponent&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, URepentanceComponent); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(URepentanceComponent); \
	DEFINE_DEFAULT_CONSTRUCTOR_CALL(URepentanceComponent) \
	NO_API virtual ~URepentanceComponent();


#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_RepentanceComponent_h_26_PROLOG
#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_RepentanceComponent_h_29_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_RepentanceComponent_h_29_RPC_WRAPPERS_NO_PURE_DECLS \
	FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_RepentanceComponent_h_29_INCLASS_NO_PURE_DECLS \
	FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_RepentanceComponent_h_29_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class URepentanceComponent;

// ********** End Class URepentanceComponent *******************************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_RepentanceComponent_h

// ********** Begin Enum ERepentanceLevel **********************************************************
#define FOREACH_ENUM_EREPENTANCELEVEL(op) \
	op(ERepentanceLevel::None) \
	op(ERepentanceLevel::Light) \
	op(ERepentanceLevel::Moderate) \
	op(ERepentanceLevel::Heavy) \
	op(ERepentanceLevel::Breaking) 

enum class ERepentanceLevel : uint8;
template<> struct TIsUEnumClass<ERepentanceLevel> { enum { Value = true }; };
template<> DAWNBEYONDDEATH_NON_ATTRIBUTED_API UEnum* StaticEnum<ERepentanceLevel>();
// ********** End Enum ERepentanceLevel ************************************************************

PRAGMA_ENABLE_DEPRECATION_WARNINGS
