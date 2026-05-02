// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "AurenCharacter.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
static_assert(!UE_WITH_CONSTINIT_UOBJECT, "This generated code can only be compiled with !UE_WITH_CONSTINIT_OBJECT");
void EmptyLinkFunctionForGeneratedCodeAurenCharacter() {}

// ********** Begin Cross Module References ********************************************************
DAWNBEYONDDEATH_API UClass* Z_Construct_UClass_AAurenCharacter();
DAWNBEYONDDEATH_API UClass* Z_Construct_UClass_AAurenCharacter_NoRegister();
DAWNBEYONDDEATH_API UClass* Z_Construct_UClass_ADBDCharacterBase();
DAWNBEYONDDEATH_API UClass* Z_Construct_UClass_UBeamAbility_NoRegister();
DAWNBEYONDDEATH_API UClass* Z_Construct_UClass_UDawnLightComponent_NoRegister();
DAWNBEYONDDEATH_API UClass* Z_Construct_UClass_UPulseAbility_NoRegister();
ENGINE_API UClass* Z_Construct_UClass_UCameraComponent_NoRegister();
ENGINE_API UClass* Z_Construct_UClass_USpringArmComponent_NoRegister();
ENHANCEDINPUT_API UClass* Z_Construct_UClass_UInputAction_NoRegister();
ENHANCEDINPUT_API UClass* Z_Construct_UClass_UInputMappingContext_NoRegister();
UPackage* Z_Construct_UPackage__Script_DawnBeyondDeath();
// ********** End Cross Module References **********************************************************

