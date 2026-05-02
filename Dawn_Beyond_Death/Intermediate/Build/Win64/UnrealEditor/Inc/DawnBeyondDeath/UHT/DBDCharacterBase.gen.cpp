// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "DBDCharacterBase.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
static_assert(!UE_WITH_CONSTINIT_UOBJECT, "This generated code can only be compiled with !UE_WITH_CONSTINIT_OBJECT");
void EmptyLinkFunctionForGeneratedCodeDBDCharacterBase() {}

// ********** Begin Cross Module References ********************************************************
DAWNBEYONDDEATH_API UClass* Z_Construct_UClass_ADBDCharacterBase();
DAWNBEYONDDEATH_API UClass* Z_Construct_UClass_ADBDCharacterBase_NoRegister();
DAWNBEYONDDEATH_API UClass* Z_Construct_UClass_UDeathSystemComponent_NoRegister();
DAWNBEYONDDEATH_API UClass* Z_Construct_UClass_UEchoComponent_NoRegister();
DAWNBEYONDDEATH_API UClass* Z_Construct_UClass_UGraceComponent_NoRegister();
DAWNBEYONDDEATH_API UClass* Z_Construct_UClass_URepentanceComponent_NoRegister();
ENGINE_API UClass* Z_Construct_UClass_AActor_NoRegister();
ENGINE_API UClass* Z_Construct_UClass_ACharacter();
UPackage* Z_Construct_UPackage__Script_DawnBeyondDeath();
// ********** End Cross Module References **********************************************************

// ********** Begin Class ADBDCharacterBase Function ApplyDamage ***********************************
struct Z_Construct_UFunction_ADBDCharacterBase_ApplyDamage_Statics
{
	struct DBDCharacterBase_eventApplyDamage_Parms
	{
		float Amount;
		AActor* DamageCauser;
		FString DamageCause;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Dawn|Health" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// \xe2\x94\x80\xe2\x94\x80 Damage \xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\n" },
#endif
		{ "ModuleRelativePath", "Characters/DBDCharacterBase.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "\xe2\x94\x80\xe2\x94\x80 Damage \xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_DamageCause_MetaData[] = {
		{ "NativeConst", "" },
	};
#endif // WITH_METADATA

// ********** Begin Function ApplyDamage constinit property declarations ***************************
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Amount;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_DamageCauser;
	static const UECodeGen_Private::FStrPropertyParams NewProp_DamageCause;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function ApplyDamage constinit property declarations *****************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function ApplyDamage Property Definitions **************************************
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_ADBDCharacterBase_ApplyDamage_Statics::NewProp_Amount = { "Amount", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(DBDCharacterBase_eventApplyDamage_Parms, Amount), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_ADBDCharacterBase_ApplyDamage_Statics::NewProp_DamageCauser = { "DamageCauser", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(DBDCharacterBase_eventApplyDamage_Parms, DamageCauser), Z_Construct_UClass_AActor_NoRegister, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FStrPropertyParams Z_Construct_UFunction_ADBDCharacterBase_ApplyDamage_Statics::NewProp_DamageCause = { "DamageCause", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Str, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(DBDCharacterBase_eventApplyDamage_Parms, DamageCause), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_DamageCause_MetaData), NewProp_DamageCause_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_ADBDCharacterBase_ApplyDamage_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_ADBDCharacterBase_ApplyDamage_Statics::NewProp_Amount,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_ADBDCharacterBase_ApplyDamage_Statics::NewProp_DamageCauser,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_ADBDCharacterBase_ApplyDamage_Statics::NewProp_DamageCause,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_ADBDCharacterBase_ApplyDamage_Statics::PropPointers) < 2048);
// ********** End Function ApplyDamage Property Definitions ****************************************
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_ADBDCharacterBase_ApplyDamage_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_ADBDCharacterBase, nullptr, "ApplyDamage", 	Z_Construct_UFunction_ADBDCharacterBase_ApplyDamage_Statics::PropPointers, 
	UE_ARRAY_COUNT(Z_Construct_UFunction_ADBDCharacterBase_ApplyDamage_Statics::PropPointers), 
sizeof(Z_Construct_UFunction_ADBDCharacterBase_ApplyDamage_Statics::DBDCharacterBase_eventApplyDamage_Parms),
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020400, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_ADBDCharacterBase_ApplyDamage_Statics::Function_MetaDataParams), Z_Construct_UFunction_ADBDCharacterBase_ApplyDamage_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_ADBDCharacterBase_ApplyDamage_Statics::DBDCharacterBase_eventApplyDamage_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_ADBDCharacterBase_ApplyDamage()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_ADBDCharacterBase_ApplyDamage_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(ADBDCharacterBase::execApplyDamage)
{
	P_GET_PROPERTY(FFloatProperty,Z_Param_Amount);
	P_GET_OBJECT(AActor,Z_Param_DamageCauser);
	P_GET_PROPERTY(FStrProperty,Z_Param_DamageCause);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->ApplyDamage(Z_Param_Amount,Z_Param_DamageCauser,Z_Param_DamageCause);
	P_NATIVE_END;
}
// ********** End Class ADBDCharacterBase Function ApplyDamage *************************************

// ********** Begin Class ADBDCharacterBase Function GetDeathSystem ********************************
struct Z_Construct_UFunction_ADBDCharacterBase_GetDeathSystem_Statics
{
	struct DBDCharacterBase_eventGetDeathSystem_Parms
	{
		UDeathSystemComponent* ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Dawn|Components" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// \xe2\x94\x80\xe2\x94\x80 Component Accessors \xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\n" },
#endif
		{ "ModuleRelativePath", "Characters/DBDCharacterBase.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "\xe2\x94\x80\xe2\x94\x80 Component Accessors \xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_ReturnValue_MetaData[] = {
		{ "EditInline", "true" },
	};
#endif // WITH_METADATA

// ********** Begin Function GetDeathSystem constinit property declarations ************************
	static const UECodeGen_Private::FObjectPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function GetDeathSystem constinit property declarations **************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function GetDeathSystem Property Definitions ***********************************
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_ADBDCharacterBase_GetDeathSystem_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000080588, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(DBDCharacterBase_eventGetDeathSystem_Parms, ReturnValue), Z_Construct_UClass_UDeathSystemComponent_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_ReturnValue_MetaData), NewProp_ReturnValue_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_ADBDCharacterBase_GetDeathSystem_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_ADBDCharacterBase_GetDeathSystem_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_ADBDCharacterBase_GetDeathSystem_Statics::PropPointers) < 2048);
// ********** End Function GetDeathSystem Property Definitions *************************************
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_ADBDCharacterBase_GetDeathSystem_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_ADBDCharacterBase, nullptr, "GetDeathSystem", 	Z_Construct_UFunction_ADBDCharacterBase_GetDeathSystem_Statics::PropPointers, 
	UE_ARRAY_COUNT(Z_Construct_UFunction_ADBDCharacterBase_GetDeathSystem_Statics::PropPointers), 
