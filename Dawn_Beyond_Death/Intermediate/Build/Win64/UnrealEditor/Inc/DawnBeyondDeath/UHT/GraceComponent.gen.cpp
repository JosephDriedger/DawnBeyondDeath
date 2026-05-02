// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "GraceComponent.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
static_assert(!UE_WITH_CONSTINIT_UOBJECT, "This generated code can only be compiled with !UE_WITH_CONSTINIT_OBJECT");
void EmptyLinkFunctionForGeneratedCodeGraceComponent() {}

// ********** Begin Cross Module References ********************************************************
DAWNBEYONDDEATH_API UClass* Z_Construct_UClass_UGraceComponent();
DAWNBEYONDDEATH_API UClass* Z_Construct_UClass_UGraceComponent_NoRegister();
DAWNBEYONDDEATH_API UFunction* Z_Construct_UDelegateFunction_DawnBeyondDeath_OnGraceChanged__DelegateSignature();
DAWNBEYONDDEATH_API UFunction* Z_Construct_UDelegateFunction_DawnBeyondDeath_OnGraceLost__DelegateSignature();
DAWNBEYONDDEATH_API UFunction* Z_Construct_UDelegateFunction_DawnBeyondDeath_OnGraceMaxReached__DelegateSignature();
ENGINE_API UClass* Z_Construct_UClass_UActorComponent();
UPackage* Z_Construct_UPackage__Script_DawnBeyondDeath();
// ********** End Cross Module References **********************************************************

// ********** Begin Delegate FOnGraceChanged *******************************************************
struct Z_Construct_UDelegateFunction_DawnBeyondDeath_OnGraceChanged__DelegateSignature_Statics
{
	struct _Script_DawnBeyondDeath_eventOnGraceChanged_Parms
	{
		float NewGrace;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "Components/GraceComponent.h" },
	};
#endif // WITH_METADATA

// ********** Begin Delegate FOnGraceChanged constinit property declarations ***********************
	static const UECodeGen_Private::FFloatPropertyParams NewProp_NewGrace;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Delegate FOnGraceChanged constinit property declarations *************************
	static const UECodeGen_Private::FDelegateFunctionParams FuncParams;
};

// ********** Begin Delegate FOnGraceChanged Property Definitions **********************************
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UDelegateFunction_DawnBeyondDeath_OnGraceChanged__DelegateSignature_Statics::NewProp_NewGrace = { "NewGrace", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(_Script_DawnBeyondDeath_eventOnGraceChanged_Parms, NewGrace), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UDelegateFunction_DawnBeyondDeath_OnGraceChanged__DelegateSignature_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UDelegateFunction_DawnBeyondDeath_OnGraceChanged__DelegateSignature_Statics::NewProp_NewGrace,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UDelegateFunction_DawnBeyondDeath_OnGraceChanged__DelegateSignature_Statics::PropPointers) < 2048);
// ********** End Delegate FOnGraceChanged Property Definitions ************************************
const UECodeGen_Private::FDelegateFunctionParams Z_Construct_UDelegateFunction_DawnBeyondDeath_OnGraceChanged__DelegateSignature_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UPackage__Script_DawnBeyondDeath, nullptr, "OnGraceChanged__DelegateSignature", 	Z_Construct_UDelegateFunction_DawnBeyondDeath_OnGraceChanged__DelegateSignature_Statics::PropPointers, 
	UE_ARRAY_COUNT(Z_Construct_UDelegateFunction_DawnBeyondDeath_OnGraceChanged__DelegateSignature_Statics::PropPointers), 