// ********** Begin Class AAurenCharacter **********************************************************
FClassRegistrationInfo Z_Registration_Info_UClass_AAurenCharacter;
UClass* AAurenCharacter::GetPrivateStaticClass()
{
	using TClass = AAurenCharacter;
	if (!Z_Registration_Info_UClass_AAurenCharacter.InnerSingleton)
	{
		GetPrivateStaticClassBody(
			TClass::StaticPackage(),
			TEXT("AurenCharacter"),
			Z_Registration_Info_UClass_AAurenCharacter.InnerSingleton,
			StaticRegisterNativesAAurenCharacter,
			sizeof(TClass),
			alignof(TClass),
			TClass::StaticClassFlags,
			TClass::StaticClassCastFlags(),
			TClass::StaticConfigName(),
			(UClass::ClassConstructorType)InternalConstructor<TClass>,
			(UClass::ClassVTableHelperCtorCallerType)InternalVTableHelperCtorCaller<TClass>,
			UOBJECT_CPPCLASS_STATICFUNCTIONS_FORCLASS(TClass),
			&TClass::Super::StaticClass,
			&TClass::WithinClass::StaticClass
		);
	}
	return Z_Registration_Info_UClass_AAurenCharacter.InnerSingleton;
}
UClass* Z_Construct_UClass_AAurenCharacter_NoRegister()
{
	return AAurenCharacter::GetPrivateStaticClass();
}
struct Z_Construct_UClass_AAurenCharacter_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Class_MetaDataParams[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * AAurenCharacter\n * The player character. An Angel of Light waking up in a dying world.\n *\n * Abilities (GDD \xc2\xa7""8.3):\n *   Pulse \xe2\x80\x94 LMB. Radial light burst. Repels enemies. Scales with Light. Free.\n *   Beam  \xe2\x80\x94 RMB hold. Sustained directed beam. Drains Light. Locked < 25%.\n *            Kills a Corrupt via Beam \xe2\x86\x92 purification fires.\n *\n * Movement (GDD \xc2\xa7""8.2):\n *   Walk/run with smooth blending. Sprint only when Light > 60%.\n *   Movement speed scales with Light level.\n */" },
#endif
		{ "HideCategories", "Navigation" },
		{ "IncludePath", "Characters/AurenCharacter.h" },
		{ "ModuleRelativePath", "Characters/AurenCharacter.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "AAurenCharacter\nThe player character. An Angel of Light waking up in a dying world.\n\nAbilities (GDD \xc2\xa7""8.3):\n  Pulse \xe2\x80\x94 LMB. Radial light burst. Repels enemies. Scales with Light. Free.\n  Beam  \xe2\x80\x94 RMB hold. Sustained directed beam. Drains Light. Locked < 25%.\n           Kills a Corrupt via Beam \xe2\x86\x92 purification fires.\n\nMovement (GDD \xc2\xa7""8.2):\n  Walk/run with smooth blending. Sprint only when Light > 60%.\n  Movement speed scales with Light level." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_CameraBoom_MetaData[] = {
		{ "Category", "Dawn|Camera" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// \xe2\x94\x80\xe2\x94\x80 Components \xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\n" },
#endif
		{ "EditInline", "true" },
		{ "ModuleRelativePath", "Characters/AurenCharacter.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "\xe2\x94\x80\xe2\x94\x80 Components \xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_FollowCamera_MetaData[] = {
		{ "Category", "Dawn|Camera" },
		{ "EditInline", "true" },
		{ "ModuleRelativePath", "Characters/AurenCharacter.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_DawnLight_MetaData[] = {
		{ "Category", "Dawn|Light" },
		{ "EditInline", "true" },
		{ "ModuleRelativePath", "Characters/AurenCharacter.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Pulse_MetaData[] = {
		{ "Category", "Dawn|Abilities" },
		{ "EditInline", "true" },
		{ "ModuleRelativePath", "Characters/AurenCharacter.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Beam_MetaData[] = {
		{ "Category", "Dawn|Abilities" },
		{ "EditInline", "true" },
		{ "ModuleRelativePath", "Characters/AurenCharacter.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_DefaultMappingContext_MetaData[] = {
		{ "Category", "Dawn|Input" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// \xe2\x94\x80\xe2\x94\x80 Input Actions \xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\n" },
#endif
		{ "ModuleRelativePath", "Characters/AurenCharacter.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "\xe2\x94\x80\xe2\x94\x80 Input Actions \xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_MoveAction_MetaData[] = {
		{ "Category", "Dawn|Input" },
		{ "ModuleRelativePath", "Characters/AurenCharacter.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_LookAction_MetaData[] = {
		{ "Category", "Dawn|Input" },
		{ "ModuleRelativePath", "Characters/AurenCharacter.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_JumpAction_MetaData[] = {
		{ "Category", "Dawn|Input" },
		{ "ModuleRelativePath", "Characters/AurenCharacter.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_SprintAction_MetaData[] = {
		{ "Category", "Dawn|Input" },
		{ "ModuleRelativePath", "Characters/AurenCharacter.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_PulseAction_MetaData[] = {
		{ "Category", "Dawn|Input" },
		{ "ModuleRelativePath", "Characters/AurenCharacter.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_BeamAction_MetaData[] = {
		{ "Category", "Dawn|Input" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// LMB\n" },
#endif
		{ "ModuleRelativePath", "Characters/AurenCharacter.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "LMB" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_InteractAction_MetaData[] = {
		{ "Category", "Dawn|Input" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// RMB hold\n" },
#endif
		{ "ModuleRelativePath", "Characters/AurenCharacter.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "RMB hold" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_WalkSpeed_MetaData[] = {
		{ "Category", "Dawn|Movement" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// \xe2\x94\x80\xe2\x94\x80 Movement config \xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\n" },
#endif
		{ "ModuleRelativePath", "Characters/AurenCharacter.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "\xe2\x94\x80\xe2\x94\x80 Movement config \xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_SprintSpeed_MetaData[] = {
		{ "Category", "Dawn|Movement" },
		{ "ModuleRelativePath", "Characters/AurenCharacter.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_SprintLightThreshold_MetaData[] = {
		{ "Category", "Dawn|Movement" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Light threshold (normalised) above which sprinting is allowed (GDD: 0.60) */" },
#endif
		{ "ModuleRelativePath", "Characters/AurenCharacter.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Light threshold (normalised) above which sprinting is allowed (GDD: 0.60)" },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Class AAurenCharacter constinit property declarations **************************
	static const UECodeGen_Private::FObjectPropertyParams NewProp_CameraBoom;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_FollowCamera;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_DawnLight;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Pulse;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Beam;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_DefaultMappingContext;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_MoveAction;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_LookAction;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_JumpAction;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_SprintAction;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_PulseAction;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_BeamAction;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_InteractAction;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_WalkSpeed;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_SprintSpeed;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_SprintLightThreshold;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Class AAurenCharacter constinit property declarations ****************************
	static UObject* (*const DependentSingletons[])();
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<AAurenCharacter>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
}; // struct Z_Construct_UClass_AAurenCharacter_Statics

// ********** Begin Class AAurenCharacter Property Definitions *************************************
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UClass_AAurenCharacter_Statics::NewProp_CameraBoom = { "CameraBoom", nullptr, (EPropertyFlags)0x01140000000a001d, UECodeGen_Private::EPropertyGenFlags::Object | UECodeGen_Private::EPropertyGenFlags::ObjectPtr, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(AAurenCharacter, CameraBoom), Z_Construct_UClass_USpringArmComponent_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_CameraBoom_MetaData), NewProp_CameraBoom_MetaData) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UClass_AAurenCharacter_Statics::NewProp_FollowCamera = { "FollowCamera", nullptr, (EPropertyFlags)0x01140000000a001d, UECodeGen_Private::EPropertyGenFlags::Object | UECodeGen_Private::EPropertyGenFlags::ObjectPtr, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(AAurenCharacter, FollowCamera), Z_Construct_UClass_UCameraComponent_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_FollowCamera_MetaData), NewProp_FollowCamera_MetaData) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UClass_AAurenCharacter_Statics::NewProp_DawnLight = { "DawnLight", nullptr, (EPropertyFlags)0x01140000000a001d, UECodeGen_Private::EPropertyGenFlags::Object | UECodeGen_Private::EPropertyGenFlags::ObjectPtr, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(AAurenCharacter, DawnLight), Z_Construct_UClass_UDawnLightComponent_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_DawnLight_MetaData), NewProp_DawnLight_MetaData) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UClass_AAurenCharacter_Statics::NewProp_Pulse = { "Pulse", nullptr, (EPropertyFlags)0x01140000000a001d, UECodeGen_Private::EPropertyGenFlags::Object | UECodeGen_Private::EPropertyGenFlags::ObjectPtr, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(AAurenCharacter, Pulse), Z_Construct_UClass_UPulseAbility_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Pulse_MetaData), NewProp_Pulse_MetaData) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UClass_AAurenCharacter_Statics::NewProp_Beam = { "Beam", nullptr, (EPropertyFlags)0x01140000000a001d, UECodeGen_Private::EPropertyGenFlags::Object | UECodeGen_Private::EPropertyGenFlags::ObjectPtr, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(AAurenCharacter, Beam), Z_Construct_UClass_UBeamAbility_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Beam_MetaData), NewProp_Beam_MetaData) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UClass_AAurenCharacter_Statics::NewProp_DefaultMappingContext = { "DefaultMappingContext", nullptr, (EPropertyFlags)0x0114000000000015, UECodeGen_Private::EPropertyGenFlags::Object | UECodeGen_Private::EPropertyGenFlags::ObjectPtr, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(AAurenCharacter, DefaultMappingContext), Z_Construct_UClass_UInputMappingContext_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_DefaultMappingContext_MetaData), NewProp_DefaultMappingContext_MetaData) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UClass_AAurenCharacter_Statics::NewProp_MoveAction = { "MoveAction", nullptr, (EPropertyFlags)0x0114000000000015, UECodeGen_Private::EPropertyGenFlags::Object | UECodeGen_Private::EPropertyGenFlags::ObjectPtr, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(AAurenCharacter, MoveAction), Z_Construct_UClass_UInputAction_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_MoveAction_MetaData), NewProp_MoveAction_MetaData) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UClass_AAurenCharacter_Statics::NewProp_LookAction = { "LookAction", nullptr, (EPropertyFlags)0x0114000000000015, UECodeGen_Private::EPropertyGenFlags::Object | UECodeGen_Private::EPropertyGenFlags::ObjectPtr, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(AAurenCharacter, LookAction), Z_Construct_UClass_UInputAction_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_LookAction_MetaData), NewProp_LookAction_MetaData) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UClass_AAurenCharacter_Statics::NewProp_JumpAction = { "JumpAction", nullptr, (EPropertyFlags)0x0114000000000015, UECodeGen_Private::EPropertyGenFlags::Object | UECodeGen_Private::EPropertyGenFlags::ObjectPtr, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(AAurenCharacter, JumpAction), Z_Construct_UClass_UInputAction_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_JumpAction_MetaData), NewProp_JumpAction_MetaData) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UClass_AAurenCharacter_Statics::NewProp_SprintAction = { "SprintAction", nullptr, (EPropertyFlags)0x0114000000000015, UECodeGen_Private::EPropertyGenFlags::Object | UECodeGen_Private::EPropertyGenFlags::ObjectPtr, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(AAurenCharacter, SprintAction), Z_Construct_UClass_UInputAction_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_SprintAction_MetaData), NewProp_SprintAction_MetaData) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UClass_AAurenCharacter_Statics::NewProp_PulseAction = { "PulseAction", nullptr, (EPropertyFlags)0x0114000000000015, UECodeGen_Private::EPropertyGenFlags::Object | UECodeGen_Private::EPropertyGenFlags::ObjectPtr, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(AAurenCharacter, PulseAction), Z_Construct_UClass_UInputAction_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_PulseAction_MetaData), NewProp_PulseAction_MetaData) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UClass_AAurenCharacter_Statics::NewProp_BeamAction = { "BeamAction", nullptr, (EPropertyFlags)0x0114000000000015, UECodeGen_Private::EPropertyGenFlags::Object | UECodeGen_Private::EPropertyGenFlags::ObjectPtr, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(AAurenCharacter, BeamAction), Z_Construct_UClass_UInputAction_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_BeamAction_MetaData), NewProp_BeamAction_MetaData) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UClass_AAurenCharacter_Statics::NewProp_InteractAction = { "InteractAction", nullptr, (EPropertyFlags)0x0114000000000015, UECodeGen_Private::EPropertyGenFlags::Object | UECodeGen_Private::EPropertyGenFlags::ObjectPtr, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(AAurenCharacter, InteractAction), Z_Construct_UClass_UInputAction_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_InteractAction_MetaData), NewProp_InteractAction_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_AAurenCharacter_Statics::NewProp_WalkSpeed = { "WalkSpeed", nullptr, (EPropertyFlags)0x0010000000000015, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(AAurenCharacter, WalkSpeed), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_WalkSpeed_MetaData), NewProp_WalkSpeed_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_AAurenCharacter_Statics::NewProp_SprintSpeed = { "SprintSpeed", nullptr, (EPropertyFlags)0x0010000000000015, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(AAurenCharacter, SprintSpeed), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_SprintSpeed_MetaData), NewProp_SprintSpeed_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_AAurenCharacter_Statics::NewProp_SprintLightThreshold = { "SprintLightThreshold", nullptr, (EPropertyFlags)0x0010000000000015, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(AAurenCharacter, SprintLightThreshold), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_SprintLightThreshold_MetaData), NewProp_SprintLightThreshold_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UClass_AAurenCharacter_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_AAurenCharacter_Statics::NewProp_CameraBoom,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_AAurenCharacter_Statics::NewProp_FollowCamera,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_AAurenCharacter_Statics::NewProp_DawnLight,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_AAurenCharacter_Statics::NewProp_Pulse,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_AAurenCharacter_Statics::NewProp_Beam,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_AAurenCharacter_Statics::NewProp_DefaultMappingContext,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_AAurenCharacter_Statics::NewProp_MoveAction,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_AAurenCharacter_Statics::NewProp_LookAction,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_AAurenCharacter_Statics::NewProp_JumpAction,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_AAurenCharacter_Statics::NewProp_SprintAction,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_AAurenCharacter_Statics::NewProp_PulseAction,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_AAurenCharacter_Statics::NewProp_BeamAction,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_AAurenCharacter_Statics::NewProp_InteractAction,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_AAurenCharacter_Statics::NewProp_WalkSpeed,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_AAurenCharacter_Statics::NewProp_SprintSpeed,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_AAurenCharacter_Statics::NewProp_SprintLightThreshold,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_AAurenCharacter_Statics::PropPointers) < 2048);
// ********** End Class AAurenCharacter Property Definitions ***************************************
UObject* (*const Z_Construct_UClass_AAurenCharacter_Statics::DependentSingletons[])() = {
	(UObject* (*)())Z_Construct_UClass_ADBDCharacterBase,
	(UObject* (*)())Z_Construct_UPackage__Script_DawnBeyondDeath,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_AAurenCharacter_Statics::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams Z_Construct_UClass_AAurenCharacter_Statics::ClassParams = {
	&AAurenCharacter::StaticClass,
	"Game",
	&StaticCppClassTypeInfo,
	DependentSingletons,
	nullptr,
	Z_Construct_UClass_AAurenCharacter_Statics::PropPointers,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	0,
	UE_ARRAY_COUNT(Z_Construct_UClass_AAurenCharacter_Statics::PropPointers),
	0,
	0x009000A4u,
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UClass_AAurenCharacter_Statics::Class_MetaDataParams), Z_Construct_UClass_AAurenCharacter_Statics::Class_MetaDataParams)
};
void AAurenCharacter::StaticRegisterNativesAAurenCharacter()
{
}
UClass* Z_Construct_UClass_AAurenCharacter()
{
	if (!Z_Registration_Info_UClass_AAurenCharacter.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_AAurenCharacter.OuterSingleton, Z_Construct_UClass_AAurenCharacter_Statics::ClassParams);
	}
	return Z_Registration_Info_UClass_AAurenCharacter.OuterSingleton;
}
DEFINE_VTABLE_PTR_HELPER_CTOR_NS(, AAurenCharacter);
AAurenCharacter::~AAurenCharacter() {}
// ********** End Class AAurenCharacter ************************************************************

// ********** Begin Registration *******************************************************************
struct Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_AurenCharacter_h__Script_DawnBeyondDeath_Statics
{
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_AAurenCharacter, AAurenCharacter::StaticClass, TEXT("AAurenCharacter"), &Z_Registration_Info_UClass_AAurenCharacter, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(AAurenCharacter), 2663313659U) },
	};
}; // Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_AurenCharacter_h__Script_DawnBeyondDeath_Statics 
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_AurenCharacter_h__Script_DawnBeyondDeath_2218180215{
	TEXT("/Script/DawnBeyondDeath"),
	Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_AurenCharacter_h__Script_DawnBeyondDeath_Statics::ClassInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_AurenCharacter_h__Script_DawnBeyondDeath_Statics::ClassInfo),
	nullptr, 0,
	nullptr, 0,
};
// ********** End Registration *********************************************************************

PRAGMA_ENABLE_DEPRECATION_WARNINGS