sizeof(Z_Construct_UFunction_ADBDCharacterBase_GetDeathSystem_Statics::DBDCharacterBase_eventGetDeathSystem_Parms),
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x54020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_ADBDCharacterBase_GetDeathSystem_Statics::Function_MetaDataParams), Z_Construct_UFunction_ADBDCharacterBase_GetDeathSystem_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_ADBDCharacterBase_GetDeathSystem_Statics::DBDCharacterBase_eventGetDeathSystem_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_ADBDCharacterBase_GetDeathSystem()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_ADBDCharacterBase_GetDeathSystem_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(ADBDCharacterBase::execGetDeathSystem)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	*(UDeathSystemComponent**)Z_Param__Result=P_THIS->GetDeathSystem();
	P_NATIVE_END;
}
// ********** End Class ADBDCharacterBase Function GetDeathSystem **********************************

// ********** Begin Class ADBDCharacterBase Function GetEchoSystem *********************************
struct Z_Construct_UFunction_ADBDCharacterBase_GetEchoSystem_Statics
{
	struct DBDCharacterBase_eventGetEchoSystem_Parms
	{
		UEchoComponent* ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Dawn|Components" },
		{ "ModuleRelativePath", "Characters/DBDCharacterBase.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_ReturnValue_MetaData[] = {
		{ "EditInline", "true" },
	};
#endif // WITH_METADATA

// ********** Begin Function GetEchoSystem constinit property declarations *************************
	static const UECodeGen_Private::FObjectPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function GetEchoSystem constinit property declarations ***************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function GetEchoSystem Property Definitions ************************************
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_ADBDCharacterBase_GetEchoSystem_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000080588, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(DBDCharacterBase_eventGetEchoSystem_Parms, ReturnValue), Z_Construct_UClass_UEchoComponent_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_ReturnValue_MetaData), NewProp_ReturnValue_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_ADBDCharacterBase_GetEchoSystem_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_ADBDCharacterBase_GetEchoSystem_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_ADBDCharacterBase_GetEchoSystem_Statics::PropPointers) < 2048);
// ********** End Function GetEchoSystem Property Definitions **************************************
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_ADBDCharacterBase_GetEchoSystem_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_ADBDCharacterBase, nullptr, "GetEchoSystem", 	Z_Construct_UFunction_ADBDCharacterBase_GetEchoSystem_Statics::PropPointers, 
	UE_ARRAY_COUNT(Z_Construct_UFunction_ADBDCharacterBase_GetEchoSystem_Statics::PropPointers), 
