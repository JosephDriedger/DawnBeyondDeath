// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "RepentanceComponent.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
static_assert(!UE_WITH_CONSTINIT_UOBJECT, "This generated code can only be compiled with !UE_WITH_CONSTINIT_OBJECT");
void EmptyLinkFunctionForGeneratedCodeRepentanceComponent() {}

// ********** Begin Cross Module References ********************************************************
DAWNBEYONDDEATH_API UClass* Z_Construct_UClass_URepentanceComponent();
DAWNBEYONDDEATH_API UClass* Z_Construct_UClass_URepentanceComponent_NoRegister();
DAWNBEYONDDEATH_API UEnum* Z_Construct_UEnum_DawnBeyondDeath_ERepentanceLevel();
DAWNBEYONDDEATH_API UFunction* Z_Construct_UDelegateFunction_DawnBeyondDeath_OnRepentanceLevelChanged__DelegateSignature();
DAWNBEYONDDEATH_API UFunction* Z_Construct_UDelegateFunction_DawnBeyondDeath_OnRepentanceResolved__DelegateSignature();
ENGINE_API UClass* Z_Construct_UClass_UActorComponent();
UPackage* Z_Construct_UPackage__Script_DawnBeyondDeath();
// ********** End Cross Module References **********************************************************

// ********** Begin Enum ERepentanceLevel **********************************************************
static FEnumRegistrationInfo Z_Registration_Info_UEnum_ERepentanceLevel;
static UEnum* ERepentanceLevel_StaticEnum()
{
	if (!Z_Registration_Info_UEnum_ERepentanceLevel.OuterSingleton)
	{
		Z_Registration_Info_UEnum_ERepentanceLevel.OuterSingleton = GetStaticEnum(Z_Construct_UEnum_DawnBeyondDeath_ERepentanceLevel, (UObject*)Z_Construct_UPackage__Script_DawnBeyondDeath(), TEXT("ERepentanceLevel"));
	}
	return Z_Registration_Info_UEnum_ERepentanceLevel.OuterSingleton;
}
template<> DAWNBEYONDDEATH_NON_ATTRIBUTED_API UEnum* StaticEnum<ERepentanceLevel>()
{
	return ERepentanceLevel_StaticEnum();
}
struct Z_Construct_UEnum_DawnBeyondDeath_ERepentanceLevel_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Enum_MetaDataParams[] = {
		{ "BlueprintType", "true" },
		{ "Breaking.Comment", "// Significant world consequences\n" },
		{ "Breaking.DisplayName", "Breaking" },
		{ "Breaking.Name", "ERepentanceLevel::Breaking" },
		{ "Breaking.ToolTip", "Significant world consequences" },
		{ "Heavy.Comment", "// Enemies grow stronger, light drains faster\n" },
		{ "Heavy.DisplayName", "Heavy" },
		{ "Heavy.Name", "ERepentanceLevel::Heavy" },
		{ "Heavy.ToolTip", "Enemies grow stronger, light drains faster" },
		{ "Light.DisplayName", "Light" },
		{ "Light.Name", "ERepentanceLevel::Light" },
		{ "Moderate.Comment", "// Minor burden \xe2\x80\x94 world dims slightly\n" },
		{ "Moderate.DisplayName", "Moderate" },
		{ "Moderate.Name", "ERepentanceLevel::Moderate" },
		{ "Moderate.ToolTip", "Minor burden \xe2\x80\x94 world dims slightly" },
		{ "ModuleRelativePath", "Components/RepentanceComponent.h" },
		{ "None.DisplayName", "None" },
		{ "None.Name", "ERepentanceLevel::None" },
	};
