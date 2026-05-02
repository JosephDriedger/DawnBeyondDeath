// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "Components/DeathSystemComponent.h"

#ifdef DAWNBEYONDDEATH_DeathSystemComponent_generated_h
#error "DeathSystemComponent.generated.h already included, missing '#pragma once' in DeathSystemComponent.h"
#endif
#define DAWNBEYONDDEATH_DeathSystemComponent_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
enum class EDeathState : uint8;

// ********** Begin Delegate FOnDeathStateChanged **************************************************
#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_DeathSystemComponent_h_16_DELEGATE \
DAWNBEYONDDEATH_API void FOnDeathStateChanged_DelegateWrapper(const FMulticastScriptDelegate& OnDeathStateChanged, EDeathState NewState);


// ********** End Delegate FOnDeathStateChanged ****************************************************

// ********** Begin Delegate FOnDeathCountChanged **************************************************
#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_DeathSystemComponent_h_17_DELEGATE \
DAWNBEYONDDEATH_API void FOnDeathCountChanged_DelegateWrapper(const FMulticastScriptDelegate& OnDeathCountChanged, int32 NewCount);


// ********** End Delegate FOnDeathCountChanged ****************************************************

// ********** Begin Class UDeathSystemComponent ****************************************************
#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_DeathSystemComponent_h_28_RPC_WRAPPERS_NO_PURE_DECLS \
	DECLARE_FUNCTION(execIsInLiminal); \
	DECLARE_FUNCTION(execIsAlive); \
	DECLARE_FUNCTION(execSetShrineLocation); \
	DECLARE_FUNCTION(execAcceptGrace); \
	DECLARE_FUNCTION(execTriggerDeath);


struct Z_Construct_UClass_UDeathSystemComponent_Statics;
DAWNBEYONDDEATH_API UClass* Z_Construct_UClass_UDeathSystemComponent_NoRegister();

#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_DeathSystemComponent_h_28_INCLASS_NO_PURE_DECLS \
private: \
	static void StaticRegisterNativesUDeathSystemComponent(); \
	friend struct ::Z_Construct_UClass_UDeathSystemComponent_Statics; \
	static UClass* GetPrivateStaticClass(); \
	friend DAWNBEYONDDEATH_API UClass* ::Z_Construct_UClass_UDeathSystemComponent_NoRegister(); \
public: \
	DECLARE_CLASS2(UDeathSystemComponent, UActorComponent, COMPILED_IN_FLAGS(0 | CLASS_Config), CASTCLASS_None, TEXT("/Script/DawnBeyondDeath"), Z_Construct_UClass_UDeathSystemComponent_NoRegister) \
	DECLARE_SERIALIZER(UDeathSystemComponent)


#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_DeathSystemComponent_h_28_ENHANCED_CONSTRUCTORS \
	/** Deleted move- and copy-constructors, should never be used */ \
	UDeathSystemComponent(UDeathSystemComponent&&) = delete; \
	UDeathSystemComponent(const UDeathSystemComponent&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, UDeathSystemComponent); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(UDeathSystemComponent); \
	DEFINE_DEFAULT_CONSTRUCTOR_CALL(UDeathSystemComponent) \
	NO_API virtual ~UDeathSystemComponent();


#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_DeathSystemComponent_h_25_PROLOG
#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_DeathSystemComponent_h_28_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_DeathSystemComponent_h_28_RPC_WRAPPERS_NO_PURE_DECLS \
	FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_DeathSystemComponent_h_28_INCLASS_NO_PURE_DECLS \
	FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_DeathSystemComponent_h_28_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class UDeathSystemComponent;

// ********** End Class UDeathSystemComponent ******************************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_DeathSystemComponent_h

// ********** Begin Enum EDeathState ***************************************************************
#define FOREACH_ENUM_EDEATHSTATE(op) \
	op(EDeathState::Alive) \
	op(EDeathState::Liminal) \
	op(EDeathState::Returning) \
	op(EDeathState::Departed) 

enum class EDeathState : uint8;
template<> struct TIsUEnumClass<EDeathState> { enum { Value = true }; };
template<> DAWNBEYONDDEATH_NON_ATTRIBUTED_API UEnum* StaticEnum<EDeathState>();
// ********** End Enum EDeathState *****************************************************************

PRAGMA_ENABLE_DEPRECATION_WARNINGS
