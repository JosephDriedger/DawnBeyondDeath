// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "EnemyCharacterBase.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
static_assert(!UE_WITH_CONSTINIT_UOBJECT, "This generated code can only be compiled with !UE_WITH_CONSTINIT_OBJECT");
void EmptyLinkFunctionForGeneratedCodeEnemyCharacterBase() {}

// ********** Begin Cross Module References ********************************************************
DAWNBEYONDDEATH_API UClass* Z_Construct_UClass_ADBDCharacterBase();
DAWNBEYONDDEATH_API UClass* Z_Construct_UClass_AEnemyCharacterBase();
DAWNBEYONDDEATH_API UClass* Z_Construct_UClass_AEnemyCharacterBase_NoRegister();
UPackage* Z_Construct_UPackage__Script_DawnBeyondDeath();
// ********** End Cross Module References **********************************************************

// ********** Begin Class AEnemyCharacterBase Function OnStartFleeing ******************************
static FName NAME_AEnemyCharacterBase_OnStartFleeing = FName(TEXT("OnStartFleeing"));
void AEnemyCharacterBase::OnStartFleeing()
{
	UFunction* Func = FindFunctionChecked(NAME_AEnemyCharacterBase_OnStartFleeing);
	if (!Func->GetOwnerClass()->HasAnyClassFlags(CLASS_Native))
	{
	ProcessEvent(Func,NULL);
	}
	else
	{
		OnStartFleeing_Implementation();
	}
}
struct Z_Construct_UFunction_AEnemyCharacterBase_OnStartFleeing_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Dawn|Enemy" },
		{ "ModuleRelativePath", "Characters/EnemyCharacterBase.h" },
	};
#endif // WITH_METADATA

// ********** Begin Function OnStartFleeing constinit property declarations ************************
// ********** End Function OnStartFleeing constinit property declarations **************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_AEnemyCharacterBase_OnStartFleeing_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_AEnemyCharacterBase, nullptr, "OnStartFleeing", 	nullptr, 
	0, 
0,
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x08080C00, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_AEnemyCharacterBase_OnStartFleeing_Statics::Function_MetaDataParams), Z_Construct_UFunction_AEnemyCharacterBase_OnStartFleeing_Statics::Function_MetaDataParams)},  };
UFunction* Z_Construct_UFunction_AEnemyCharacterBase_OnStartFleeing()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_AEnemyCharacterBase_OnStartFleeing_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(AEnemyCharacterBase::execOnStartFleeing)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->OnStartFleeing_Implementation();
	P_NATIVE_END;
}
// ********** End Class AEnemyCharacterBase Function OnStartFleeing ********************************

// ********** Begin Class AEnemyCharacterBase Function OnStopFleeing *******************************
static FName NAME_AEnemyCharacterBase_OnStopFleeing = FName(TEXT("OnStopFleeing"));
void AEnemyCharacterBase::OnStopFleeing()
{
	UFunction* Func = FindFunctionChecked(NAME_AEnemyCharacterBase_OnStopFleeing);
	if (!Func->GetOwnerClass()->HasAnyClassFlags(CLASS_Native))
	{
	ProcessEvent(Func,NULL);
	}
	else
	{
		OnStopFleeing_Implementation();
	}
}
struct Z_Construct_UFunction_AEnemyCharacterBase_OnStopFleeing_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Dawn|Enemy" },
		{ "ModuleRelativePath", "Characters/EnemyCharacterBase.h" },
	};
#endif // WITH_METADATA

// ********** Begin Function OnStopFleeing constinit property declarations *************************
// ********** End Function OnStopFleeing constinit property declarations ***************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_AEnemyCharacterBase_OnStopFleeing_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_AEnemyCharacterBase, nullptr, "OnStopFleeing", 	nullptr, 
	0, 
0,
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x08080C00, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_AEnemyCharacterBase_OnStopFleeing_Statics::Function_MetaDataParams), Z_Construct_UFunction_AEnemyCharacterBase_OnStopFleeing_Statics::Function_MetaDataParams)},  };
UFunction* Z_Construct_UFunction_AEnemyCharacterBase_OnStopFleeing()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_AEnemyCharacterBase_OnStopFleeing_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(AEnemyCharacterBase::execOnStopFleeing)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->OnStopFleeing_Implementation();
	P_NATIVE_END;
}
// ********** End Class AEnemyCharacterBase Function OnStopFleeing *********************************

