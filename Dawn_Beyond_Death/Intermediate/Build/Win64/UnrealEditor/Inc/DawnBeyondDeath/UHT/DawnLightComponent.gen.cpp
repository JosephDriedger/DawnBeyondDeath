// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "DawnLightComponent.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
static_assert(!UE_WITH_CONSTINIT_UOBJECT, "This generated code can only be compiled with !UE_WITH_CONSTINIT_OBJECT");
void EmptyLinkFunctionForGeneratedCodeDawnLightComponent() {}

// ********** Begin Cross Module References ********************************************************
DAWNBEYONDDEATH_API UClass* Z_Construct_UClass_UDawnLightComponent();
DAWNBEYONDDEATH_API UClass* Z_Construct_UClass_UDawnLightComponent_NoRegister();
DAWNBEYONDDEATH_API UFunction* Z_Construct_UDelegateFunction_DawnBeyondDeath_OnLightDepleted__DelegateSignature();
DAWNBEYONDDEATH_API UFunction* Z_Construct_UDelegateFunction_DawnBeyondDeath_OnLightLevelChanged__DelegateSignature();
DAWNBEYONDDEATH_API UFunction* Z_Construct_UDelegateFunction_DawnBeyondDeath_OnLightRestored__DelegateSignature();
ENGINE_API UClass* Z_Construct_UClass_UActorComponent();
UPackage* Z_Construct_UPackage__Script_DawnBeyondDeath();
// ********** End Cross Module References **********************************************************

// ********** Begin Delegate FOnLightLevelChanged **************************************************
struct Z_Construct_UDelegateFunction_DawnBeyondDeath_OnLightLevelChanged__DelegateSignature_Statics
{
	struct _Script_DawnBeyondDeath_eventOnLightLevelChanged_Parms
	{
		float NewLevel;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "Components/DawnLightComponent.h" },
	};
#endif // WITH_METADATA

// ********** Begin Delegate FOnLightLevelChanged constinit property declarations ******************
	static const UECodeGen_Private::FFloatPropertyParams NewProp_NewLevel;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Delegate FOnLightLevelChanged constinit property declarations ********************
	static const UECodeGen_Private::FDelegateFunctionParams FuncParams;
};

// ********** Begin Delegate FOnLightLevelChanged Property Definitions *****************************
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UDelegateFunction_DawnBeyondDeath_OnLightLevelChanged__DelegateSignature_Statics::NewProp_NewLevel = { "NewLevel", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(_Script_DawnBeyondDeath_eventOnLightLevelChanged_Parms, NewLevel), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UDelegateFunction_DawnBeyondDeath_OnLightLevelChanged__DelegateSignature_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UDelegateFunction_DawnBeyondDeath_OnLightLevelChanged__DelegateSignature_Statics::NewProp_NewLevel,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UDelegateFunction_DawnBeyondDeath_OnLightLevelChanged__DelegateSignature_Statics::PropPointers) < 2048);
// ********** End Delegate FOnLightLevelChanged Property Definitions *******************************
const UECodeGen_Private::FDelegateFunctionParams Z_Construct_UDelegateFunction_DawnBeyondDeath_OnLightLevelChanged__DelegateSignature_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UPackage__Script_DawnBeyondDeath, nullptr, "OnLightLevelChanged__DelegateSignature", 	Z_Construct_UDelegateFunction_DawnBeyondDeath_OnLightLevelChanged__DelegateSignature_Statics::PropPointers, 
	UE_ARRAY_COUNT(Z_Construct_UDelegateFunction_DawnBeyondDeath_OnLightLevelChanged__DelegateSignature_Statics::PropPointers), 
sizeof(Z_Construct_UDelegateFunction_DawnBeyondDeath_OnLightLevelChanged__DelegateSignature_Statics::_Script_DawnBeyondDeath_eventOnLightLevelChanged_Parms),
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00130000, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UDelegateFunction_DawnBeyondDeath_OnLightLevelChanged__DelegateSignature_Statics::Function_MetaDataParams), Z_Construct_UDelegateFunction_DawnBeyondDeath_OnLightLevelChanged__DelegateSignature_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UDelegateFunction_DawnBeyondDeath_OnLightLevelChanged__DelegateSignature_Statics::_Script_DawnBeyondDeath_eventOnLightLevelChanged_Parms) < MAX_uint16);
UFunction* Z_Construct_UDelegateFunction_DawnBeyondDeath_OnLightLevelChanged__DelegateSignature()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUDelegateFunction(&ReturnFunction, Z_Construct_UDelegateFunction_DawnBeyondDeath_OnLightLevelChanged__DelegateSignature_Statics::FuncParams);
	}
	return ReturnFunction;
}
void FOnLightLevelChanged_DelegateWrapper(const FMulticastScriptDelegate& OnLightLevelChanged, float NewLevel)
{
	struct _Script_DawnBeyondDeath_eventOnLightLevelChanged_Parms
	{
		float NewLevel;
	};
	_Script_DawnBeyondDeath_eventOnLightLevelChanged_Parms Parms;
	Parms.NewLevel=NewLevel;
	OnLightLevelChanged.ProcessMulticastDelegate<UObject>(&Parms);
}
// ********** End Delegate FOnLightLevelChanged ****************************************************