sizeof(Z_Construct_UDelegateFunction_DawnBeyondDeath_OnGraceChanged__DelegateSignature_Statics::_Script_DawnBeyondDeath_eventOnGraceChanged_Parms),
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00130000, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UDelegateFunction_DawnBeyondDeath_OnGraceChanged__DelegateSignature_Statics::Function_MetaDataParams), Z_Construct_UDelegateFunction_DawnBeyondDeath_OnGraceChanged__DelegateSignature_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UDelegateFunction_DawnBeyondDeath_OnGraceChanged__DelegateSignature_Statics::_Script_DawnBeyondDeath_eventOnGraceChanged_Parms) < MAX_uint16);
UFunction* Z_Construct_UDelegateFunction_DawnBeyondDeath_OnGraceChanged__DelegateSignature()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUDelegateFunction(&ReturnFunction, Z_Construct_UDelegateFunction_DawnBeyondDeath_OnGraceChanged__DelegateSignature_Statics::FuncParams);
	}
	return ReturnFunction;
}
void FOnGraceChanged_DelegateWrapper(const FMulticastScriptDelegate& OnGraceChanged, float NewGrace)
{
	struct _Script_DawnBeyondDeath_eventOnGraceChanged_Parms
	{
		float NewGrace;
	};
	_Script_DawnBeyondDeath_eventOnGraceChanged_Parms Parms;
	Parms.NewGrace=NewGrace;
	OnGraceChanged.ProcessMulticastDelegate<UObject>(&Parms);
}
// ********** End Delegate FOnGraceChanged *********************************************************

// ********** Begin Delegate FOnGraceMaxReached ****************************************************
struct Z_Construct_UDelegateFunction_DawnBeyondDeath_OnGraceMaxReached__DelegateSignature_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "Components/GraceComponent.h" },
	};
#endif // WITH_METADATA

// ********** Begin Delegate FOnGraceMaxReached constinit property declarations ********************
// ********** End Delegate FOnGraceMaxReached constinit property declarations **********************
	static const UECodeGen_Private::FDelegateFunctionParams FuncParams;
};
const UECodeGen_Private::FDelegateFunctionParams Z_Construct_UDelegateFunction_DawnBeyondDeath_OnGraceMaxReached__DelegateSignature_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UPackage__Script_DawnBeyondDeath, nullptr, "OnGraceMaxReached__DelegateSignature", 	nullptr, 
	0, 
0,
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00130000, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UDelegateFunction_DawnBeyondDeath_OnGraceMaxReached__DelegateSignature_Statics::Function_MetaDataParams), Z_Construct_UDelegateFunction_DawnBeyondDeath_OnGraceMaxReached__DelegateSignature_Statics::Function_MetaDataParams)},  };
UFunction* Z_Construct_UDelegateFunction_DawnBeyondDeath_OnGraceMaxReached__DelegateSignature()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUDelegateFunction(&ReturnFunction, Z_Construct_UDelegateFunction_DawnBeyondDeath_OnGraceMaxReached__DelegateSignature_Statics::FuncParams);
	}
	return ReturnFunction;
}
void FOnGraceMaxReached_DelegateWrapper(const FMulticastScriptDelegate& OnGraceMaxReached)
{
	OnGraceMaxReached.ProcessMulticastDelegate<UObject>(NULL);
}
// ********** End Delegate FOnGraceMaxReached ******************************************************

// ********** Begin Delegate FOnGraceLost **********************************************************
struct Z_Construct_UDelegateFunction_DawnBeyondDeath_OnGraceLost__DelegateSignature_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "Components/GraceComponent.h" },
	};
#endif // WITH_METADATA

// ********** Begin Delegate FOnGraceLost constinit property declarations **************************
// ********** End Delegate FOnGraceLost constinit property declarations ****************************
	static const UECodeGen_Private::FDelegateFunctionParams FuncParams;
};
const UECodeGen_Private::FDelegateFunctionParams Z_Construct_UDelegateFunction_DawnBeyondDeath_OnGraceLost__DelegateSignature_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UPackage__Script_DawnBeyondDeath, nullptr, "OnGraceLost__DelegateSignature", 	nullptr, 
	0, 