#endif // WITH_METADATA
	static constexpr UECodeGen_Private::FEnumeratorParam Enumerators[] = {
		{ "ERepentanceLevel::None", (int64)ERepentanceLevel::None },
		{ "ERepentanceLevel::Light", (int64)ERepentanceLevel::Light },
		{ "ERepentanceLevel::Moderate", (int64)ERepentanceLevel::Moderate },
		{ "ERepentanceLevel::Heavy", (int64)ERepentanceLevel::Heavy },
		{ "ERepentanceLevel::Breaking", (int64)ERepentanceLevel::Breaking },
	};
	static const UECodeGen_Private::FEnumParams EnumParams;
}; // struct Z_Construct_UEnum_DawnBeyondDeath_ERepentanceLevel_Statics 
const UECodeGen_Private::FEnumParams Z_Construct_UEnum_DawnBeyondDeath_ERepentanceLevel_Statics::EnumParams = {
	(UObject*(*)())Z_Construct_UPackage__Script_DawnBeyondDeath,
	nullptr,
	"ERepentanceLevel",
	"ERepentanceLevel",
	Z_Construct_UEnum_DawnBeyondDeath_ERepentanceLevel_Statics::Enumerators,
	RF_Public|RF_Transient|RF_MarkAsNative,
	UE_ARRAY_COUNT(Z_Construct_UEnum_DawnBeyondDeath_ERepentanceLevel_Statics::Enumerators),
	EEnumFlags::None,
	(uint8)UEnum::ECppForm::EnumClass,
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UEnum_DawnBeyondDeath_ERepentanceLevel_Statics::Enum_MetaDataParams), Z_Construct_UEnum_DawnBeyondDeath_ERepentanceLevel_Statics::Enum_MetaDataParams)
};
UEnum* Z_Construct_UEnum_DawnBeyondDeath_ERepentanceLevel()
{
	if (!Z_Registration_Info_UEnum_ERepentanceLevel.InnerSingleton)
	{
		UECodeGen_Private::ConstructUEnum(Z_Registration_Info_UEnum_ERepentanceLevel.InnerSingleton, Z_Construct_UEnum_DawnBeyondDeath_ERepentanceLevel_Statics::EnumParams);
	}
	return Z_Registration_Info_UEnum_ERepentanceLevel.InnerSingleton;
}
// ********** End Enum ERepentanceLevel ************************************************************

// ********** Begin Delegate FOnRepentanceLevelChanged *********************************************
struct Z_Construct_UDelegateFunction_DawnBeyondDeath_OnRepentanceLevelChanged__DelegateSignature_Statics
{
	struct _Script_DawnBeyondDeath_eventOnRepentanceLevelChanged_Parms
	{
		ERepentanceLevel NewLevel;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "Components/RepentanceComponent.h" },
	};
#endif // WITH_METADATA

// ********** Begin Delegate FOnRepentanceLevelChanged constinit property declarations *************
	static const UECodeGen_Private::FBytePropertyParams NewProp_NewLevel_Underlying;
	static const UECodeGen_Private::FEnumPropertyParams NewProp_NewLevel;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Delegate FOnRepentanceLevelChanged constinit property declarations ***************
	static const UECodeGen_Private::FDelegateFunctionParams FuncParams;
};

// ********** Begin Delegate FOnRepentanceLevelChanged Property Definitions ************************
const UECodeGen_Private::FBytePropertyParams Z_Construct_UDelegateFunction_DawnBeyondDeath_OnRepentanceLevelChanged__DelegateSignature_Statics::NewProp_NewLevel_Underlying = { "UnderlyingType", nullptr, (EPropertyFlags)0x0000000000000000, UECodeGen_Private::EPropertyGenFlags::Byte, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, 0, nullptr, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FEnumPropertyParams Z_Construct_UDelegateFunction_DawnBeyondDeath_OnRepentanceLevelChanged__DelegateSignature_Statics::NewProp_NewLevel = { "NewLevel", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Enum, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(_Script_DawnBeyondDeath_eventOnRepentanceLevelChanged_Parms, NewLevel), Z_Construct_UEnum_DawnBeyondDeath_ERepentanceLevel, METADATA_PARAMS(0, nullptr) }; // 540418402
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UDelegateFunction_DawnBeyondDeath_OnRepentanceLevelChanged__DelegateSignature_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UDelegateFunction_DawnBeyondDeath_OnRepentanceLevelChanged__DelegateSignature_Statics::NewProp_NewLevel_Underlying,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UDelegateFunction_DawnBeyondDeath_OnRepentanceLevelChanged__DelegateSignature_Statics::NewProp_NewLevel,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UDelegateFunction_DawnBeyondDeath_OnRepentanceLevelChanged__DelegateSignature_Statics::PropPointers) < 2048);
// ********** End Delegate FOnRepentanceLevelChanged Property Definitions **************************
const UECodeGen_Private::FDelegateFunctionParams Z_Construct_UDelegateFunction_DawnBeyondDeath_OnRepentanceLevelChanged__DelegateSignature_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UPackage__Script_DawnBeyondDeath, nullptr, "OnRepentanceLevelChanged__DelegateSignature", 	Z_Construct_UDelegateFunction_DawnBeyondDeath_OnRepentanceLevelChanged__DelegateSignature_Statics::PropPointers, 
	UE_ARRAY_COUNT(Z_Construct_UDelegateFunction_DawnBeyondDeath_OnRepentanceLevelChanged__DelegateSignature_Statics::PropPointers), 