// ********** Begin Delegate FOnLightDepleted ******************************************************
struct Z_Construct_UDelegateFunction_DawnBeyondDeath_OnLightDepleted__DelegateSignature_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "Components/DawnLightComponent.h" },
	};
#endif // WITH_METADATA

// ********** Begin Delegate FOnLightDepleted constinit property declarations **********************
// ********** End Delegate FOnLightDepleted constinit property declarations ************************
	static const UECodeGen_Private::FDelegateFunctionParams FuncParams;
};
const UECodeGen_Private::FDelegateFunctionParams Z_Construct_UDelegateFunction_DawnBeyondDeath_OnLightDepleted__DelegateSignature_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UPackage__Script_DawnBeyondDeath, nullptr, "OnLightDepleted__DelegateSignature", 	nullptr, 
	0, 
0,
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00130000, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UDelegateFunction_DawnBeyondDeath_OnLightDepleted__DelegateSignature_Statics::Function_MetaDataParams), Z_Construct_UDelegateFunction_DawnBeyondDeath_OnLightDepleted__DelegateSignature_Statics::Function_MetaDataParams)},  };
UFunction* Z_Construct_UDelegateFunction_DawnBeyondDeath_OnLightDepleted__DelegateSignature()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUDelegateFunction(&ReturnFunction, Z_Construct_UDelegateFunction_DawnBeyondDeath_OnLightDepleted__DelegateSignature_Statics::FuncParams);
	}
	return ReturnFunction;
}
void FOnLightDepleted_DelegateWrapper(const FMulticastScriptDelegate& OnLightDepleted)
{
	OnLightDepleted.ProcessMulticastDelegate<UObject>(NULL);
}
// ********** End Delegate FOnLightDepleted ********************************************************

// ********** Begin Delegate FOnLightRestored ******************************************************
struct Z_Construct_UDelegateFunction_DawnBeyondDeath_OnLightRestored__DelegateSignature_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "Components/DawnLightComponent.h" },
	};
#endif // WITH_METADATA

// ********** Begin Delegate FOnLightRestored constinit property declarations **********************
// ********** End Delegate FOnLightRestored constinit property declarations ************************
	static const UECodeGen_Private::FDelegateFunctionParams FuncParams;
};
const UECodeGen_Private::FDelegateFunctionParams Z_Construct_UDelegateFunction_DawnBeyondDeath_OnLightRestored__DelegateSignature_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UPackage__Script_DawnBeyondDeath, nullptr, "OnLightRestored__DelegateSignature", 	nullptr, 
	0, 
0,
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00130000, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UDelegateFunction_DawnBeyondDeath_OnLightRestored__DelegateSignature_Statics::Function_MetaDataParams), Z_Construct_UDelegateFunction_DawnBeyondDeath_OnLightRestored__DelegateSignature_Statics::Function_MetaDataParams)},  };
UFunction* Z_Construct_UDelegateFunction_DawnBeyondDeath_OnLightRestored__DelegateSignature()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUDelegateFunction(&ReturnFunction, Z_Construct_UDelegateFunction_DawnBeyondDeath_OnLightRestored__DelegateSignature_Statics::FuncParams);
	}
	return ReturnFunction;
}
void FOnLightRestored_DelegateWrapper(const FMulticastScriptDelegate& OnLightRestored)
{
	OnLightRestored.ProcessMulticastDelegate<UObject>(NULL);
}
// ********** End Delegate FOnLightRestored ********************************************************

