// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "LurkerCharacter.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
static_assert(!UE_WITH_CONSTINIT_UOBJECT, "This generated code can only be compiled with !UE_WITH_CONSTINIT_OBJECT");
void EmptyLinkFunctionForGeneratedCodeLurkerCharacter() {}

// ********** Begin Cross Module References ********************************************************
DAWNBEYONDDEATH_API UClass* Z_Construct_UClass_AEnemyCharacterBase();
DAWNBEYONDDEATH_API UClass* Z_Construct_UClass_ALurkerCharacter();
DAWNBEYONDDEATH_API UClass* Z_Construct_UClass_ALurkerCharacter_NoRegister();
UPackage* Z_Construct_UPackage__Script_DawnBeyondDeath();
// ********** End Cross Module References **********************************************************

// ********** Begin Class ALurkerCharacter *********************************************************
FClassRegistrationInfo Z_Registration_Info_UClass_ALurkerCharacter;
UClass* ALurkerCharacter::GetPrivateStaticClass()
{
	using TClass = ALurkerCharacter;
	if (!Z_Registration_Info_UClass_ALurkerCharacter.InnerSingleton)
	{
		GetPrivateStaticClassBody(
			TClass::StaticPackage(),
			TEXT("LurkerCharacter"),
			Z_Registration_Info_UClass_ALurkerCharacter.InnerSingleton,
			StaticRegisterNativesALurkerCharacter,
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
	return Z_Registration_Info_UClass_ALurkerCharacter.InnerSingleton;
}
UClass* Z_Construct_UClass_ALurkerCharacter_NoRegister()
{
	return ALurkerCharacter::GetPrivateStaticClass();
}
struct Z_Construct_UClass_ALurkerCharacter_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Class_MetaDataParams[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * ALurkerCharacter\n * Fully consumed. Nothing of the Angel remains.\n * Fast, low health. Driven entirely by proximity to Auren's light.\n *\n * Behavior (GDD \xc2\xa7""9.2):\n *   - Repelled when Auren's Light is above LightFleeThreshold\n *   - Maintains a standoff distance at the edge of the light radius\n *   - Attacks (lunge) when Light drops below threshold\n *   - Patrols loosely when Auren is undetected\n */" },
#endif
		{ "HideCategories", "Navigation" },
		{ "IncludePath", "Characters/LurkerCharacter.h" },
		{ "ModuleRelativePath", "Characters/LurkerCharacter.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "ALurkerCharacter\nFully consumed. Nothing of the Angel remains.\nFast, low health. Driven entirely by proximity to Auren's light.\n\nBehavior (GDD \xc2\xa7""9.2):\n  - Repelled when Auren's Light is above LightFleeThreshold\n  - Maintains a standoff distance at the edge of the light radius\n  - Attacks (lunge) when Light drops below threshold\n  - Patrols loosely when Auren is undetected" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_StandoffDistance_MetaData[] = {
		{ "Category", "Dawn|Lurker" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Distance Lurker tries to hold from player while in standoff */" },
#endif
		{ "ModuleRelativePath", "Characters/LurkerCharacter.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Distance Lurker tries to hold from player while in standoff" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_LungeDistance_MetaData[] = {
		{ "Category", "Dawn|Lurker" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Distance at which a lunge is triggered */" },
#endif
		{ "ModuleRelativePath", "Characters/LurkerCharacter.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Distance at which a lunge is triggered" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_LungeImpulse_MetaData[] = {
		{ "Category", "Dawn|Lurker" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Impulse applied to Lurker during a lunge */" },
#endif
		{ "ModuleRelativePath", "Characters/LurkerCharacter.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Impulse applied to Lurker during a lunge" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_LungeCooldown_MetaData[] = {
		{ "Category", "Dawn|Lurker" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** How long before another lunge can occur */" },
#endif
		{ "ModuleRelativePath", "Characters/LurkerCharacter.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "How long before another lunge can occur" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_PatrolRadius_MetaData[] = {
		{ "Category", "Dawn|Lurker" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** How far the Lurker wanders while patrolling */" },
#endif
		{ "ModuleRelativePath", "Characters/LurkerCharacter.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "How far the Lurker wanders while patrolling" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bIsLunging_MetaData[] = {
		{ "Category", "Dawn|Lurker" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** True during an active lunge \xe2\x80\x94 read by ABP_Lurker to trigger attack animation */" },
#endif
		{ "ModuleRelativePath", "Characters/LurkerCharacter.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "True during an active lunge \xe2\x80\x94 read by ABP_Lurker to trigger attack animation" },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Class ALurkerCharacter constinit property declarations *************************
	static const UECodeGen_Private::FFloatPropertyParams NewProp_StandoffDistance;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_LungeDistance;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_LungeImpulse;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_LungeCooldown;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_PatrolRadius;
	static void NewProp_bIsLunging_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bIsLunging;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Class ALurkerCharacter constinit property declarations ***************************
	static UObject* (*const DependentSingletons[])();
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<ALurkerCharacter>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
}; // struct Z_Construct_UClass_ALurkerCharacter_Statics

// ********** Begin Class ALurkerCharacter Property Definitions ************************************
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_ALurkerCharacter_Statics::NewProp_StandoffDistance = { "StandoffDistance", nullptr, (EPropertyFlags)0x0010000000000015, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ALurkerCharacter, StandoffDistance), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_StandoffDistance_MetaData), NewProp_StandoffDistance_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_ALurkerCharacter_Statics::NewProp_LungeDistance = { "LungeDistance", nullptr, (EPropertyFlags)0x0010000000000015, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ALurkerCharacter, LungeDistance), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_LungeDistance_MetaData), NewProp_LungeDistance_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_ALurkerCharacter_Statics::NewProp_LungeImpulse = { "LungeImpulse", nullptr, (EPropertyFlags)0x0010000000000015, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ALurkerCharacter, LungeImpulse), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_LungeImpulse_MetaData), NewProp_LungeImpulse_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_ALurkerCharacter_Statics::NewProp_LungeCooldown = { "LungeCooldown", nullptr, (EPropertyFlags)0x0010000000000015, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ALurkerCharacter, LungeCooldown), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_LungeCooldown_MetaData), NewProp_LungeCooldown_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_ALurkerCharacter_Statics::NewProp_PatrolRadius = { "PatrolRadius", nullptr, (EPropertyFlags)0x0010000000000015, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ALurkerCharacter, PatrolRadius), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_PatrolRadius_MetaData), NewProp_PatrolRadius_MetaData) };
void Z_Construct_UClass_ALurkerCharacter_Statics::NewProp_bIsLunging_SetBit(void* Obj)
{
	((ALurkerCharacter*)Obj)->bIsLunging = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UClass_ALurkerCharacter_Statics::NewProp_bIsLunging = { "bIsLunging", nullptr, (EPropertyFlags)0x0010000000020015, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(ALurkerCharacter), &Z_Construct_UClass_ALurkerCharacter_Statics::NewProp_bIsLunging_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bIsLunging_MetaData), NewProp_bIsLunging_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UClass_ALurkerCharacter_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ALurkerCharacter_Statics::NewProp_StandoffDistance,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ALurkerCharacter_Statics::NewProp_LungeDistance,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ALurkerCharacter_Statics::NewProp_LungeImpulse,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ALurkerCharacter_Statics::NewProp_LungeCooldown,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ALurkerCharacter_Statics::NewProp_PatrolRadius,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ALurkerCharacter_Statics::NewProp_bIsLunging,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_ALurkerCharacter_Statics::PropPointers) < 2048);
// ********** End Class ALurkerCharacter Property Definitions **************************************
UObject* (*const Z_Construct_UClass_ALurkerCharacter_Statics::DependentSingletons[])() = {
	(UObject* (*)())Z_Construct_UClass_AEnemyCharacterBase,
	(UObject* (*)())Z_Construct_UPackage__Script_DawnBeyondDeath,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_ALurkerCharacter_Statics::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams Z_Construct_UClass_ALurkerCharacter_Statics::ClassParams = {
	&ALurkerCharacter::StaticClass,
	"Game",
	&StaticCppClassTypeInfo,
	DependentSingletons,
	nullptr,
	Z_Construct_UClass_ALurkerCharacter_Statics::PropPointers,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	0,
	UE_ARRAY_COUNT(Z_Construct_UClass_ALurkerCharacter_Statics::PropPointers),
	0,
	0x009000A4u,
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UClass_ALurkerCharacter_Statics::Class_MetaDataParams), Z_Construct_UClass_ALurkerCharacter_Statics::Class_MetaDataParams)
};
void ALurkerCharacter::StaticRegisterNativesALurkerCharacter()
{
}
UClass* Z_Construct_UClass_ALurkerCharacter()
{
	if (!Z_Registration_Info_UClass_ALurkerCharacter.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_ALurkerCharacter.OuterSingleton, Z_Construct_UClass_ALurkerCharacter_Statics::ClassParams);
	}
	return Z_Registration_Info_UClass_ALurkerCharacter.OuterSingleton;
}
DEFINE_VTABLE_PTR_HELPER_CTOR_NS(, ALurkerCharacter);
ALurkerCharacter::~ALurkerCharacter() {}
// ********** End Class ALurkerCharacter ***********************************************************

// ********** Begin Registration *******************************************************************
struct Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_LurkerCharacter_h__Script_DawnBeyondDeath_Statics
{
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_ALurkerCharacter, ALurkerCharacter::StaticClass, TEXT("ALurkerCharacter"), &Z_Registration_Info_UClass_ALurkerCharacter, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(ALurkerCharacter), 2821203443U) },
	};
}; // Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_LurkerCharacter_h__Script_DawnBeyondDeath_Statics 
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_LurkerCharacter_h__Script_DawnBeyondDeath_2357536887{
	TEXT("/Script/DawnBeyondDeath"),
	Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_LurkerCharacter_h__Script_DawnBeyondDeath_Statics::ClassInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_LurkerCharacter_h__Script_DawnBeyondDeath_Statics::ClassInfo),
	nullptr, 0,
	nullptr, 0,
};
// ********** End Registration *********************************************************************

PRAGMA_ENABLE_DEPRECATION_WARNINGS