sizeof(Z_Construct_UDelegateFunction_DawnBeyondDeath_OnRepentanceLevelChanged__DelegateSignature_Statics::_Script_DawnBeyondDeath_eventOnRepentanceLevelChanged_Parms),
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00130000, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UDelegateFunction_DawnBeyondDeath_OnRepentanceLevelChanged__DelegateSignature_Statics::Function_MetaDataParams), Z_Construct_UDelegateFunction_DawnBeyondDeath_OnRepentanceLevelChanged__DelegateSignature_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UDelegateFunction_DawnBeyondDeath_OnRepentanceLevelChanged__DelegateSignature_Statics::_Script_DawnBeyondDeath_eventOnRepentanceLevelChanged_Parms) < MAX_uint16);
UFunction* Z_Construct_UDelegateFunction_DawnBeyondDeath_OnRepentanceLevelChanged__DelegateSignature()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUDelegateFunction(&ReturnFunction, Z_Construct_UDelegateFunction_DawnBeyondDeath_OnRepentanceLevelChanged__DelegateSignature_Statics::FuncParams);
	}
	return ReturnFunction;
}
void FOnRepentanceLevelChanged_DelegateWrapper(const FMulticastScriptDelegate& OnRepentanceLevelChanged, ERepentanceLevel NewLevel)
{
	struct _Script_DawnBeyondDeath_eventOnRepentanceLevelChanged_Parms
	{
		ERepentanceLevel NewLevel;
	};
	_Script_DawnBeyondDeath_eventOnRepentanceLevelChanged_Parms Parms;
	Parms.NewLevel=NewLevel;
	OnRepentanceLevelChanged.ProcessMulticastDelegate<UObject>(&Parms);
}
// ********** End Delegate FOnRepentanceLevelChanged ***********************************************

// ********** Begin Delegate FOnRepentanceResolved *************************************************
struct Z_Construct_UDelegateFunction_DawnBeyondDeath_OnRepentanceResolved__DelegateSignature_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "Components/RepentanceComponent.h" },
	};
#endif // WITH_METADATA

// ********** Begin Delegate FOnRepentanceResolved constinit property declarations *****************
// ********** End Delegate FOnRepentanceResolved constinit property declarations *******************
	static const UECodeGen_Private::FDelegateFunctionParams FuncParams;
};
const UECodeGen_Private::FDelegateFunctionParams Z_Construct_UDelegateFunction_DawnBeyondDeath_OnRepentanceResolved__DelegateSignature_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UPackage__Script_DawnBeyondDeath, nullptr, "OnRepentanceResolved__DelegateSignature", 	nullptr, 
	0, 
0,
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00130000, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UDelegateFunction_DawnBeyondDeath_OnRepentanceResolved__DelegateSignature_Statics::Function_MetaDataParams), Z_Construct_UDelegateFunction_DawnBeyondDeath_OnRepentanceResolved__DelegateSignature_Statics::Function_MetaDataParams)},  };
UFunction* Z_Construct_UDelegateFunction_DawnBeyondDeath_OnRepentanceResolved__DelegateSignature()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUDelegateFunction(&ReturnFunction, Z_Construct_UDelegateFunction_DawnBeyondDeath_OnRepentanceResolved__DelegateSignature_Statics::FuncParams);
	}
	return ReturnFunction;
}
void FOnRepentanceResolved_DelegateWrapper(const FMulticastScriptDelegate& OnRepentanceResolved)
{
	OnRepentanceResolved.ProcessMulticastDelegate<UObject>(NULL);
}
// ********** End Delegate FOnRepentanceResolved ***************************************************