// ********** Begin Class UDawnLightComponent Function ConsumeLight ********************************
struct Z_Construct_UFunction_UDawnLightComponent_ConsumeLight_Statics
{
	struct DawnLightComponent_eventConsumeLight_Parms
	{
		float Amount;
		bool ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Dawn|Light" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Consume light (e.g. use a divine ability). Returns false if insufficient. */" },
#endif
		{ "ModuleRelativePath", "Components/DawnLightComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Consume light (e.g. use a divine ability). Returns false if insufficient." },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Function ConsumeLight constinit property declarations **************************
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Amount;
	static void NewProp_ReturnValue_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function ConsumeLight constinit property declarations ****************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function ConsumeLight Property Definitions *************************************
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_UDawnLightComponent_ConsumeLight_Statics::NewProp_Amount = { "Amount", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(DawnLightComponent_eventConsumeLight_Parms, Amount), METADATA_PARAMS(0, nullptr) };
void Z_Construct_UFunction_UDawnLightComponent_ConsumeLight_Statics::NewProp_ReturnValue_SetBit(void* Obj)
{
	((DawnLightComponent_eventConsumeLight_Parms*)Obj)->ReturnValue = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UFunction_UDawnLightComponent_ConsumeLight_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(DawnLightComponent_eventConsumeLight_Parms), &Z_Construct_UFunction_UDawnLightComponent_ConsumeLight_Statics::NewProp_ReturnValue_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_UDawnLightComponent_ConsumeLight_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UDawnLightComponent_ConsumeLight_Statics::NewProp_Amount,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UDawnLightComponent_ConsumeLight_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_UDawnLightComponent_ConsumeLight_Statics::PropPointers) < 2048);
// ********** End Function ConsumeLight Property Definitions ***************************************
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_UDawnLightComponent_ConsumeLight_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_UDawnLightComponent, nullptr, "ConsumeLight", 	Z_Construct_UFunction_UDawnLightComponent_ConsumeLight_Statics::PropPointers, 
	UE_ARRAY_COUNT(Z_Construct_UFunction_UDawnLightComponent_ConsumeLight_Statics::PropPointers), 
sizeof(Z_Construct_UFunction_UDawnLightComponent_ConsumeLight_Statics::DawnLightComponent_eventConsumeLight_Parms),
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_UDawnLightComponent_ConsumeLight_Statics::Function_MetaDataParams), Z_Construct_UFunction_UDawnLightComponent_ConsumeLight_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_UDawnLightComponent_ConsumeLight_Statics::DawnLightComponent_eventConsumeLight_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UDawnLightComponent_ConsumeLight()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_UDawnLightComponent_ConsumeLight_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(UDawnLightComponent::execConsumeLight)
{
	P_GET_PROPERTY(FFloatProperty,Z_Param_Amount);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(bool*)Z_Param__Result=P_THIS->ConsumeLight(Z_Param_Amount);
	P_NATIVE_END;
}
// ********** End Class UDawnLightComponent Function ConsumeLight **********************************

// ********** Begin Class UDawnLightComponent Function GetLightNormalized **************************
struct Z_Construct_UFunction_UDawnLightComponent_GetLightNormalized_Statics
{
	struct DawnLightComponent_eventGetLightNormalized_Parms
	{
		float ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Dawn|Light" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Returns light level normalized 0-1 */" },
#endif
		{ "ModuleRelativePath", "Components/DawnLightComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Returns light level normalized 0-1" },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Function GetLightNormalized constinit property declarations ********************
	static const UECodeGen_Private::FFloatPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function GetLightNormalized constinit property declarations **********************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function GetLightNormalized Property Definitions *******************************
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_UDawnLightComponent_GetLightNormalized_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(DawnLightComponent_eventGetLightNormalized_Parms, ReturnValue), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_UDawnLightComponent_GetLightNormalized_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UDawnLightComponent_GetLightNormalized_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_UDawnLightComponent_GetLightNormalized_Statics::PropPointers) < 2048);
// ********** End Function GetLightNormalized Property Definitions *********************************
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_UDawnLightComponent_GetLightNormalized_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_UDawnLightComponent, nullptr, "GetLightNormalized", 	Z_Construct_UFunction_UDawnLightComponent_GetLightNormalized_Statics::PropPointers, 
	UE_ARRAY_COUNT(Z_Construct_UFunction_UDawnLightComponent_GetLightNormalized_Statics::PropPointers), 
sizeof(Z_Construct_UFunction_UDawnLightComponent_GetLightNormalized_Statics::DawnLightComponent_eventGetLightNormalized_Parms),
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x54020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_UDawnLightComponent_GetLightNormalized_Statics::Function_MetaDataParams), Z_Construct_UFunction_UDawnLightComponent_GetLightNormalized_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_UDawnLightComponent_GetLightNormalized_Statics::DawnLightComponent_eventGetLightNormalized_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UDawnLightComponent_GetLightNormalized()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_UDawnLightComponent_GetLightNormalized_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(UDawnLightComponent::execGetLightNormalized)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	*(float*)Z_Param__Result=P_THIS->GetLightNormalized();
	P_NATIVE_END;
}
// ********** End Class UDawnLightComponent Function GetLightNormalized ****************************