0,
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00130000, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UDelegateFunction_DawnBeyondDeath_OnGraceLost__DelegateSignature_Statics::Function_MetaDataParams), Z_Construct_UDelegateFunction_DawnBeyondDeath_OnGraceLost__DelegateSignature_Statics::Function_MetaDataParams)},  };
UFunction* Z_Construct_UDelegateFunction_DawnBeyondDeath_OnGraceLost__DelegateSignature()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUDelegateFunction(&ReturnFunction, Z_Construct_UDelegateFunction_DawnBeyondDeath_OnGraceLost__DelegateSignature_Statics::FuncParams);
	}
	return ReturnFunction;
}
void FOnGraceLost_DelegateWrapper(const FMulticastScriptDelegate& OnGraceLost)
{
	OnGraceLost.ProcessMulticastDelegate<UObject>(NULL);
}
// ********** End Delegate FOnGraceLost ************************************************************

// ********** Begin Class UGraceComponent Function AddGrace ****************************************
struct Z_Construct_UFunction_UGraceComponent_AddGrace_Statics
{
	struct GraceComponent_eventAddGrace_Parms
	{
		float Amount;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Dawn|Grace" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Add grace (righteous act, shrine touch, mercy shown) */" },
#endif
		{ "ModuleRelativePath", "Components/GraceComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Add grace (righteous act, shrine touch, mercy shown)" },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Function AddGrace constinit property declarations ******************************
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Amount;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function AddGrace constinit property declarations ********************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function AddGrace Property Definitions *****************************************
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_UGraceComponent_AddGrace_Statics::NewProp_Amount = { "Amount", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(GraceComponent_eventAddGrace_Parms, Amount), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_UGraceComponent_AddGrace_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UGraceComponent_AddGrace_Statics::NewProp_Amount,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_UGraceComponent_AddGrace_Statics::PropPointers) < 2048);
// ********** End Function AddGrace Property Definitions *******************************************
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_UGraceComponent_AddGrace_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_UGraceComponent, nullptr, "AddGrace", 	Z_Construct_UFunction_UGraceComponent_AddGrace_Statics::PropPointers, 
	UE_ARRAY_COUNT(Z_Construct_UFunction_UGraceComponent_AddGrace_Statics::PropPointers), 
sizeof(Z_Construct_UFunction_UGraceComponent_AddGrace_Statics::GraceComponent_eventAddGrace_Parms),
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_UGraceComponent_AddGrace_Statics::Function_MetaDataParams), Z_Construct_UFunction_UGraceComponent_AddGrace_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_UGraceComponent_AddGrace_Statics::GraceComponent_eventAddGrace_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UGraceComponent_AddGrace()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_UGraceComponent_AddGrace_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(UGraceComponent::execAddGrace)
{
	P_GET_PROPERTY(FFloatProperty,Z_Param_Amount);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->AddGrace(Z_Param_Amount);
	P_NATIVE_END;
}
// ********** End Class UGraceComponent Function AddGrace ******************************************

// ********** Begin Class UGraceComponent Function AttemptResurrection *****************************
struct Z_Construct_UFunction_UGraceComponent_AttemptResurrection_Statics
{
	struct GraceComponent_eventAttemptResurrection_Parms
	{
		bool ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Dawn|Grace" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Attempt resurrection: spend return cost and return true if successful */" },
#endif
		{ "ModuleRelativePath", "Components/GraceComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Attempt resurrection: spend return cost and return true if successful" },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Function AttemptResurrection constinit property declarations *******************
	static void NewProp_ReturnValue_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function AttemptResurrection constinit property declarations *********************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function AttemptResurrection Property Definitions ******************************
void Z_Construct_UFunction_UGraceComponent_AttemptResurrection_Statics::NewProp_ReturnValue_SetBit(void* Obj)
{
	((GraceComponent_eventAttemptResurrection_Parms*)Obj)->ReturnValue = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UFunction_UGraceComponent_AttemptResurrection_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(GraceComponent_eventAttemptResurrection_Parms), &Z_Construct_UFunction_UGraceComponent_AttemptResurrection_Statics::NewProp_ReturnValue_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_UGraceComponent_AttemptResurrection_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UGraceComponent_AttemptResurrection_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_UGraceComponent_AttemptResurrection_Statics::PropPointers) < 2048);