// ********** Begin Class AEnemyCharacterBase Function ReactToLight ********************************
struct Z_Construct_UFunction_AEnemyCharacterBase_ReactToLight_Statics
{
	struct EnemyCharacterBase_eventReactToLight_Parms
	{
		float LightLevel;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Dawn|Enemy" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Called by DawnLightComponent when light enters/leaves this enemy's range */" },
#endif
		{ "ModuleRelativePath", "Characters/EnemyCharacterBase.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Called by DawnLightComponent when light enters/leaves this enemy's range" },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Function ReactToLight constinit property declarations **************************
	static const UECodeGen_Private::FFloatPropertyParams NewProp_LightLevel;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function ReactToLight constinit property declarations ****************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function ReactToLight Property Definitions *************************************
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_AEnemyCharacterBase_ReactToLight_Statics::NewProp_LightLevel = { "LightLevel", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(EnemyCharacterBase_eventReactToLight_Parms, LightLevel), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_AEnemyCharacterBase_ReactToLight_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_AEnemyCharacterBase_ReactToLight_Statics::NewProp_LightLevel,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_AEnemyCharacterBase_ReactToLight_Statics::PropPointers) < 2048);
// ********** End Function ReactToLight Property Definitions ***************************************
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_AEnemyCharacterBase_ReactToLight_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_AEnemyCharacterBase, nullptr, "ReactToLight", 	Z_Construct_UFunction_AEnemyCharacterBase_ReactToLight_Statics::PropPointers, 
	UE_ARRAY_COUNT(Z_Construct_UFunction_AEnemyCharacterBase_ReactToLight_Statics::PropPointers), 
sizeof(Z_Construct_UFunction_AEnemyCharacterBase_ReactToLight_Statics::EnemyCharacterBase_eventReactToLight_Parms),
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_AEnemyCharacterBase_ReactToLight_Statics::Function_MetaDataParams), Z_Construct_UFunction_AEnemyCharacterBase_ReactToLight_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_AEnemyCharacterBase_ReactToLight_Statics::EnemyCharacterBase_eventReactToLight_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_AEnemyCharacterBase_ReactToLight()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_AEnemyCharacterBase_ReactToLight_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(AEnemyCharacterBase::execReactToLight)
{
	P_GET_PROPERTY(FFloatProperty,Z_Param_LightLevel);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->ReactToLight(Z_Param_LightLevel);
	P_NATIVE_END;
}
// ********** End Class AEnemyCharacterBase Function ReactToLight **********************************