// ********** Begin Class UDawnLightComponent Function RestoreLight ********************************
struct Z_Construct_UFunction_UDawnLightComponent_RestoreLight_Statics
{
	struct DawnLightComponent_eventRestoreLight_Parms
	{
		float Amount;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Dawn|Light" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Restore light (shrine, pickup, Grace event) */" },
#endif
		{ "ModuleRelativePath", "Components/DawnLightComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Restore light (shrine, pickup, Grace event)" },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Function RestoreLight constinit property declarations **************************
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Amount;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function RestoreLight constinit property declarations ****************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function RestoreLight Property Definitions *************************************
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_UDawnLightComponent_RestoreLight_Statics::NewProp_Amount = { "Amount", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(DawnLightComponent_eventRestoreLight_Parms, Amount), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_UDawnLightComponent_RestoreLight_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UDawnLightComponent_RestoreLight_Statics::NewProp_Amount,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_UDawnLightComponent_RestoreLight_Statics::PropPointers) < 2048);
// ********** End Function RestoreLight Property Definitions ***************************************
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_UDawnLightComponent_RestoreLight_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_UDawnLightComponent, nullptr, "RestoreLight", 	Z_Construct_UFunction_UDawnLightComponent_RestoreLight_Statics::PropPointers, 
	UE_ARRAY_COUNT(Z_Construct_UFunction_UDawnLightComponent_RestoreLight_Statics::PropPointers), 
sizeof(Z_Construct_UFunction_UDawnLightComponent_RestoreLight_Statics::DawnLightComponent_eventRestoreLight_Parms),
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_UDawnLightComponent_RestoreLight_Statics::Function_MetaDataParams), Z_Construct_UFunction_UDawnLightComponent_RestoreLight_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_UDawnLightComponent_RestoreLight_Statics::DawnLightComponent_eventRestoreLight_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UDawnLightComponent_RestoreLight()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_UDawnLightComponent_RestoreLight_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(UDawnLightComponent::execRestoreLight)
{
	P_GET_PROPERTY(FFloatProperty,Z_Param_Amount);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->RestoreLight(Z_Param_Amount);
	P_NATIVE_END;
}
// ********** End Class UDawnLightComponent Function RestoreLight **********************************

// ********** Begin Class UDawnLightComponent Function SetAtShrine *********************************
struct Z_Construct_UFunction_UDawnLightComponent_SetAtShrine_Statics
{
	struct DawnLightComponent_eventSetAtShrine_Parms
	{
		bool bAtShrine;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Dawn|Light" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Call when in range of a shrine */" },
#endif
		{ "ModuleRelativePath", "Components/DawnLightComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Call when in range of a shrine" },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Function SetAtShrine constinit property declarations ***************************
	static void NewProp_bAtShrine_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bAtShrine;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function SetAtShrine constinit property declarations *****************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function SetAtShrine Property Definitions **************************************
void Z_Construct_UFunction_UDawnLightComponent_SetAtShrine_Statics::NewProp_bAtShrine_SetBit(void* Obj)
{
	((DawnLightComponent_eventSetAtShrine_Parms*)Obj)->bAtShrine = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UFunction_UDawnLightComponent_SetAtShrine_Statics::NewProp_bAtShrine = { "bAtShrine", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(DawnLightComponent_eventSetAtShrine_Parms), &Z_Construct_UFunction_UDawnLightComponent_SetAtShrine_Statics::NewProp_bAtShrine_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_UDawnLightComponent_SetAtShrine_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UDawnLightComponent_SetAtShrine_Statics::NewProp_bAtShrine,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_UDawnLightComponent_SetAtShrine_Statics::PropPointers) < 2048);
// ********** End Function SetAtShrine Property Definitions ****************************************
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_UDawnLightComponent_SetAtShrine_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_UDawnLightComponent, nullptr, "SetAtShrine", 	Z_Construct_UFunction_UDawnLightComponent_SetAtShrine_Statics::PropPointers, 
	UE_ARRAY_COUNT(Z_Construct_UFunction_UDawnLightComponent_SetAtShrine_Statics::PropPointers), 
sizeof(Z_Construct_UFunction_UDawnLightComponent_SetAtShrine_Statics::DawnLightComponent_eventSetAtShrine_Parms),
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_UDawnLightComponent_SetAtShrine_Statics::Function_MetaDataParams), Z_Construct_UFunction_UDawnLightComponent_SetAtShrine_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_UDawnLightComponent_SetAtShrine_Statics::DawnLightComponent_eventSetAtShrine_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UDawnLightComponent_SetAtShrine()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_UDawnLightComponent_SetAtShrine_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(UDawnLightComponent::execSetAtShrine)
{
	P_GET_UBOOL(Z_Param_bAtShrine);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->SetAtShrine(Z_Param_bAtShrine);
	P_NATIVE_END;
}
// ********** End Class UDawnLightComponent Function SetAtShrine ***********************************