// ********** Begin Class URepentanceComponent Function AddRepentance ******************************
struct Z_Construct_UFunction_URepentanceComponent_AddRepentance_Statics
{
	struct RepentanceComponent_eventAddRepentance_Parms
	{
		float Amount;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Dawn|Repentance" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Add repentance weight (called on death, failure, corrupt choice) */" },
#endif
		{ "ModuleRelativePath", "Components/RepentanceComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Add repentance weight (called on death, failure, corrupt choice)" },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Function AddRepentance constinit property declarations *************************
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Amount;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function AddRepentance constinit property declarations ***************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function AddRepentance Property Definitions ************************************
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_URepentanceComponent_AddRepentance_Statics::NewProp_Amount = { "Amount", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(RepentanceComponent_eventAddRepentance_Parms, Amount), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_URepentanceComponent_AddRepentance_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_URepentanceComponent_AddRepentance_Statics::NewProp_Amount,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_URepentanceComponent_AddRepentance_Statics::PropPointers) < 2048);
// ********** End Function AddRepentance Property Definitions **************************************
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_URepentanceComponent_AddRepentance_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_URepentanceComponent, nullptr, "AddRepentance", 	Z_Construct_UFunction_URepentanceComponent_AddRepentance_Statics::PropPointers, 
	UE_ARRAY_COUNT(Z_Construct_UFunction_URepentanceComponent_AddRepentance_Statics::PropPointers), 
sizeof(Z_Construct_UFunction_URepentanceComponent_AddRepentance_Statics::RepentanceComponent_eventAddRepentance_Parms),
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_URepentanceComponent_AddRepentance_Statics::Function_MetaDataParams), Z_Construct_UFunction_URepentanceComponent_AddRepentance_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_URepentanceComponent_AddRepentance_Statics::RepentanceComponent_eventAddRepentance_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_URepentanceComponent_AddRepentance()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_URepentanceComponent_AddRepentance_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(URepentanceComponent::execAddRepentance)
{
	P_GET_PROPERTY(FFloatProperty,Z_Param_Amount);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->AddRepentance(Z_Param_Amount);
	P_NATIVE_END;
}
// ********** End Class URepentanceComponent Function AddRepentance ********************************

// ********** Begin Class URepentanceComponent Function FullResolution *****************************
struct Z_Construct_UFunction_URepentanceComponent_FullResolution_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Dawn|Repentance" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Fully clear repentance (major story beat resolution) */" },
#endif
		{ "ModuleRelativePath", "Components/RepentanceComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Fully clear repentance (major story beat resolution)" },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Function FullResolution constinit property declarations ************************
// ********** End Function FullResolution constinit property declarations **************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_URepentanceComponent_FullResolution_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_URepentanceComponent, nullptr, "FullResolution", 	nullptr, 
	0, 
0,
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_URepentanceComponent_FullResolution_Statics::Function_MetaDataParams), Z_Construct_UFunction_URepentanceComponent_FullResolution_Statics::Function_MetaDataParams)},  };
UFunction* Z_Construct_UFunction_URepentanceComponent_FullResolution()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_URepentanceComponent_FullResolution_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(URepentanceComponent::execFullResolution)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->FullResolution();
	P_NATIVE_END;
}
// ********** End Class URepentanceComponent Function FullResolution *******************************