// ********** End Function AttemptResurrection Property Definitions ********************************
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_UGraceComponent_AttemptResurrection_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_UGraceComponent, nullptr, "AttemptResurrection", 	Z_Construct_UFunction_UGraceComponent_AttemptResurrection_Statics::PropPointers, 
	UE_ARRAY_COUNT(Z_Construct_UFunction_UGraceComponent_AttemptResurrection_Statics::PropPointers), 
sizeof(Z_Construct_UFunction_UGraceComponent_AttemptResurrection_Statics::GraceComponent_eventAttemptResurrection_Parms),
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_UGraceComponent_AttemptResurrection_Statics::Function_MetaDataParams), Z_Construct_UFunction_UGraceComponent_AttemptResurrection_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_UGraceComponent_AttemptResurrection_Statics::GraceComponent_eventAttemptResurrection_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UGraceComponent_AttemptResurrection()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_UGraceComponent_AttemptResurrection_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(UGraceComponent::execAttemptResurrection)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	*(bool*)Z_Param__Result=P_THIS->AttemptResurrection();
	P_NATIVE_END;
}
// ********** End Class UGraceComponent Function AttemptResurrection *******************************

// ********** Begin Class UGraceComponent Function CanResurrect ************************************
struct Z_Construct_UFunction_UGraceComponent_CanResurrect_Statics
{
	struct GraceComponent_eventCanResurrect_Parms
	{
		bool ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Dawn|Grace" },
		{ "ModuleRelativePath", "Components/GraceComponent.h" },
	};
#endif // WITH_METADATA

// ********** Begin Function CanResurrect constinit property declarations **************************
	static void NewProp_ReturnValue_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function CanResurrect constinit property declarations ****************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function CanResurrect Property Definitions *************************************
void Z_Construct_UFunction_UGraceComponent_CanResurrect_Statics::NewProp_ReturnValue_SetBit(void* Obj)
{
	((GraceComponent_eventCanResurrect_Parms*)Obj)->ReturnValue = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UFunction_UGraceComponent_CanResurrect_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(GraceComponent_eventCanResurrect_Parms), &Z_Construct_UFunction_UGraceComponent_CanResurrect_Statics::NewProp_ReturnValue_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_UGraceComponent_CanResurrect_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UGraceComponent_CanResurrect_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_UGraceComponent_CanResurrect_Statics::PropPointers) < 2048);
// ********** End Function CanResurrect Property Definitions ***************************************
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_UGraceComponent_CanResurrect_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_UGraceComponent, nullptr, "CanResurrect", 	Z_Construct_UFunction_UGraceComponent_CanResurrect_Statics::PropPointers, 
	UE_ARRAY_COUNT(Z_Construct_UFunction_UGraceComponent_CanResurrect_Statics::PropPointers), 
sizeof(Z_Construct_UFunction_UGraceComponent_CanResurrect_Statics::GraceComponent_eventCanResurrect_Parms),
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x54020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_UGraceComponent_CanResurrect_Statics::Function_MetaDataParams), Z_Construct_UFunction_UGraceComponent_CanResurrect_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_UGraceComponent_CanResurrect_Statics::GraceComponent_eventCanResurrect_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UGraceComponent_CanResurrect()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_UGraceComponent_CanResurrect_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(UGraceComponent::execCanResurrect)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	*(bool*)Z_Param__Result=P_THIS->CanResurrect();
	P_NATIVE_END;
}
// ********** End Class UGraceComponent Function CanResurrect **************************************