// ********** Begin Class UDawnLightComponent Function SetInDarkRegion *****************************
struct Z_Construct_UFunction_UDawnLightComponent_SetInDarkRegion_Statics
{
	struct DawnLightComponent_eventSetInDarkRegion_Parms
	{
		bool bDark;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Dawn|Light" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Call when entering/leaving a dark or corrupt region */" },
#endif
		{ "ModuleRelativePath", "Components/DawnLightComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Call when entering/leaving a dark or corrupt region" },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Function SetInDarkRegion constinit property declarations ***********************
	static void NewProp_bDark_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bDark;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function SetInDarkRegion constinit property declarations *************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function SetInDarkRegion Property Definitions **********************************
void Z_Construct_UFunction_UDawnLightComponent_SetInDarkRegion_Statics::NewProp_bDark_SetBit(void* Obj)
{
	((DawnLightComponent_eventSetInDarkRegion_Parms*)Obj)->bDark = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UFunction_UDawnLightComponent_SetInDarkRegion_Statics::NewProp_bDark = { "bDark", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(DawnLightComponent_eventSetInDarkRegion_Parms), &Z_Construct_UFunction_UDawnLightComponent_SetInDarkRegion_Statics::NewProp_bDark_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_UDawnLightComponent_SetInDarkRegion_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UDawnLightComponent_SetInDarkRegion_Statics::NewProp_bDark,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_UDawnLightComponent_SetInDarkRegion_Statics::PropPointers) < 2048);
// ********** End Function SetInDarkRegion Property Definitions ************************************
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_UDawnLightComponent_SetInDarkRegion_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_UDawnLightComponent, nullptr, "SetInDarkRegion", 	Z_Construct_UFunction_UDawnLightComponent_SetInDarkRegion_Statics::PropPointers, 
	UE_ARRAY_COUNT(Z_Construct_UFunction_UDawnLightComponent_SetInDarkRegion_Statics::PropPointers), 
sizeof(Z_Construct_UFunction_UDawnLightComponent_SetInDarkRegion_Statics::DawnLightComponent_eventSetInDarkRegion_Parms),
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_UDawnLightComponent_SetInDarkRegion_Statics::Function_MetaDataParams), Z_Construct_UFunction_UDawnLightComponent_SetInDarkRegion_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_UDawnLightComponent_SetInDarkRegion_Statics::DawnLightComponent_eventSetInDarkRegion_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UDawnLightComponent_SetInDarkRegion()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_UDawnLightComponent_SetInDarkRegion_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(UDawnLightComponent::execSetInDarkRegion)
{
	P_GET_UBOOL(Z_Param_bDark);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->SetInDarkRegion(Z_Param_bDark);
	P_NATIVE_END;
}
// ********** End Class UDawnLightComponent Function SetInDarkRegion *******************************