sizeof(Z_Construct_UFunction_ADBDCharacterBase_GetEchoSystem_Statics::DBDCharacterBase_eventGetEchoSystem_Parms),
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x54020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_ADBDCharacterBase_GetEchoSystem_Statics::Function_MetaDataParams), Z_Construct_UFunction_ADBDCharacterBase_GetEchoSystem_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_ADBDCharacterBase_GetEchoSystem_Statics::DBDCharacterBase_eventGetEchoSystem_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_ADBDCharacterBase_GetEchoSystem()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_ADBDCharacterBase_GetEchoSystem_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(ADBDCharacterBase::execGetEchoSystem)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	*(UEchoComponent**)Z_Param__Result=P_THIS->GetEchoSystem();
	P_NATIVE_END;
}
// ********** End Class ADBDCharacterBase Function GetEchoSystem ***********************************

// ********** Begin Class ADBDCharacterBase Function GetGraceSystem ********************************
struct Z_Construct_UFunction_ADBDCharacterBase_GetGraceSystem_Statics
{
	struct DBDCharacterBase_eventGetGraceSystem_Parms
	{
		UGraceComponent* ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Dawn|Components" },
		{ "ModuleRelativePath", "Characters/DBDCharacterBase.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_ReturnValue_MetaData[] = {
		{ "EditInline", "true" },
	};
#endif // WITH_METADATA

// ********** Begin Function GetGraceSystem constinit property declarations ************************
	static const UECodeGen_Private::FObjectPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function GetGraceSystem constinit property declarations **************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function GetGraceSystem Property Definitions ***********************************
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_ADBDCharacterBase_GetGraceSystem_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000080588, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(DBDCharacterBase_eventGetGraceSystem_Parms, ReturnValue), Z_Construct_UClass_UGraceComponent_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_ReturnValue_MetaData), NewProp_ReturnValue_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_ADBDCharacterBase_GetGraceSystem_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_ADBDCharacterBase_GetGraceSystem_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_ADBDCharacterBase_GetGraceSystem_Statics::PropPointers) < 2048);
// ********** End Function GetGraceSystem Property Definitions *************************************
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_ADBDCharacterBase_GetGraceSystem_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_ADBDCharacterBase, nullptr, "GetGraceSystem", 	Z_Construct_UFunction_ADBDCharacterBase_GetGraceSystem_Statics::PropPointers, 
	UE_ARRAY_COUNT(Z_Construct_UFunction_ADBDCharacterBase_GetGraceSystem_Statics::PropPointers), 
sizeof(Z_Construct_UFunction_ADBDCharacterBase_GetGraceSystem_Statics::DBDCharacterBase_eventGetGraceSystem_Parms),
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x54020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_ADBDCharacterBase_GetGraceSystem_Statics::Function_MetaDataParams), Z_Construct_UFunction_ADBDCharacterBase_GetGraceSystem_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_ADBDCharacterBase_GetGraceSystem_Statics::DBDCharacterBase_eventGetGraceSystem_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_ADBDCharacterBase_GetGraceSystem()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_ADBDCharacterBase_GetGraceSystem_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(ADBDCharacterBase::execGetGraceSystem)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	*(UGraceComponent**)Z_Param__Result=P_THIS->GetGraceSystem();
	P_NATIVE_END;
}
// ********** End Class ADBDCharacterBase Function GetGraceSystem **********************************

// ********** Begin Class ADBDCharacterBase Function GetHealthNormalized ***************************
struct Z_Construct_UFunction_ADBDCharacterBase_GetHealthNormalized_Statics
{
	struct DBDCharacterBase_eventGetHealthNormalized_Parms
	{
		float ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Dawn|Health" },
		{ "ModuleRelativePath", "Characters/DBDCharacterBase.h" },
	};
#endif // WITH_METADATA

// ********** Begin Function GetHealthNormalized constinit property declarations *******************
	static const UECodeGen_Private::FFloatPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function GetHealthNormalized constinit property declarations *********************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function GetHealthNormalized Property Definitions ******************************
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_ADBDCharacterBase_GetHealthNormalized_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(DBDCharacterBase_eventGetHealthNormalized_Parms, ReturnValue), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_ADBDCharacterBase_GetHealthNormalized_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_ADBDCharacterBase_GetHealthNormalized_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_ADBDCharacterBase_GetHealthNormalized_Statics::PropPointers) < 2048);
// ********** End Function GetHealthNormalized Property Definitions ********************************
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_ADBDCharacterBase_GetHealthNormalized_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_ADBDCharacterBase, nullptr, "GetHealthNormalized", 	Z_Construct_UFunction_ADBDCharacterBase_GetHealthNormalized_Statics::PropPointers, 
	UE_ARRAY_COUNT(Z_Construct_UFunction_ADBDCharacterBase_GetHealthNormalized_Statics::PropPointers), 