// ********** Begin Class URepentanceComponent Function GetRepentanceNormalized ********************
struct Z_Construct_UFunction_URepentanceComponent_GetRepentanceNormalized_Statics
{
	struct RepentanceComponent_eventGetRepentanceNormalized_Parms
	{
		float ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Dawn|Repentance" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// \xe2\x94\x80\xe2\x94\x80 API \xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\n" },
#endif
		{ "ModuleRelativePath", "Components/RepentanceComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "\xe2\x94\x80\xe2\x94\x80 API \xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80" },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Function GetRepentanceNormalized constinit property declarations ***************
	static const UECodeGen_Private::FFloatPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function GetRepentanceNormalized constinit property declarations *****************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function GetRepentanceNormalized Property Definitions **************************
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_URepentanceComponent_GetRepentanceNormalized_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(RepentanceComponent_eventGetRepentanceNormalized_Parms, ReturnValue), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_URepentanceComponent_GetRepentanceNormalized_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_URepentanceComponent_GetRepentanceNormalized_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_URepentanceComponent_GetRepentanceNormalized_Statics::PropPointers) < 2048);
// ********** End Function GetRepentanceNormalized Property Definitions ****************************
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_URepentanceComponent_GetRepentanceNormalized_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_URepentanceComponent, nullptr, "GetRepentanceNormalized", 	Z_Construct_UFunction_URepentanceComponent_GetRepentanceNormalized_Statics::PropPointers, 
	UE_ARRAY_COUNT(Z_Construct_UFunction_URepentanceComponent_GetRepentanceNormalized_Statics::PropPointers), 
sizeof(Z_Construct_UFunction_URepentanceComponent_GetRepentanceNormalized_Statics::RepentanceComponent_eventGetRepentanceNormalized_Parms),
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x54020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_URepentanceComponent_GetRepentanceNormalized_Statics::Function_MetaDataParams), Z_Construct_UFunction_URepentanceComponent_GetRepentanceNormalized_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_URepentanceComponent_GetRepentanceNormalized_Statics::RepentanceComponent_eventGetRepentanceNormalized_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_URepentanceComponent_GetRepentanceNormalized()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_URepentanceComponent_GetRepentanceNormalized_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(URepentanceComponent::execGetRepentanceNormalized)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	*(float*)Z_Param__Result=P_THIS->GetRepentanceNormalized();
	P_NATIVE_END;
}
// ********** End Class URepentanceComponent Function GetRepentanceNormalized **********************

// ********** Begin Class URepentanceComponent Function ResolveRepentance **************************
struct Z_Construct_UFunction_URepentanceComponent_ResolveRepentance_Statics
{
	struct RepentanceComponent_eventResolveRepentance_Parms
	{
		float Amount;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Dawn|Repentance" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Reduce repentance (prayer, sacrifice, righteous act) */" },
#endif
		{ "ModuleRelativePath", "Components/RepentanceComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Reduce repentance (prayer, sacrifice, righteous act)" },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Function ResolveRepentance constinit property declarations *********************
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Amount;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function ResolveRepentance constinit property declarations ***********************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function ResolveRepentance Property Definitions ********************************
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_URepentanceComponent_ResolveRepentance_Statics::NewProp_Amount = { "Amount", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(RepentanceComponent_eventResolveRepentance_Parms, Amount), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_URepentanceComponent_ResolveRepentance_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_URepentanceComponent_ResolveRepentance_Statics::NewProp_Amount,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_URepentanceComponent_ResolveRepentance_Statics::PropPointers) < 2048);
// ********** End Function ResolveRepentance Property Definitions **********************************
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_URepentanceComponent_ResolveRepentance_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_URepentanceComponent, nullptr, "ResolveRepentance", 	Z_Construct_UFunction_URepentanceComponent_ResolveRepentance_Statics::PropPointers, 
	UE_ARRAY_COUNT(Z_Construct_UFunction_URepentanceComponent_ResolveRepentance_Statics::PropPointers), 
sizeof(Z_Construct_UFunction_URepentanceComponent_ResolveRepentance_Statics::RepentanceComponent_eventResolveRepentance_Parms),
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_URepentanceComponent_ResolveRepentance_Statics::Function_MetaDataParams), Z_Construct_UFunction_URepentanceComponent_ResolveRepentance_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_URepentanceComponent_ResolveRepentance_Statics::RepentanceComponent_eventResolveRepentance_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_URepentanceComponent_ResolveRepentance()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_URepentanceComponent_ResolveRepentance_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(URepentanceComponent::execResolveRepentance)
{
	P_GET_PROPERTY(FFloatProperty,Z_Param_Amount);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->ResolveRepentance(Z_Param_Amount);
	P_NATIVE_END;
}
// ********** End Class URepentanceComponent Function ResolveRepentance ****************************