// ********** Begin Class AEnemyCharacterBase ******************************************************
FClassRegistrationInfo Z_Registration_Info_UClass_AEnemyCharacterBase;
UClass* AEnemyCharacterBase::GetPrivateStaticClass()
{
	using TClass = AEnemyCharacterBase;
	if (!Z_Registration_Info_UClass_AEnemyCharacterBase.InnerSingleton)
	{
		GetPrivateStaticClassBody(
			TClass::StaticPackage(),
			TEXT("EnemyCharacterBase"),
			Z_Registration_Info_UClass_AEnemyCharacterBase.InnerSingleton,
			StaticRegisterNativesAEnemyCharacterBase,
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
	return Z_Registration_Info_UClass_AEnemyCharacterBase.InnerSingleton;
}
UClass* Z_Construct_UClass_AEnemyCharacterBase_NoRegister()
{
	return AEnemyCharacterBase::GetPrivateStaticClass();
}
struct Z_Construct_UClass_AEnemyCharacterBase_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Class_MetaDataParams[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * AEnemyCharacterBase\n * Base class for all corrupted enemies.\n * Enemies flee from or are repelled by Auren's divine light.\n * Aggression scales with Repentance level.\n */" },
#endif
		{ "HideCategories", "Navigation" },
		{ "IncludePath", "Characters/EnemyCharacterBase.h" },
		{ "ModuleRelativePath", "Characters/EnemyCharacterBase.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "AEnemyCharacterBase\nBase class for all corrupted enemies.\nEnemies flee from or are repelled by Auren's divine light.\nAggression scales with Repentance level." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_AttackDamage_MetaData[] = {
		{ "Category", "Dawn|Enemy" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** How much damage this enemy deals per hit */" },
#endif
		{ "ModuleRelativePath", "Characters/EnemyCharacterBase.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "How much damage this enemy deals per hit" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_DetectionRadius_MetaData[] = {
		{ "Category", "Dawn|Enemy" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Radius at which this enemy detects the player */" },
#endif
		{ "ModuleRelativePath", "Characters/EnemyCharacterBase.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Radius at which this enemy detects the player" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_LightFleeThreshold_MetaData[] = {
		{ "Category", "Dawn|Enemy" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Light level at which this enemy flees instead of attacks */" },
#endif
		{ "ModuleRelativePath", "Characters/EnemyCharacterBase.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Light level at which this enemy flees instead of attacks" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_GraceOnDefeat_MetaData[] = {
		{ "Category", "Dawn|Enemy" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** How much Grace the player gains for defeating this enemy */" },
#endif
		{ "ModuleRelativePath", "Characters/EnemyCharacterBase.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "How much Grace the player gains for defeating this enemy" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bIsFleeing_MetaData[] = {
		{ "Category", "Dawn|Enemy" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Whether this enemy is currently fleeing from light */" },
#endif
		{ "ModuleRelativePath", "Characters/EnemyCharacterBase.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Whether this enemy is currently fleeing from light" },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Class AEnemyCharacterBase constinit property declarations **********************
	static const UECodeGen_Private::FFloatPropertyParams NewProp_AttackDamage;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_DetectionRadius;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_LightFleeThreshold;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_GraceOnDefeat;
	static void NewProp_bIsFleeing_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bIsFleeing;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Class AEnemyCharacterBase constinit property declarations ************************
	static constexpr UE::CodeGen::FClassNativeFunction Funcs[] = {
		{ .NameUTF8 = UTF8TEXT("OnStartFleeing"), .Pointer = &AEnemyCharacterBase::execOnStartFleeing },
		{ .NameUTF8 = UTF8TEXT("OnStopFleeing"), .Pointer = &AEnemyCharacterBase::execOnStopFleeing },
		{ .NameUTF8 = UTF8TEXT("ReactToLight"), .Pointer = &AEnemyCharacterBase::execReactToLight },
	};
	static UObject* (*const DependentSingletons[])();
	static constexpr FClassFunctionLinkInfo FuncInfo[] = {
		{ &Z_Construct_UFunction_AEnemyCharacterBase_OnStartFleeing, "OnStartFleeing" }, // 622959129
		{ &Z_Construct_UFunction_AEnemyCharacterBase_OnStopFleeing, "OnStopFleeing" }, // 1574073540
		{ &Z_Construct_UFunction_AEnemyCharacterBase_ReactToLight, "ReactToLight" }, // 3929741231
	};
	static_assert(UE_ARRAY_COUNT(FuncInfo) < 2048);
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<AEnemyCharacterBase>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
}; // struct Z_Construct_UClass_AEnemyCharacterBase_Statics

// ********** Begin Class AEnemyCharacterBase Property Definitions *********************************
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_AEnemyCharacterBase_Statics::NewProp_AttackDamage = { "AttackDamage", nullptr, (EPropertyFlags)0x0010000000000015, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(AEnemyCharacterBase, AttackDamage), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_AttackDamage_MetaData), NewProp_AttackDamage_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_AEnemyCharacterBase_Statics::NewProp_DetectionRadius = { "DetectionRadius", nullptr, (EPropertyFlags)0x0010000000000015, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(AEnemyCharacterBase, DetectionRadius), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_DetectionRadius_MetaData), NewProp_DetectionRadius_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_AEnemyCharacterBase_Statics::NewProp_LightFleeThreshold = { "LightFleeThreshold", nullptr, (EPropertyFlags)0x0010000000000015, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(AEnemyCharacterBase, LightFleeThreshold), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_LightFleeThreshold_MetaData), NewProp_LightFleeThreshold_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_AEnemyCharacterBase_Statics::NewProp_GraceOnDefeat = { "GraceOnDefeat", nullptr, (EPropertyFlags)0x0010000000000015, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(AEnemyCharacterBase, GraceOnDefeat), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_GraceOnDefeat_MetaData), NewProp_GraceOnDefeat_MetaData) };
void Z_Construct_UClass_AEnemyCharacterBase_Statics::NewProp_bIsFleeing_SetBit(void* Obj)
{
	((AEnemyCharacterBase*)Obj)->bIsFleeing = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UClass_AEnemyCharacterBase_Statics::NewProp_bIsFleeing = { "bIsFleeing", nullptr, (EPropertyFlags)0x0010000000020015, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(AEnemyCharacterBase), &Z_Construct_UClass_AEnemyCharacterBase_Statics::NewProp_bIsFleeing_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bIsFleeing_MetaData), NewProp_bIsFleeing_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UClass_AEnemyCharacterBase_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_AEnemyCharacterBase_Statics::NewProp_AttackDamage,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_AEnemyCharacterBase_Statics::NewProp_DetectionRadius,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_AEnemyCharacterBase_Statics::NewProp_LightFleeThreshold,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_AEnemyCharacterBase_Statics::NewProp_GraceOnDefeat,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_AEnemyCharacterBase_Statics::NewProp_bIsFleeing,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_AEnemyCharacterBase_Statics::PropPointers) < 2048);
// ********** End Class AEnemyCharacterBase Property Definitions ***********************************
UObject* (*const Z_Construct_UClass_AEnemyCharacterBase_Statics::DependentSingletons[])() = {
	(UObject* (*)())Z_Construct_UClass_ADBDCharacterBase,
	(UObject* (*)())Z_Construct_UPackage__Script_DawnBeyondDeath,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_AEnemyCharacterBase_Statics::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams Z_Construct_UClass_AEnemyCharacterBase_Statics::ClassParams = {
	&AEnemyCharacterBase::StaticClass,
	"Game",
	&StaticCppClassTypeInfo,
	DependentSingletons,
	FuncInfo,
	Z_Construct_UClass_AEnemyCharacterBase_Statics::PropPointers,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	UE_ARRAY_COUNT(FuncInfo),
	UE_ARRAY_COUNT(Z_Construct_UClass_AEnemyCharacterBase_Statics::PropPointers),
	0,
	0x009000A5u,
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UClass_AEnemyCharacterBase_Statics::Class_MetaDataParams), Z_Construct_UClass_AEnemyCharacterBase_Statics::Class_MetaDataParams)
};
void AEnemyCharacterBase::StaticRegisterNativesAEnemyCharacterBase()
{
	UClass* Class = AEnemyCharacterBase::StaticClass();
	FNativeFunctionRegistrar::RegisterFunctions(Class, MakeConstArrayView(Z_Construct_UClass_AEnemyCharacterBase_Statics::Funcs));
}
UClass* Z_Construct_UClass_AEnemyCharacterBase()
{
	if (!Z_Registration_Info_UClass_AEnemyCharacterBase.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_AEnemyCharacterBase.OuterSingleton, Z_Construct_UClass_AEnemyCharacterBase_Statics::ClassParams);
	}
	return Z_Registration_Info_UClass_AEnemyCharacterBase.OuterSingleton;
}
DEFINE_VTABLE_PTR_HELPER_CTOR_NS(, AEnemyCharacterBase);
AEnemyCharacterBase::~AEnemyCharacterBase() {}
// ********** End Class AEnemyCharacterBase ********************************************************

// ********** Begin Registration *******************************************************************
struct Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_EnemyCharacterBase_h__Script_DawnBeyondDeath_Statics
{
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_AEnemyCharacterBase, AEnemyCharacterBase::StaticClass, TEXT("AEnemyCharacterBase"), &Z_Registration_Info_UClass_AEnemyCharacterBase, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(AEnemyCharacterBase), 1267530192U) },
	};
}; // Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_EnemyCharacterBase_h__Script_DawnBeyondDeath_Statics 
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_EnemyCharacterBase_h__Script_DawnBeyondDeath_2673856687{
	TEXT("/Script/DawnBeyondDeath"),
	Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_EnemyCharacterBase_h__Script_DawnBeyondDeath_Statics::ClassInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_EnemyCharacterBase_h__Script_DawnBeyondDeath_Statics::ClassInfo),
	nullptr, 0,
	nullptr, 0,
};
// ********** End Registration *********************************************************************

PRAGMA_ENABLE_DEPRECATION_WARNINGS