sizeof(Z_Construct_UFunction_ADBDCharacterBase_GetHealthNormalized_Statics::DBDCharacterBase_eventGetHealthNormalized_Parms),
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x54020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_ADBDCharacterBase_GetHealthNormalized_Statics::Function_MetaDataParams), Z_Construct_UFunction_ADBDCharacterBase_GetHealthNormalized_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_ADBDCharacterBase_GetHealthNormalized_Statics::DBDCharacterBase_eventGetHealthNormalized_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_ADBDCharacterBase_GetHealthNormalized()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_ADBDCharacterBase_GetHealthNormalized_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(ADBDCharacterBase::execGetHealthNormalized)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	*(float*)Z_Param__Result=P_THIS->GetHealthNormalized();
	P_NATIVE_END;
}
// ********** End Class ADBDCharacterBase Function GetHealthNormalized *****************************

// ********** Begin Class ADBDCharacterBase Function GetRepentanceSystem ***************************
struct Z_Construct_UFunction_ADBDCharacterBase_GetRepentanceSystem_Statics
{
	struct DBDCharacterBase_eventGetRepentanceSystem_Parms
	{
		URepentanceComponent* ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Dawn|Components" },
		{ "ModuleRelativePath", "Characters/DBDCharacterBase.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_ReturnValue_MetaData[] = {
		{ "EditInline", "true" },
	};
#endif // WITH_METADATA

// ********** Begin Function GetRepentanceSystem constinit property declarations *******************
	static const UECodeGen_Private::FObjectPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function GetRepentanceSystem constinit property declarations *********************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function GetRepentanceSystem Property Definitions ******************************
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_ADBDCharacterBase_GetRepentanceSystem_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000080588, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(DBDCharacterBase_eventGetRepentanceSystem_Parms, ReturnValue), Z_Construct_UClass_URepentanceComponent_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_ReturnValue_MetaData), NewProp_ReturnValue_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_ADBDCharacterBase_GetRepentanceSystem_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_ADBDCharacterBase_GetRepentanceSystem_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_ADBDCharacterBase_GetRepentanceSystem_Statics::PropPointers) < 2048);
// ********** End Function GetRepentanceSystem Property Definitions ********************************
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_ADBDCharacterBase_GetRepentanceSystem_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_ADBDCharacterBase, nullptr, "GetRepentanceSystem", 	Z_Construct_UFunction_ADBDCharacterBase_GetRepentanceSystem_Statics::PropPointers, 
	UE_ARRAY_COUNT(Z_Construct_UFunction_ADBDCharacterBase_GetRepentanceSystem_Statics::PropPointers), 
sizeof(Z_Construct_UFunction_ADBDCharacterBase_GetRepentanceSystem_Statics::DBDCharacterBase_eventGetRepentanceSystem_Parms),
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x54020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_ADBDCharacterBase_GetRepentanceSystem_Statics::Function_MetaDataParams), Z_Construct_UFunction_ADBDCharacterBase_GetRepentanceSystem_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_ADBDCharacterBase_GetRepentanceSystem_Statics::DBDCharacterBase_eventGetRepentanceSystem_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_ADBDCharacterBase_GetRepentanceSystem()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_ADBDCharacterBase_GetRepentanceSystem_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(ADBDCharacterBase::execGetRepentanceSystem)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	*(URepentanceComponent**)Z_Param__Result=P_THIS->GetRepentanceSystem();
	P_NATIVE_END;
}
// ********** End Class ADBDCharacterBase Function GetRepentanceSystem *****************************

// ********** Begin Class ADBDCharacterBase Function Heal ******************************************
struct Z_Construct_UFunction_ADBDCharacterBase_Heal_Statics
{
	struct DBDCharacterBase_eventHeal_Parms
	{
		float Amount;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Dawn|Health" },
		{ "ModuleRelativePath", "Characters/DBDCharacterBase.h" },
	};
#endif // WITH_METADATA

// ********** Begin Function Heal constinit property declarations **********************************
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Amount;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function Heal constinit property declarations ************************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function Heal Property Definitions *********************************************
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_ADBDCharacterBase_Heal_Statics::NewProp_Amount = { "Amount", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(DBDCharacterBase_eventHeal_Parms, Amount), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_ADBDCharacterBase_Heal_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_ADBDCharacterBase_Heal_Statics::NewProp_Amount,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_ADBDCharacterBase_Heal_Statics::PropPointers) < 2048);
// ********** End Function Heal Property Definitions ***********************************************
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_ADBDCharacterBase_Heal_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_ADBDCharacterBase, nullptr, "Heal", 	Z_Construct_UFunction_ADBDCharacterBase_Heal_Statics::PropPointers, 
	UE_ARRAY_COUNT(Z_Construct_UFunction_ADBDCharacterBase_Heal_Statics::PropPointers), 