// ********** Begin Class URepentanceComponent *****************************************************
FClassRegistrationInfo Z_Registration_Info_UClass_URepentanceComponent;
UClass* URepentanceComponent::GetPrivateStaticClass()
{
	using TClass = URepentanceComponent;
	if (!Z_Registration_Info_UClass_URepentanceComponent.InnerSingleton)
	{
		GetPrivateStaticClassBody(
			TClass::StaticPackage(),
			TEXT("RepentanceComponent"),
			Z_Registration_Info_UClass_URepentanceComponent.InnerSingleton,
			StaticRegisterNativesURepentanceComponent,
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
	return Z_Registration_Info_UClass_URepentanceComponent.InnerSingleton;
}
UClass* Z_Construct_UClass_URepentanceComponent_NoRegister()
{
	return URepentanceComponent::GetPrivateStaticClass();
}
struct Z_Construct_UClass_URepentanceComponent_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Class_MetaDataParams[] = {
		{ "BlueprintSpawnableComponent", "" },
		{ "ClassGroupNames", "DawnBeyondDeath" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * URepentanceComponent\n * Tracks the weight of Auren's failures and choices.\n * As Repentance grows, the world darkens and enemies become more aggressive.\n * Repentance is resolved through acts of courage, sacrifice, or prayer at sacred sites.\n */" },
#endif
		{ "IncludePath", "Components/RepentanceComponent.h" },
		{ "ModuleRelativePath", "Components/RepentanceComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "URepentanceComponent\nTracks the weight of Auren's failures and choices.\nAs Repentance grows, the world darkens and enemies become more aggressive.\nRepentance is resolved through acts of courage, sacrifice, or prayer at sacred sites." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_OnRepentanceLevelChanged_MetaData[] = {
		{ "Category", "Dawn|Repentance" },
		{ "ModuleRelativePath", "Components/RepentanceComponent.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_OnRepentanceResolved_MetaData[] = {
		{ "Category", "Dawn|Repentance" },
		{ "ModuleRelativePath", "Components/RepentanceComponent.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_MaxRepentance_MetaData[] = {
		{ "Category", "Dawn|Repentance" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// \xe2\x94\x80\xe2\x94\x80 Config \xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\n" },
#endif
		{ "ModuleRelativePath", "Components/RepentanceComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "\xe2\x94\x80\xe2\x94\x80 Config \xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_RepentancePerDeath_MetaData[] = {
		{ "Category", "Dawn|Repentance" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Repentance added per death */" },
#endif
		{ "ModuleRelativePath", "Components/RepentanceComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Repentance added per death" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_CurrentRepentance_MetaData[] = {
		{ "Category", "Dawn|Repentance" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// \xe2\x94\x80\xe2\x94\x80 State \xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\n" },
#endif
		{ "ModuleRelativePath", "Components/RepentanceComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "\xe2\x94\x80\xe2\x94\x80 State \xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_RepentanceLevel_MetaData[] = {
		{ "Category", "Dawn|Repentance" },
		{ "ModuleRelativePath", "Components/RepentanceComponent.h" },
	};
#endif // WITH_METADATA

// ********** Begin Class URepentanceComponent constinit property declarations *********************
	static const UECodeGen_Private::FMulticastDelegatePropertyParams NewProp_OnRepentanceLevelChanged;
	static const UECodeGen_Private::FMulticastDelegatePropertyParams NewProp_OnRepentanceResolved;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_MaxRepentance;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_RepentancePerDeath;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_CurrentRepentance;
	static const UECodeGen_Private::FBytePropertyParams NewProp_RepentanceLevel_Underlying;
	static const UECodeGen_Private::FEnumPropertyParams NewProp_RepentanceLevel;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Class URepentanceComponent constinit property declarations ***********************
	static constexpr UE::CodeGen::FClassNativeFunction Funcs[] = {
		{ .NameUTF8 = UTF8TEXT("AddRepentance"), .Pointer = &URepentanceComponent::execAddRepentance },
		{ .NameUTF8 = UTF8TEXT("FullResolution"), .Pointer = &URepentanceComponent::execFullResolution },
		{ .NameUTF8 = UTF8TEXT("GetRepentanceNormalized"), .Pointer = &URepentanceComponent::execGetRepentanceNormalized },
		{ .NameUTF8 = UTF8TEXT("ResolveRepentance"), .Pointer = &URepentanceComponent::execResolveRepentance },
	};
	static UObject* (*const DependentSingletons[])();
	static constexpr FClassFunctionLinkInfo FuncInfo[] = {
		{ &Z_Construct_UFunction_URepentanceComponent_AddRepentance, "AddRepentance" }, // 1780120098
		{ &Z_Construct_UFunction_URepentanceComponent_FullResolution, "FullResolution" }, // 3092234981
		{ &Z_Construct_UFunction_URepentanceComponent_GetRepentanceNormalized, "GetRepentanceNormalized" }, // 3243490303
		{ &Z_Construct_UFunction_URepentanceComponent_ResolveRepentance, "ResolveRepentance" }, // 1497708502
	};
	static_assert(UE_ARRAY_COUNT(FuncInfo) < 2048);
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<URepentanceComponent>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
}; // struct Z_Construct_UClass_URepentanceComponent_Statics

// ********** Begin Class URepentanceComponent Property Definitions ********************************
const UECodeGen_Private::FMulticastDelegatePropertyParams Z_Construct_UClass_URepentanceComponent_Statics::NewProp_OnRepentanceLevelChanged = { "OnRepentanceLevelChanged", nullptr, (EPropertyFlags)0x0010000010080000, UECodeGen_Private::EPropertyGenFlags::InlineMulticastDelegate, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(URepentanceComponent, OnRepentanceLevelChanged), Z_Construct_UDelegateFunction_DawnBeyondDeath_OnRepentanceLevelChanged__DelegateSignature, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_OnRepentanceLevelChanged_MetaData), NewProp_OnRepentanceLevelChanged_MetaData) }; // 2519263413
const UECodeGen_Private::FMulticastDelegatePropertyParams Z_Construct_UClass_URepentanceComponent_Statics::NewProp_OnRepentanceResolved = { "OnRepentanceResolved", nullptr, (EPropertyFlags)0x0010000010080000, UECodeGen_Private::EPropertyGenFlags::InlineMulticastDelegate, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(URepentanceComponent, OnRepentanceResolved), Z_Construct_UDelegateFunction_DawnBeyondDeath_OnRepentanceResolved__DelegateSignature, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_OnRepentanceResolved_MetaData), NewProp_OnRepentanceResolved_MetaData) }; // 2697959700
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_URepentanceComponent_Statics::NewProp_MaxRepentance = { "MaxRepentance", nullptr, (EPropertyFlags)0x0010000000000015, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(URepentanceComponent, MaxRepentance), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_MaxRepentance_MetaData), NewProp_MaxRepentance_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_URepentanceComponent_Statics::NewProp_RepentancePerDeath = { "RepentancePerDeath", nullptr, (EPropertyFlags)0x0010000000000015, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(URepentanceComponent, RepentancePerDeath), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_RepentancePerDeath_MetaData), NewProp_RepentancePerDeath_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_URepentanceComponent_Statics::NewProp_CurrentRepentance = { "CurrentRepentance", nullptr, (EPropertyFlags)0x0010000000020015, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(URepentanceComponent, CurrentRepentance), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_CurrentRepentance_MetaData), NewProp_CurrentRepentance_MetaData) };
const UECodeGen_Private::FBytePropertyParams Z_Construct_UClass_URepentanceComponent_Statics::NewProp_RepentanceLevel_Underlying = { "UnderlyingType", nullptr, (EPropertyFlags)0x0000000000000000, UECodeGen_Private::EPropertyGenFlags::Byte, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, 0, nullptr, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FEnumPropertyParams Z_Construct_UClass_URepentanceComponent_Statics::NewProp_RepentanceLevel = { "RepentanceLevel", nullptr, (EPropertyFlags)0x0010000000020015, UECodeGen_Private::EPropertyGenFlags::Enum, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(URepentanceComponent, RepentanceLevel), Z_Construct_UEnum_DawnBeyondDeath_ERepentanceLevel, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_RepentanceLevel_MetaData), NewProp_RepentanceLevel_MetaData) }; // 540418402
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UClass_URepentanceComponent_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_URepentanceComponent_Statics::NewProp_OnRepentanceLevelChanged,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_URepentanceComponent_Statics::NewProp_OnRepentanceResolved,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_URepentanceComponent_Statics::NewProp_MaxRepentance,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_URepentanceComponent_Statics::NewProp_RepentancePerDeath,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_URepentanceComponent_Statics::NewProp_CurrentRepentance,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_URepentanceComponent_Statics::NewProp_RepentanceLevel_Underlying,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_URepentanceComponent_Statics::NewProp_RepentanceLevel,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_URepentanceComponent_Statics::PropPointers) < 2048);
// ********** End Class URepentanceComponent Property Definitions **********************************
UObject* (*const Z_Construct_UClass_URepentanceComponent_Statics::DependentSingletons[])() = {
	(UObject* (*)())Z_Construct_UClass_UActorComponent,
	(UObject* (*)())Z_Construct_UPackage__Script_DawnBeyondDeath,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_URepentanceComponent_Statics::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams Z_Construct_UClass_URepentanceComponent_Statics::ClassParams = {
	&URepentanceComponent::StaticClass,
	"Engine",
	&StaticCppClassTypeInfo,
	DependentSingletons,
	FuncInfo,
	Z_Construct_UClass_URepentanceComponent_Statics::PropPointers,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	UE_ARRAY_COUNT(FuncInfo),
	UE_ARRAY_COUNT(Z_Construct_UClass_URepentanceComponent_Statics::PropPointers),
	0,
	0x00B000A4u,
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UClass_URepentanceComponent_Statics::Class_MetaDataParams), Z_Construct_UClass_URepentanceComponent_Statics::Class_MetaDataParams)
};
void URepentanceComponent::StaticRegisterNativesURepentanceComponent()
{
	UClass* Class = URepentanceComponent::StaticClass();
	FNativeFunctionRegistrar::RegisterFunctions(Class, MakeConstArrayView(Z_Construct_UClass_URepentanceComponent_Statics::Funcs));
}
UClass* Z_Construct_UClass_URepentanceComponent()
{
	if (!Z_Registration_Info_UClass_URepentanceComponent.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_URepentanceComponent.OuterSingleton, Z_Construct_UClass_URepentanceComponent_Statics::ClassParams);
	}
	return Z_Registration_Info_UClass_URepentanceComponent.OuterSingleton;
}
DEFINE_VTABLE_PTR_HELPER_CTOR_NS(, URepentanceComponent);
URepentanceComponent::~URepentanceComponent() {}
// ********** End Class URepentanceComponent *******************************************************

// ********** Begin Registration *******************************************************************
struct Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_RepentanceComponent_h__Script_DawnBeyondDeath_Statics
{
	static constexpr FEnumRegisterCompiledInInfo EnumInfo[] = {
		{ ERepentanceLevel_StaticEnum, TEXT("ERepentanceLevel"), &Z_Registration_Info_UEnum_ERepentanceLevel, CONSTRUCT_RELOAD_VERSION_INFO(FEnumReloadVersionInfo, 540418402U) },
	};
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_URepentanceComponent, URepentanceComponent::StaticClass, TEXT("URepentanceComponent"), &Z_Registration_Info_UClass_URepentanceComponent, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(URepentanceComponent), 3980146738U) },
	};
}; // Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_RepentanceComponent_h__Script_DawnBeyondDeath_Statics 
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_RepentanceComponent_h__Script_DawnBeyondDeath_3748841807{
	TEXT("/Script/DawnBeyondDeath"),
	Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_RepentanceComponent_h__Script_DawnBeyondDeath_Statics::ClassInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_RepentanceComponent_h__Script_DawnBeyondDeath_Statics::ClassInfo),
	nullptr, 0,
	Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_RepentanceComponent_h__Script_DawnBeyondDeath_Statics::EnumInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_RepentanceComponent_h__Script_DawnBeyondDeath_Statics::EnumInfo),
};
// ********** End Registration *********************************************************************

PRAGMA_ENABLE_DEPRECATION_WARNINGS