// ********** Begin Class UGraceComponent Function GetGraceNormalized ******************************
struct Z_Construct_UFunction_UGraceComponent_GetGraceNormalized_Statics
{
	struct GraceComponent_eventGetGraceNormalized_Parms
	{
		float ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Dawn|Grace" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// \xe2\x94\x80\xe2\x94\x80 API \xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\n" },
#endif
		{ "ModuleRelativePath", "Components/GraceComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "\xe2\x94\x80\xe2\x94\x80 API \xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80" },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Function GetGraceNormalized constinit property declarations ********************
	static const UECodeGen_Private::FFloatPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function GetGraceNormalized constinit property declarations **********************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function GetGraceNormalized Property Definitions *******************************
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_UGraceComponent_GetGraceNormalized_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(GraceComponent_eventGetGraceNormalized_Parms, ReturnValue), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_UGraceComponent_GetGraceNormalized_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UGraceComponent_GetGraceNormalized_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_UGraceComponent_GetGraceNormalized_Statics::PropPointers) < 2048);
// ********** End Function GetGraceNormalized Property Definitions *********************************
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_UGraceComponent_GetGraceNormalized_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_UGraceComponent, nullptr, "GetGraceNormalized", 	Z_Construct_UFunction_UGraceComponent_GetGraceNormalized_Statics::PropPointers, 
	UE_ARRAY_COUNT(Z_Construct_UFunction_UGraceComponent_GetGraceNormalized_Statics::PropPointers), 
sizeof(Z_Construct_UFunction_UGraceComponent_GetGraceNormalized_Statics::GraceComponent_eventGetGraceNormalized_Parms),
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x54020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_UGraceComponent_GetGraceNormalized_Statics::Function_MetaDataParams), Z_Construct_UFunction_UGraceComponent_GetGraceNormalized_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_UGraceComponent_GetGraceNormalized_Statics::GraceComponent_eventGetGraceNormalized_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UGraceComponent_GetGraceNormalized()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_UGraceComponent_GetGraceNormalized_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(UGraceComponent::execGetGraceNormalized)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	*(float*)Z_Param__Result=P_THIS->GetGraceNormalized();
	P_NATIVE_END;
}
// ********** End Class UGraceComponent Function GetGraceNormalized ********************************

// ********** Begin Class UGraceComponent Function SpendGrace **************************************
struct Z_Construct_UFunction_UGraceComponent_SpendGrace_Statics
{
	struct GraceComponent_eventSpendGrace_Parms
	{
		float Amount;
		bool ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Dawn|Grace" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Spend grace. Returns false if insufficient. */" },
#endif
		{ "ModuleRelativePath", "Components/GraceComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Spend grace. Returns false if insufficient." },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Function SpendGrace constinit property declarations ****************************
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Amount;
	static void NewProp_ReturnValue_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function SpendGrace constinit property declarations ******************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function SpendGrace Property Definitions ***************************************
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_UGraceComponent_SpendGrace_Statics::NewProp_Amount = { "Amount", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(GraceComponent_eventSpendGrace_Parms, Amount), METADATA_PARAMS(0, nullptr) };
void Z_Construct_UFunction_UGraceComponent_SpendGrace_Statics::NewProp_ReturnValue_SetBit(void* Obj)
{
	((GraceComponent_eventSpendGrace_Parms*)Obj)->ReturnValue = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UFunction_UGraceComponent_SpendGrace_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(GraceComponent_eventSpendGrace_Parms), &Z_Construct_UFunction_UGraceComponent_SpendGrace_Statics::NewProp_ReturnValue_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_UGraceComponent_SpendGrace_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UGraceComponent_SpendGrace_Statics::NewProp_Amount,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UGraceComponent_SpendGrace_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_UGraceComponent_SpendGrace_Statics::PropPointers) < 2048);
// ********** End Function SpendGrace Property Definitions *****************************************
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_UGraceComponent_SpendGrace_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_UGraceComponent, nullptr, "SpendGrace", 	Z_Construct_UFunction_UGraceComponent_SpendGrace_Statics::PropPointers, 
	UE_ARRAY_COUNT(Z_Construct_UFunction_UGraceComponent_SpendGrace_Statics::PropPointers), 