sizeof(Z_Construct_UFunction_ADBDCharacterBase_Heal_Statics::DBDCharacterBase_eventHeal_Parms),
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020400, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_ADBDCharacterBase_Heal_Statics::Function_MetaDataParams), Z_Construct_UFunction_ADBDCharacterBase_Heal_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_ADBDCharacterBase_Heal_Statics::DBDCharacterBase_eventHeal_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_ADBDCharacterBase_Heal()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_ADBDCharacterBase_Heal_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(ADBDCharacterBase::execHeal)
{
	P_GET_PROPERTY(FFloatProperty,Z_Param_Amount);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->Heal(Z_Param_Amount);
	P_NATIVE_END;
}
// ********** End Class ADBDCharacterBase Function Heal ********************************************

// ********** Begin Class ADBDCharacterBase Function IsAlive ***************************************
struct Z_Construct_UFunction_ADBDCharacterBase_IsAlive_Statics
{
	struct DBDCharacterBase_eventIsAlive_Parms
	{
		bool ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Dawn|Health" },
		{ "ModuleRelativePath", "Characters/DBDCharacterBase.h" },
	};
#endif // WITH_METADATA

// ********** Begin Function IsAlive constinit property declarations *******************************
	static void NewProp_ReturnValue_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function IsAlive constinit property declarations *********************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function IsAlive Property Definitions ******************************************
void Z_Construct_UFunction_ADBDCharacterBase_IsAlive_Statics::NewProp_ReturnValue_SetBit(void* Obj)
{
	((DBDCharacterBase_eventIsAlive_Parms*)Obj)->ReturnValue = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UFunction_ADBDCharacterBase_IsAlive_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(DBDCharacterBase_eventIsAlive_Parms), &Z_Construct_UFunction_ADBDCharacterBase_IsAlive_Statics::NewProp_ReturnValue_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_ADBDCharacterBase_IsAlive_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_ADBDCharacterBase_IsAlive_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_ADBDCharacterBase_IsAlive_Statics::PropPointers) < 2048);
// ********** End Function IsAlive Property Definitions ********************************************
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_ADBDCharacterBase_IsAlive_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_ADBDCharacterBase, nullptr, "IsAlive", 	Z_Construct_UFunction_ADBDCharacterBase_IsAlive_Statics::PropPointers, 
	UE_ARRAY_COUNT(Z_Construct_UFunction_ADBDCharacterBase_IsAlive_Statics::PropPointers), 
sizeof(Z_Construct_UFunction_ADBDCharacterBase_IsAlive_Statics::DBDCharacterBase_eventIsAlive_Parms),
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x54020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_ADBDCharacterBase_IsAlive_Statics::Function_MetaDataParams), Z_Construct_UFunction_ADBDCharacterBase_IsAlive_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_ADBDCharacterBase_IsAlive_Statics::DBDCharacterBase_eventIsAlive_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_ADBDCharacterBase_IsAlive()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_ADBDCharacterBase_IsAlive_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(ADBDCharacterBase::execIsAlive)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	*(bool*)Z_Param__Result=P_THIS->IsAlive();
	P_NATIVE_END;
}
// ********** End Class ADBDCharacterBase Function IsAlive *****************************************

// ********** Begin Class ADBDCharacterBase Function OnDeath ***************************************
struct DBDCharacterBase_eventOnDeath_Parms
{
	AActor* DamageCauser;
	FString Cause;
};
static FName NAME_ADBDCharacterBase_OnDeath = FName(TEXT("OnDeath"));
void ADBDCharacterBase::OnDeath(AActor* DamageCauser, const FString& Cause)
{
	UFunction* Func = FindFunctionChecked(NAME_ADBDCharacterBase_OnDeath);
	if (!Func->GetOwnerClass()->HasAnyClassFlags(CLASS_Native))
	{
		DBDCharacterBase_eventOnDeath_Parms Parms;
		Parms.DamageCauser=DamageCauser;
		Parms.Cause=Cause;
	ProcessEvent(Func,&Parms);
	}
	else
	{
		OnDeath_Implementation(DamageCauser, Cause);
	}
}
struct Z_Construct_UFunction_ADBDCharacterBase_OnDeath_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Dawn|Health" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Called when health hits zero. Override for custom death logic. */" },
#endif
		{ "ModuleRelativePath", "Characters/DBDCharacterBase.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Called when health hits zero. Override for custom death logic." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Cause_MetaData[] = {
		{ "NativeConst", "" },
	};
#endif // WITH_METADATA

// ********** Begin Function OnDeath constinit property declarations *******************************
	static const UECodeGen_Private::FObjectPropertyParams NewProp_DamageCauser;
	static const UECodeGen_Private::FStrPropertyParams NewProp_Cause;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function OnDeath constinit property declarations *********************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function OnDeath Property Definitions ******************************************
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_ADBDCharacterBase_OnDeath_Statics::NewProp_DamageCauser = { "DamageCauser", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(DBDCharacterBase_eventOnDeath_Parms, DamageCauser), Z_Construct_UClass_AActor_NoRegister, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FStrPropertyParams Z_Construct_UFunction_ADBDCharacterBase_OnDeath_Statics::NewProp_Cause = { "Cause", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Str, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(DBDCharacterBase_eventOnDeath_Parms, Cause), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Cause_MetaData), NewProp_Cause_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_ADBDCharacterBase_OnDeath_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_ADBDCharacterBase_OnDeath_Statics::NewProp_DamageCauser,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_ADBDCharacterBase_OnDeath_Statics::NewProp_Cause,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_ADBDCharacterBase_OnDeath_Statics::PropPointers) < 2048);
// ********** End Function OnDeath Property Definitions ********************************************
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_ADBDCharacterBase_OnDeath_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_ADBDCharacterBase, nullptr, "OnDeath", 	Z_Construct_UFunction_ADBDCharacterBase_OnDeath_Statics::PropPointers, 
	UE_ARRAY_COUNT(Z_Construct_UFunction_ADBDCharacterBase_OnDeath_Statics::PropPointers), 