// ********** Begin Class UDawnLightComponent ******************************************************
FClassRegistrationInfo Z_Registration_Info_UClass_UDawnLightComponent;
UClass* UDawnLightComponent::GetPrivateStaticClass()
{
	using TClass = UDawnLightComponent;
	if (!Z_Registration_Info_UClass_UDawnLightComponent.InnerSingleton)
	{
		GetPrivateStaticClassBody(
			TClass::StaticPackage(),
			TEXT("DawnLightComponent"),
			Z_Registration_Info_UClass_UDawnLightComponent.InnerSingleton,
			StaticRegisterNativesUDawnLightComponent,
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
	return Z_Registration_Info_UClass_UDawnLightComponent.InnerSingleton;
}
UClass* Z_Construct_UClass_UDawnLightComponent_NoRegister()
{
	return UDawnLightComponent::GetPrivateStaticClass();
}
struct Z_Construct_UClass_UDawnLightComponent_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Class_MetaDataParams[] = {
		{ "BlueprintSpawnableComponent", "" },
		{ "ClassGroupNames", "DawnBeyondDeath" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * UDawnLightComponent\n * Auren carries divine light that repels corruption and illuminates the world.\n * Light depletes over time in dark regions and is restored at shrines or sacred objects.\n */" },
#endif
		{ "IncludePath", "Components/DawnLightComponent.h" },
		{ "ModuleRelativePath", "Components/DawnLightComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "UDawnLightComponent\nAuren carries divine light that repels corruption and illuminates the world.\nLight depletes over time in dark regions and is restored at shrines or sacred objects." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_OnLightLevelChanged_MetaData[] = {
		{ "Category", "Dawn|Light" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// \xe2\x94\x80\xe2\x94\x80 Events \xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\n" },
#endif
		{ "ModuleRelativePath", "Components/DawnLightComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "\xe2\x94\x80\xe2\x94\x80 Events \xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_OnLightDepleted_MetaData[] = {
		{ "Category", "Dawn|Light" },
		{ "ModuleRelativePath", "Components/DawnLightComponent.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_OnLightRestored_MetaData[] = {
		{ "Category", "Dawn|Light" },
		{ "ModuleRelativePath", "Components/DawnLightComponent.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_MaxLight_MetaData[] = {
		{ "Category", "Dawn|Light" },
		{ "ClampMax", "1" },
		{ "ClampMin", "0" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Maximum light the character can carry */" },
#endif
		{ "ModuleRelativePath", "Components/DawnLightComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Maximum light the character can carry" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_DrainRateInDarkness_MetaData[] = {
		{ "Category", "Dawn|Light" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** How fast light drains per second in a dark/corrupt region */" },
#endif
		{ "ModuleRelativePath", "Components/DawnLightComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "How fast light drains per second in a dark/corrupt region" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_RechargeRate_MetaData[] = {
		{ "Category", "Dawn|Light" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** How fast light recharges per second at a shrine */" },
#endif
		{ "ModuleRelativePath", "Components/DawnLightComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "How fast light recharges per second at a shrine" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_RepelRadius_MetaData[] = {
		{ "Category", "Dawn|Light" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Radius enemies are pushed back when light is full */" },
#endif
		{ "ModuleRelativePath", "Components/DawnLightComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Radius enemies are pushed back when light is full" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_CurrentLight_MetaData[] = {
		{ "Category", "Dawn|Light" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// \xe2\x94\x80\xe2\x94\x80 State \xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\n" },
#endif
		{ "ModuleRelativePath", "Components/DawnLightComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "\xe2\x94\x80\xe2\x94\x80 State \xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bIsInDarkRegion_MetaData[] = {
		{ "Category", "Dawn|Light" },
		{ "ModuleRelativePath", "Components/DawnLightComponent.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bIsAtShrine_MetaData[] = {
		{ "Category", "Dawn|Light" },
		{ "ModuleRelativePath", "Components/DawnLightComponent.h" },
	};
#endif // WITH_METADATA

// ********** Begin Class UDawnLightComponent constinit property declarations **********************
	static const UECodeGen_Private::FMulticastDelegatePropertyParams NewProp_OnLightLevelChanged;
	static const UECodeGen_Private::FMulticastDelegatePropertyParams NewProp_OnLightDepleted;
	static const UECodeGen_Private::FMulticastDelegatePropertyParams NewProp_OnLightRestored;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_MaxLight;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_DrainRateInDarkness;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_RechargeRate;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_RepelRadius;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_CurrentLight;
	static void NewProp_bIsInDarkRegion_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bIsInDarkRegion;
	static void NewProp_bIsAtShrine_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bIsAtShrine;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Class UDawnLightComponent constinit property declarations ************************
	static constexpr UE::CodeGen::FClassNativeFunction Funcs[] = {
		{ .NameUTF8 = UTF8TEXT("ConsumeLight"), .Pointer = &UDawnLightComponent::execConsumeLight },
		{ .NameUTF8 = UTF8TEXT("GetLightNormalized"), .Pointer = &UDawnLightComponent::execGetLightNormalized },
		{ .NameUTF8 = UTF8TEXT("RestoreLight"), .Pointer = &UDawnLightComponent::execRestoreLight },
		{ .NameUTF8 = UTF8TEXT("SetAtShrine"), .Pointer = &UDawnLightComponent::execSetAtShrine },
		{ .NameUTF8 = UTF8TEXT("SetInDarkRegion"), .Pointer = &UDawnLightComponent::execSetInDarkRegion },
	};
	static UObject* (*const DependentSingletons[])();
	static constexpr FClassFunctionLinkInfo FuncInfo[] = {
		{ &Z_Construct_UFunction_UDawnLightComponent_ConsumeLight, "ConsumeLight" }, // 55298390
		{ &Z_Construct_UFunction_UDawnLightComponent_GetLightNormalized, "GetLightNormalized" }, // 3378076648
		{ &Z_Construct_UFunction_UDawnLightComponent_RestoreLight, "RestoreLight" }, // 570200821
		{ &Z_Construct_UFunction_UDawnLightComponent_SetAtShrine, "SetAtShrine" }, // 3012871952
		{ &Z_Construct_UFunction_UDawnLightComponent_SetInDarkRegion, "SetInDarkRegion" }, // 1544515144
	};
	static_assert(UE_ARRAY_COUNT(FuncInfo) < 2048);
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<UDawnLightComponent>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
}; // struct Z_Construct_UClass_UDawnLightComponent_Statics

// ********** Begin Class UDawnLightComponent Property Definitions *********************************
const UECodeGen_Private::FMulticastDelegatePropertyParams Z_Construct_UClass_UDawnLightComponent_Statics::NewProp_OnLightLevelChanged = { "OnLightLevelChanged", nullptr, (EPropertyFlags)0x0010000010080000, UECodeGen_Private::EPropertyGenFlags::InlineMulticastDelegate, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UDawnLightComponent, OnLightLevelChanged), Z_Construct_UDelegateFunction_DawnBeyondDeath_OnLightLevelChanged__DelegateSignature, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_OnLightLevelChanged_MetaData), NewProp_OnLightLevelChanged_MetaData) }; // 4120916162
const UECodeGen_Private::FMulticastDelegatePropertyParams Z_Construct_UClass_UDawnLightComponent_Statics::NewProp_OnLightDepleted = { "OnLightDepleted", nullptr, (EPropertyFlags)0x0010000010080000, UECodeGen_Private::EPropertyGenFlags::InlineMulticastDelegate, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UDawnLightComponent, OnLightDepleted), Z_Construct_UDelegateFunction_DawnBeyondDeath_OnLightDepleted__DelegateSignature, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_OnLightDepleted_MetaData), NewProp_OnLightDepleted_MetaData) }; // 3911186794
const UECodeGen_Private::FMulticastDelegatePropertyParams Z_Construct_UClass_UDawnLightComponent_Statics::NewProp_OnLightRestored = { "OnLightRestored", nullptr, (EPropertyFlags)0x0010000010080000, UECodeGen_Private::EPropertyGenFlags::InlineMulticastDelegate, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UDawnLightComponent, OnLightRestored), Z_Construct_UDelegateFunction_DawnBeyondDeath_OnLightRestored__DelegateSignature, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_OnLightRestored_MetaData), NewProp_OnLightRestored_MetaData) }; // 1164084392
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UDawnLightComponent_Statics::NewProp_MaxLight = { "MaxLight", nullptr, (EPropertyFlags)0x0010000000000015, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UDawnLightComponent, MaxLight), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_MaxLight_MetaData), NewProp_MaxLight_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UDawnLightComponent_Statics::NewProp_DrainRateInDarkness = { "DrainRateInDarkness", nullptr, (EPropertyFlags)0x0010000000000015, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UDawnLightComponent, DrainRateInDarkness), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_DrainRateInDarkness_MetaData), NewProp_DrainRateInDarkness_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UDawnLightComponent_Statics::NewProp_RechargeRate = { "RechargeRate", nullptr, (EPropertyFlags)0x0010000000000015, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UDawnLightComponent, RechargeRate), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_RechargeRate_MetaData), NewProp_RechargeRate_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UDawnLightComponent_Statics::NewProp_RepelRadius = { "RepelRadius", nullptr, (EPropertyFlags)0x0010000000000015, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UDawnLightComponent, RepelRadius), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_RepelRadius_MetaData), NewProp_RepelRadius_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UDawnLightComponent_Statics::NewProp_CurrentLight = { "CurrentLight", nullptr, (EPropertyFlags)0x0010000000020015, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UDawnLightComponent, CurrentLight), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_CurrentLight_MetaData), NewProp_CurrentLight_MetaData) };
void Z_Construct_UClass_UDawnLightComponent_Statics::NewProp_bIsInDarkRegion_SetBit(void* Obj)
{
	((UDawnLightComponent*)Obj)->bIsInDarkRegion = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UClass_UDawnLightComponent_Statics::NewProp_bIsInDarkRegion = { "bIsInDarkRegion", nullptr, (EPropertyFlags)0x0010000000020015, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(UDawnLightComponent), &Z_Construct_UClass_UDawnLightComponent_Statics::NewProp_bIsInDarkRegion_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bIsInDarkRegion_MetaData), NewProp_bIsInDarkRegion_MetaData) };
void Z_Construct_UClass_UDawnLightComponent_Statics::NewProp_bIsAtShrine_SetBit(void* Obj)
{
	((UDawnLightComponent*)Obj)->bIsAtShrine = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UClass_UDawnLightComponent_Statics::NewProp_bIsAtShrine = { "bIsAtShrine", nullptr, (EPropertyFlags)0x0010000000020015, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(UDawnLightComponent), &Z_Construct_UClass_UDawnLightComponent_Statics::NewProp_bIsAtShrine_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bIsAtShrine_MetaData), NewProp_bIsAtShrine_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UClass_UDawnLightComponent_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UDawnLightComponent_Statics::NewProp_OnLightLevelChanged,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UDawnLightComponent_Statics::NewProp_OnLightDepleted,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UDawnLightComponent_Statics::NewProp_OnLightRestored,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UDawnLightComponent_Statics::NewProp_MaxLight,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UDawnLightComponent_Statics::NewProp_DrainRateInDarkness,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UDawnLightComponent_Statics::NewProp_RechargeRate,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UDawnLightComponent_Statics::NewProp_RepelRadius,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UDawnLightComponent_Statics::NewProp_CurrentLight,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UDawnLightComponent_Statics::NewProp_bIsInDarkRegion,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UDawnLightComponent_Statics::NewProp_bIsAtShrine,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_UDawnLightComponent_Statics::PropPointers) < 2048);
// ********** End Class UDawnLightComponent Property Definitions ***********************************
UObject* (*const Z_Construct_UClass_UDawnLightComponent_Statics::DependentSingletons[])() = {
	(UObject* (*)())Z_Construct_UClass_UActorComponent,
	(UObject* (*)())Z_Construct_UPackage__Script_DawnBeyondDeath,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_UDawnLightComponent_Statics::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams Z_Construct_UClass_UDawnLightComponent_Statics::ClassParams = {
	&UDawnLightComponent::StaticClass,
	"Engine",
	&StaticCppClassTypeInfo,
	DependentSingletons,
	FuncInfo,
	Z_Construct_UClass_UDawnLightComponent_Statics::PropPointers,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	UE_ARRAY_COUNT(FuncInfo),
	UE_ARRAY_COUNT(Z_Construct_UClass_UDawnLightComponent_Statics::PropPointers),
	0,
	0x00B000A4u,
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UClass_UDawnLightComponent_Statics::Class_MetaDataParams), Z_Construct_UClass_UDawnLightComponent_Statics::Class_MetaDataParams)
};
void UDawnLightComponent::StaticRegisterNativesUDawnLightComponent()
{
	UClass* Class = UDawnLightComponent::StaticClass();
	FNativeFunctionRegistrar::RegisterFunctions(Class, MakeConstArrayView(Z_Construct_UClass_UDawnLightComponent_Statics::Funcs));
}
UClass* Z_Construct_UClass_UDawnLightComponent()
{
	if (!Z_Registration_Info_UClass_UDawnLightComponent.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_UDawnLightComponent.OuterSingleton, Z_Construct_UClass_UDawnLightComponent_Statics::ClassParams);
	}
	return Z_Registration_Info_UClass_UDawnLightComponent.OuterSingleton;
}
DEFINE_VTABLE_PTR_HELPER_CTOR_NS(, UDawnLightComponent);
UDawnLightComponent::~UDawnLightComponent() {}
// ********** End Class UDawnLightComponent ********************************************************

// ********** Begin Registration *******************************************************************
struct Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_DawnLightComponent_h__Script_DawnBeyondDeath_Statics
{
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_UDawnLightComponent, UDawnLightComponent::StaticClass, TEXT("UDawnLightComponent"), &Z_Registration_Info_UClass_UDawnLightComponent, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(UDawnLightComponent), 1959087987U) },
	};
}; // Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_DawnLightComponent_h__Script_DawnBeyondDeath_Statics 
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_DawnLightComponent_h__Script_DawnBeyondDeath_537971334{
	TEXT("/Script/DawnBeyondDeath"),
	Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_DawnLightComponent_h__Script_DawnBeyondDeath_Statics::ClassInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_DawnLightComponent_h__Script_DawnBeyondDeath_Statics::ClassInfo),
	nullptr, 0,
	nullptr, 0,
};
// ********** End Registration *********************************************************************

PRAGMA_ENABLE_DEPRECATION_WARNINGS