sizeof(Z_Construct_UFunction_UGraceComponent_SpendGrace_Statics::GraceComponent_eventSpendGrace_Parms),
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_UGraceComponent_SpendGrace_Statics::Function_MetaDataParams), Z_Construct_UFunction_UGraceComponent_SpendGrace_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_UGraceComponent_SpendGrace_Statics::GraceComponent_eventSpendGrace_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UGraceComponent_SpendGrace()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_UGraceComponent_SpendGrace_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(UGraceComponent::execSpendGrace)
{
	P_GET_PROPERTY(FFloatProperty,Z_Param_Amount);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(bool*)Z_Param__Result=P_THIS->SpendGrace(Z_Param_Amount);
	P_NATIVE_END;
}
// ********** End Class UGraceComponent Function SpendGrace ****************************************

// ********** Begin Class UGraceComponent **********************************************************
FClassRegistrationInfo Z_Registration_Info_UClass_UGraceComponent;
UClass* UGraceComponent::GetPrivateStaticClass()
{
	using TClass = UGraceComponent;
	if (!Z_Registration_Info_UClass_UGraceComponent.InnerSingleton)
	{
		GetPrivateStaticClassBody(
			TClass::StaticPackage(),
			TEXT("GraceComponent"),
			Z_Registration_Info_UClass_UGraceComponent.InnerSingleton,
			StaticRegisterNativesUGraceComponent,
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
	return Z_Registration_Info_UClass_UGraceComponent.InnerSingleton;
}
UClass* Z_Construct_UClass_UGraceComponent_NoRegister()
{
	return UGraceComponent::GetPrivateStaticClass();
}
struct Z_Construct_UClass_UGraceComponent_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Class_MetaDataParams[] = {
		{ "BlueprintSpawnableComponent", "" },
		{ "ClassGroupNames", "DawnBeyondDeath" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * UGraceComponent\n * Grace is the spiritual currency of Dawn Beyond Death.\n * Accumulated through righteous acts, mercy, and completion of sacred tasks.\n * Spent to resist death (via DeathSystemComponent) or unlock divine abilities.\n * Losing all Grace in repeated failures deepens the weight of Repentance.\n */" },
#endif
		{ "IncludePath", "Components/GraceComponent.h" },
		{ "ModuleRelativePath", "Components/GraceComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "UGraceComponent\nGrace is the spiritual currency of Dawn Beyond Death.\nAccumulated through righteous acts, mercy, and completion of sacred tasks.\nSpent to resist death (via DeathSystemComponent) or unlock divine abilities.\nLosing all Grace in repeated failures deepens the weight of Repentance." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_OnGraceChanged_MetaData[] = {
		{ "Category", "Dawn|Grace" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// \xe2\x94\x80\xe2\x94\x80 Events \xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\n" },
#endif
		{ "ModuleRelativePath", "Components/GraceComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "\xe2\x94\x80\xe2\x94\x80 Events \xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_OnGraceMaxReached_MetaData[] = {
		{ "Category", "Dawn|Grace" },
		{ "ModuleRelativePath", "Components/GraceComponent.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_OnGraceLost_MetaData[] = {
		{ "Category", "Dawn|Grace" },
		{ "ModuleRelativePath", "Components/GraceComponent.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_MaxGrace_MetaData[] = {
		{ "Category", "Dawn|Grace" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// \xe2\x94\x80\xe2\x94\x80 Config \xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\n" },
#endif
		{ "ModuleRelativePath", "Components/GraceComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "\xe2\x94\x80\xe2\x94\x80 Config \xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_GraceCostForReturn_MetaData[] = {
		{ "Category", "Dawn|Grace" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Grace required to pull Auren back from the Liminal */" },
#endif
		{ "ModuleRelativePath", "Components/GraceComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Grace required to pull Auren back from the Liminal" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_CurrentGrace_MetaData[] = {
		{ "Category", "Dawn|Grace" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// \xe2\x94\x80\xe2\x94\x80 State \xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\n" },
#endif
		{ "ModuleRelativePath", "Components/GraceComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "\xe2\x94\x80\xe2\x94\x80 State \xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80" },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Class UGraceComponent constinit property declarations **************************
	static const UECodeGen_Private::FMulticastDelegatePropertyParams NewProp_OnGraceChanged;
	static const UECodeGen_Private::FMulticastDelegatePropertyParams NewProp_OnGraceMaxReached;
	static const UECodeGen_Private::FMulticastDelegatePropertyParams NewProp_OnGraceLost;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_MaxGrace;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_GraceCostForReturn;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_CurrentGrace;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Class UGraceComponent constinit property declarations ****************************
	static constexpr UE::CodeGen::FClassNativeFunction Funcs[] = {
		{ .NameUTF8 = UTF8TEXT("AddGrace"), .Pointer = &UGraceComponent::execAddGrace },
		{ .NameUTF8 = UTF8TEXT("AttemptResurrection"), .Pointer = &UGraceComponent::execAttemptResurrection },
		{ .NameUTF8 = UTF8TEXT("CanResurrect"), .Pointer = &UGraceComponent::execCanResurrect },
		{ .NameUTF8 = UTF8TEXT("GetGraceNormalized"), .Pointer = &UGraceComponent::execGetGraceNormalized },
		{ .NameUTF8 = UTF8TEXT("SpendGrace"), .Pointer = &UGraceComponent::execSpendGrace },
	};
	static UObject* (*const DependentSingletons[])();
	static constexpr FClassFunctionLinkInfo FuncInfo[] = {
		{ &Z_Construct_UFunction_UGraceComponent_AddGrace, "AddGrace" }, // 1710339472
		{ &Z_Construct_UFunction_UGraceComponent_AttemptResurrection, "AttemptResurrection" }, // 4136915314
		{ &Z_Construct_UFunction_UGraceComponent_CanResurrect, "CanResurrect" }, // 3697465834
		{ &Z_Construct_UFunction_UGraceComponent_GetGraceNormalized, "GetGraceNormalized" }, // 887771806
		{ &Z_Construct_UFunction_UGraceComponent_SpendGrace, "SpendGrace" }, // 2957944279
	};
	static_assert(UE_ARRAY_COUNT(FuncInfo) < 2048);
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<UGraceComponent>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
}; // struct Z_Construct_UClass_UGraceComponent_Statics

// ********** Begin Class UGraceComponent Property Definitions *************************************
const UECodeGen_Private::FMulticastDelegatePropertyParams Z_Construct_UClass_UGraceComponent_Statics::NewProp_OnGraceChanged = { "OnGraceChanged", nullptr, (EPropertyFlags)0x0010000010080000, UECodeGen_Private::EPropertyGenFlags::InlineMulticastDelegate, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UGraceComponent, OnGraceChanged), Z_Construct_UDelegateFunction_DawnBeyondDeath_OnGraceChanged__DelegateSignature, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_OnGraceChanged_MetaData), NewProp_OnGraceChanged_MetaData) }; // 788620488
const UECodeGen_Private::FMulticastDelegatePropertyParams Z_Construct_UClass_UGraceComponent_Statics::NewProp_OnGraceMaxReached = { "OnGraceMaxReached", nullptr, (EPropertyFlags)0x0010000010080000, UECodeGen_Private::EPropertyGenFlags::InlineMulticastDelegate, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UGraceComponent, OnGraceMaxReached), Z_Construct_UDelegateFunction_DawnBeyondDeath_OnGraceMaxReached__DelegateSignature, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_OnGraceMaxReached_MetaData), NewProp_OnGraceMaxReached_MetaData) }; // 2516344270
const UECodeGen_Private::FMulticastDelegatePropertyParams Z_Construct_UClass_UGraceComponent_Statics::NewProp_OnGraceLost = { "OnGraceLost", nullptr, (EPropertyFlags)0x0010000010080000, UECodeGen_Private::EPropertyGenFlags::InlineMulticastDelegate, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UGraceComponent, OnGraceLost), Z_Construct_UDelegateFunction_DawnBeyondDeath_OnGraceLost__DelegateSignature, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_OnGraceLost_MetaData), NewProp_OnGraceLost_MetaData) }; // 1254261691
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UGraceComponent_Statics::NewProp_MaxGrace = { "MaxGrace", nullptr, (EPropertyFlags)0x0010000000000015, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UGraceComponent, MaxGrace), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_MaxGrace_MetaData), NewProp_MaxGrace_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UGraceComponent_Statics::NewProp_GraceCostForReturn = { "GraceCostForReturn", nullptr, (EPropertyFlags)0x0010000000000015, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UGraceComponent, GraceCostForReturn), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_GraceCostForReturn_MetaData), NewProp_GraceCostForReturn_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UGraceComponent_Statics::NewProp_CurrentGrace = { "CurrentGrace", nullptr, (EPropertyFlags)0x0010000000020015, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UGraceComponent, CurrentGrace), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_CurrentGrace_MetaData), NewProp_CurrentGrace_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UClass_UGraceComponent_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UGraceComponent_Statics::NewProp_OnGraceChanged,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UGraceComponent_Statics::NewProp_OnGraceMaxReached,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UGraceComponent_Statics::NewProp_OnGraceLost,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UGraceComponent_Statics::NewProp_MaxGrace,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UGraceComponent_Statics::NewProp_GraceCostForReturn,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UGraceComponent_Statics::NewProp_CurrentGrace,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_UGraceComponent_Statics::PropPointers) < 2048);
// ********** End Class UGraceComponent Property Definitions ***************************************
UObject* (*const Z_Construct_UClass_UGraceComponent_Statics::DependentSingletons[])() = {
	(UObject* (*)())Z_Construct_UClass_UActorComponent,
	(UObject* (*)())Z_Construct_UPackage__Script_DawnBeyondDeath,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_UGraceComponent_Statics::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams Z_Construct_UClass_UGraceComponent_Statics::ClassParams = {
	&UGraceComponent::StaticClass,
	"Engine",
	&StaticCppClassTypeInfo,
	DependentSingletons,
	FuncInfo,
	Z_Construct_UClass_UGraceComponent_Statics::PropPointers,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	UE_ARRAY_COUNT(FuncInfo),
	UE_ARRAY_COUNT(Z_Construct_UClass_UGraceComponent_Statics::PropPointers),
	0,
	0x00B000A4u,
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UClass_UGraceComponent_Statics::Class_MetaDataParams), Z_Construct_UClass_UGraceComponent_Statics::Class_MetaDataParams)
};
void UGraceComponent::StaticRegisterNativesUGraceComponent()
{
	UClass* Class = UGraceComponent::StaticClass();
	FNativeFunctionRegistrar::RegisterFunctions(Class, MakeConstArrayView(Z_Construct_UClass_UGraceComponent_Statics::Funcs));
}
UClass* Z_Construct_UClass_UGraceComponent()
{
	if (!Z_Registration_Info_UClass_UGraceComponent.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_UGraceComponent.OuterSingleton, Z_Construct_UClass_UGraceComponent_Statics::ClassParams);
	}
	return Z_Registration_Info_UClass_UGraceComponent.OuterSingleton;
}
DEFINE_VTABLE_PTR_HELPER_CTOR_NS(, UGraceComponent);
UGraceComponent::~UGraceComponent() {}
// ********** End Class UGraceComponent ************************************************************

// ********** Begin Registration *******************************************************************
struct Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_GraceComponent_h__Script_DawnBeyondDeath_Statics
{
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_UGraceComponent, UGraceComponent::StaticClass, TEXT("UGraceComponent"), &Z_Registration_Info_UClass_UGraceComponent, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(UGraceComponent), 3604115454U) },
	};
}; // Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_GraceComponent_h__Script_DawnBeyondDeath_Statics 
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_GraceComponent_h__Script_DawnBeyondDeath_361848868{
	TEXT("/Script/DawnBeyondDeath"),
	Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_GraceComponent_h__Script_DawnBeyondDeath_Statics::ClassInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_GraceComponent_h__Script_DawnBeyondDeath_Statics::ClassInfo),
	nullptr, 0,
	nullptr, 0,
};
// ********** End Registration *********************************************************************

PRAGMA_ENABLE_DEPRECATION_WARNINGS