sizeof(DBDCharacterBase_eventOnDeath_Parms),
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x08080C00, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_ADBDCharacterBase_OnDeath_Statics::Function_MetaDataParams), Z_Construct_UFunction_ADBDCharacterBase_OnDeath_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(DBDCharacterBase_eventOnDeath_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_ADBDCharacterBase_OnDeath()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_ADBDCharacterBase_OnDeath_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(ADBDCharacterBase::execOnDeath)
{
	P_GET_OBJECT(AActor,Z_Param_DamageCauser);
	P_GET_PROPERTY(FStrProperty,Z_Param_Cause);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->OnDeath_Implementation(Z_Param_DamageCauser,Z_Param_Cause);
	P_NATIVE_END;
}
// ********** End Class ADBDCharacterBase Function OnDeath *****************************************

// ********** Begin Class ADBDCharacterBase ********************************************************
FClassRegistrationInfo Z_Registration_Info_UClass_ADBDCharacterBase;
UClass* ADBDCharacterBase::GetPrivateStaticClass()
{
	using TClass = ADBDCharacterBase;
	if (!Z_Registration_Info_UClass_ADBDCharacterBase.InnerSingleton)
	{
		GetPrivateStaticClassBody(
			TClass::StaticPackage(),
			TEXT("DBDCharacterBase"),
			Z_Registration_Info_UClass_ADBDCharacterBase.InnerSingleton,
			StaticRegisterNativesADBDCharacterBase,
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
	return Z_Registration_Info_UClass_ADBDCharacterBase.InnerSingleton;
}
UClass* Z_Construct_UClass_ADBDCharacterBase_NoRegister()
{
	return ADBDCharacterBase::GetPrivateStaticClass();
}
struct Z_Construct_UClass_ADBDCharacterBase_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Class_MetaDataParams[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * ADBDCharacterBase\n * Base character for all Dawn Beyond Death actors.\n * Hosts the core spiritual systems as components.\n */" },
#endif
		{ "HideCategories", "Navigation" },
		{ "IncludePath", "Characters/DBDCharacterBase.h" },
		{ "ModuleRelativePath", "Characters/DBDCharacterBase.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "ADBDCharacterBase\nBase character for all Dawn Beyond Death actors.\nHosts the core spiritual systems as components." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_MaxHealth_MetaData[] = {
		{ "Category", "Dawn|Health" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// \xe2\x94\x80\xe2\x94\x80 Health \xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\n" },
#endif
		{ "ModuleRelativePath", "Characters/DBDCharacterBase.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "\xe2\x94\x80\xe2\x94\x80 Health \xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_CurrentHealth_MetaData[] = {
		{ "Category", "Dawn|Health" },
		{ "ModuleRelativePath", "Characters/DBDCharacterBase.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_DeathSystem_MetaData[] = {
		{ "Category", "Dawn|Components" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// \xe2\x94\x80\xe2\x94\x80 Components \xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\n" },
#endif
		{ "EditInline", "true" },
		{ "ModuleRelativePath", "Characters/DBDCharacterBase.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "\xe2\x94\x80\xe2\x94\x80 Components \xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_GraceSystem_MetaData[] = {
		{ "Category", "Dawn|Components" },
		{ "EditInline", "true" },
		{ "ModuleRelativePath", "Characters/DBDCharacterBase.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_EchoSystem_MetaData[] = {
		{ "Category", "Dawn|Components" },
		{ "EditInline", "true" },
		{ "ModuleRelativePath", "Characters/DBDCharacterBase.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_RepentanceSystem_MetaData[] = {
		{ "Category", "Dawn|Components" },
		{ "EditInline", "true" },
		{ "ModuleRelativePath", "Characters/DBDCharacterBase.h" },
	};
#endif // WITH_METADATA

// ********** Begin Class ADBDCharacterBase constinit property declarations ************************
	static const UECodeGen_Private::FFloatPropertyParams NewProp_MaxHealth;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_CurrentHealth;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_DeathSystem;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_GraceSystem;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_EchoSystem;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_RepentanceSystem;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Class ADBDCharacterBase constinit property declarations **************************
	static constexpr UE::CodeGen::FClassNativeFunction Funcs[] = {
		{ .NameUTF8 = UTF8TEXT("ApplyDamage"), .Pointer = &ADBDCharacterBase::execApplyDamage },
		{ .NameUTF8 = UTF8TEXT("GetDeathSystem"), .Pointer = &ADBDCharacterBase::execGetDeathSystem },
		{ .NameUTF8 = UTF8TEXT("GetEchoSystem"), .Pointer = &ADBDCharacterBase::execGetEchoSystem },
		{ .NameUTF8 = UTF8TEXT("GetGraceSystem"), .Pointer = &ADBDCharacterBase::execGetGraceSystem },
		{ .NameUTF8 = UTF8TEXT("GetHealthNormalized"), .Pointer = &ADBDCharacterBase::execGetHealthNormalized },
		{ .NameUTF8 = UTF8TEXT("GetRepentanceSystem"), .Pointer = &ADBDCharacterBase::execGetRepentanceSystem },
		{ .NameUTF8 = UTF8TEXT("Heal"), .Pointer = &ADBDCharacterBase::execHeal },
		{ .NameUTF8 = UTF8TEXT("IsAlive"), .Pointer = &ADBDCharacterBase::execIsAlive },
		{ .NameUTF8 = UTF8TEXT("OnDeath"), .Pointer = &ADBDCharacterBase::execOnDeath },
	};
	static UObject* (*const DependentSingletons[])();
	static constexpr FClassFunctionLinkInfo FuncInfo[] = {
		{ &Z_Construct_UFunction_ADBDCharacterBase_ApplyDamage, "ApplyDamage" }, // 1169593167
		{ &Z_Construct_UFunction_ADBDCharacterBase_GetDeathSystem, "GetDeathSystem" }, // 2624826901
		{ &Z_Construct_UFunction_ADBDCharacterBase_GetEchoSystem, "GetEchoSystem" }, // 2009116222
		{ &Z_Construct_UFunction_ADBDCharacterBase_GetGraceSystem, "GetGraceSystem" }, // 1345816082
		{ &Z_Construct_UFunction_ADBDCharacterBase_GetHealthNormalized, "GetHealthNormalized" }, // 1970317625
		{ &Z_Construct_UFunction_ADBDCharacterBase_GetRepentanceSystem, "GetRepentanceSystem" }, // 4247365612
		{ &Z_Construct_UFunction_ADBDCharacterBase_Heal, "Heal" }, // 3999476235
		{ &Z_Construct_UFunction_ADBDCharacterBase_IsAlive, "IsAlive" }, // 2529078335
		{ &Z_Construct_UFunction_ADBDCharacterBase_OnDeath, "OnDeath" }, // 4218490071
	};
	static_assert(UE_ARRAY_COUNT(FuncInfo) < 2048);
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<ADBDCharacterBase>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
}; // struct Z_Construct_UClass_ADBDCharacterBase_Statics

// ********** Begin Class ADBDCharacterBase Property Definitions ***********************************
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_ADBDCharacterBase_Statics::NewProp_MaxHealth = { "MaxHealth", nullptr, (EPropertyFlags)0x0010000000000015, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ADBDCharacterBase, MaxHealth), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_MaxHealth_MetaData), NewProp_MaxHealth_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_ADBDCharacterBase_Statics::NewProp_CurrentHealth = { "CurrentHealth", nullptr, (EPropertyFlags)0x0010000000020015, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ADBDCharacterBase, CurrentHealth), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_CurrentHealth_MetaData), NewProp_CurrentHealth_MetaData) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UClass_ADBDCharacterBase_Statics::NewProp_DeathSystem = { "DeathSystem", nullptr, (EPropertyFlags)0x01240800000a001d, UECodeGen_Private::EPropertyGenFlags::Object | UECodeGen_Private::EPropertyGenFlags::ObjectPtr, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ADBDCharacterBase, DeathSystem), Z_Construct_UClass_UDeathSystemComponent_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_DeathSystem_MetaData), NewProp_DeathSystem_MetaData) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UClass_ADBDCharacterBase_Statics::NewProp_GraceSystem = { "GraceSystem", nullptr, (EPropertyFlags)0x01240800000a001d, UECodeGen_Private::EPropertyGenFlags::Object | UECodeGen_Private::EPropertyGenFlags::ObjectPtr, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ADBDCharacterBase, GraceSystem), Z_Construct_UClass_UGraceComponent_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_GraceSystem_MetaData), NewProp_GraceSystem_MetaData) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UClass_ADBDCharacterBase_Statics::NewProp_EchoSystem = { "EchoSystem", nullptr, (EPropertyFlags)0x01240800000a001d, UECodeGen_Private::EPropertyGenFlags::Object | UECodeGen_Private::EPropertyGenFlags::ObjectPtr, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ADBDCharacterBase, EchoSystem), Z_Construct_UClass_UEchoComponent_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_EchoSystem_MetaData), NewProp_EchoSystem_MetaData) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UClass_ADBDCharacterBase_Statics::NewProp_RepentanceSystem = { "RepentanceSystem", nullptr, (EPropertyFlags)0x01240800000a001d, UECodeGen_Private::EPropertyGenFlags::Object | UECodeGen_Private::EPropertyGenFlags::ObjectPtr, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ADBDCharacterBase, RepentanceSystem), Z_Construct_UClass_URepentanceComponent_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_RepentanceSystem_MetaData), NewProp_RepentanceSystem_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UClass_ADBDCharacterBase_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ADBDCharacterBase_Statics::NewProp_MaxHealth,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ADBDCharacterBase_Statics::NewProp_CurrentHealth,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ADBDCharacterBase_Statics::NewProp_DeathSystem,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ADBDCharacterBase_Statics::NewProp_GraceSystem,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ADBDCharacterBase_Statics::NewProp_EchoSystem,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ADBDCharacterBase_Statics::NewProp_RepentanceSystem,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_ADBDCharacterBase_Statics::PropPointers) < 2048);
// ********** End Class ADBDCharacterBase Property Definitions *************************************
UObject* (*const Z_Construct_UClass_ADBDCharacterBase_Statics::DependentSingletons[])() = {
	(UObject* (*)())Z_Construct_UClass_ACharacter,
	(UObject* (*)())Z_Construct_UPackage__Script_DawnBeyondDeath,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_ADBDCharacterBase_Statics::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams Z_Construct_UClass_ADBDCharacterBase_Statics::ClassParams = {
	&ADBDCharacterBase::StaticClass,
	"Game",
	&StaticCppClassTypeInfo,
	DependentSingletons,
	FuncInfo,
	Z_Construct_UClass_ADBDCharacterBase_Statics::PropPointers,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	UE_ARRAY_COUNT(FuncInfo),
	UE_ARRAY_COUNT(Z_Construct_UClass_ADBDCharacterBase_Statics::PropPointers),
	0,
	0x009000A5u,
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UClass_ADBDCharacterBase_Statics::Class_MetaDataParams), Z_Construct_UClass_ADBDCharacterBase_Statics::Class_MetaDataParams)
};
void ADBDCharacterBase::StaticRegisterNativesADBDCharacterBase()
{
	UClass* Class = ADBDCharacterBase::StaticClass();
	FNativeFunctionRegistrar::RegisterFunctions(Class, MakeConstArrayView(Z_Construct_UClass_ADBDCharacterBase_Statics::Funcs));
}
UClass* Z_Construct_UClass_ADBDCharacterBase()
{
	if (!Z_Registration_Info_UClass_ADBDCharacterBase.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_ADBDCharacterBase.OuterSingleton, Z_Construct_UClass_ADBDCharacterBase_Statics::ClassParams);
	}
	return Z_Registration_Info_UClass_ADBDCharacterBase.OuterSingleton;
}
DEFINE_VTABLE_PTR_HELPER_CTOR_NS(, ADBDCharacterBase);
ADBDCharacterBase::~ADBDCharacterBase() {}
// ********** End Class ADBDCharacterBase **********************************************************

// ********** Begin Registration *******************************************************************
struct Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_DBDCharacterBase_h__Script_DawnBeyondDeath_Statics
{
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_ADBDCharacterBase, ADBDCharacterBase::StaticClass, TEXT("ADBDCharacterBase"), &Z_Registration_Info_UClass_ADBDCharacterBase, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(ADBDCharacterBase), 3320336210U) },
	};
}; // Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_DBDCharacterBase_h__Script_DawnBeyondDeath_Statics 
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_DBDCharacterBase_h__Script_DawnBeyondDeath_2763553059{
	TEXT("/Script/DawnBeyondDeath"),
	Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_DBDCharacterBase_h__Script_DawnBeyondDeath_Statics::ClassInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_DBDCharacterBase_h__Script_DawnBeyondDeath_Statics::ClassInfo),
	nullptr, 0,
	nullptr, 0,
};
// ********** End Registration *********************************************************************

PRAGMA_ENABLE_DEPRECATION_WARNINGS
