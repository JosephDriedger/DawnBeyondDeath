// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "EchoComponent.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
static_assert(!UE_WITH_CONSTINIT_UOBJECT, "This generated code can only be compiled with !UE_WITH_CONSTINIT_OBJECT");
void EmptyLinkFunctionForGeneratedCodeEchoComponent() {}

// ********** Begin Cross Module References ********************************************************
COREUOBJECT_API UScriptStruct* Z_Construct_UScriptStruct_FRotator();
COREUOBJECT_API UScriptStruct* Z_Construct_UScriptStruct_FVector();
DAWNBEYONDDEATH_API UClass* Z_Construct_UClass_UEchoComponent();
DAWNBEYONDDEATH_API UClass* Z_Construct_UClass_UEchoComponent_NoRegister();
DAWNBEYONDDEATH_API UFunction* Z_Construct_UDelegateFunction_DawnBeyondDeath_OnEchoRecorded__DelegateSignature();
DAWNBEYONDDEATH_API UScriptStruct* Z_Construct_UScriptStruct_FEchoRecord();
ENGINE_API UClass* Z_Construct_UClass_UActorComponent();
UPackage* Z_Construct_UPackage__Script_DawnBeyondDeath();
// ********** End Cross Module References **********************************************************

// ********** Begin ScriptStruct FEchoRecord *******************************************************
struct Z_Construct_UScriptStruct_FEchoRecord_Statics
{
	static inline consteval int32 GetStructSize() { return sizeof(FEchoRecord); }
	static inline consteval int16 GetStructAlignment() { return alignof(FEchoRecord); }
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Struct_MetaDataParams[] = {
		{ "BlueprintType", "true" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** A record of a single death or significant moment */" },
#endif
		{ "ModuleRelativePath", "Components/EchoComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "A record of a single death or significant moment" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_WorldLocation_MetaData[] = {
		{ "Category", "EchoRecord" },
		{ "ModuleRelativePath", "Components/EchoComponent.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_WorldRotation_MetaData[] = {
		{ "Category", "EchoRecord" },
		{ "ModuleRelativePath", "Components/EchoComponent.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Timestamp_MetaData[] = {
		{ "Category", "EchoRecord" },
		{ "ModuleRelativePath", "Components/EchoComponent.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_DeathIndex_MetaData[] = {
		{ "Category", "EchoRecord" },
		{ "ModuleRelativePath", "Components/EchoComponent.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Cause_MetaData[] = {
		{ "Category", "EchoRecord" },
		{ "ModuleRelativePath", "Components/EchoComponent.h" },
	};
#endif // WITH_METADATA

// ********** Begin ScriptStruct FEchoRecord constinit property declarations ***********************
	static const UECodeGen_Private::FStructPropertyParams NewProp_WorldLocation;
	static const UECodeGen_Private::FStructPropertyParams NewProp_WorldRotation;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Timestamp;
	static const UECodeGen_Private::FIntPropertyParams NewProp_DeathIndex;
	static const UECodeGen_Private::FStrPropertyParams NewProp_Cause;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End ScriptStruct FEchoRecord constinit property declarations *************************
	static void* NewStructOps()
	{
		return (UScriptStruct::ICppStructOps*)new UScriptStruct::TCppStructOps<FEchoRecord>();
	}
	static const UECodeGen_Private::FStructParams StructParams;
}; // struct Z_Construct_UScriptStruct_FEchoRecord_Statics
static FStructRegistrationInfo Z_Registration_Info_UScriptStruct_FEchoRecord;
class UScriptStruct* FEchoRecord::StaticStruct()
{
	if (!Z_Registration_Info_UScriptStruct_FEchoRecord.OuterSingleton)
	{
		Z_Registration_Info_UScriptStruct_FEchoRecord.OuterSingleton = GetStaticStruct(Z_Construct_UScriptStruct_FEchoRecord, (UObject*)Z_Construct_UPackage__Script_DawnBeyondDeath(), TEXT("EchoRecord"));
	}
	return Z_Registration_Info_UScriptStruct_FEchoRecord.OuterSingleton;
	}

// ********** Begin ScriptStruct FEchoRecord Property Definitions **********************************
const UECodeGen_Private::FStructPropertyParams Z_Construct_UScriptStruct_FEchoRecord_Statics::NewProp_WorldLocation = { "WorldLocation", nullptr, (EPropertyFlags)0x0010000000000014, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FEchoRecord, WorldLocation), Z_Construct_UScriptStruct_FVector, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_WorldLocation_MetaData), NewProp_WorldLocation_MetaData) };
const UECodeGen_Private::FStructPropertyParams Z_Construct_UScriptStruct_FEchoRecord_Statics::NewProp_WorldRotation = { "WorldRotation", nullptr, (EPropertyFlags)0x0010000000000014, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FEchoRecord, WorldRotation), Z_Construct_UScriptStruct_FRotator, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_WorldRotation_MetaData), NewProp_WorldRotation_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UScriptStruct_FEchoRecord_Statics::NewProp_Timestamp = { "Timestamp", nullptr, (EPropertyFlags)0x0010000000000014, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FEchoRecord, Timestamp), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Timestamp_MetaData), NewProp_Timestamp_MetaData) };
const UECodeGen_Private::FIntPropertyParams Z_Construct_UScriptStruct_FEchoRecord_Statics::NewProp_DeathIndex = { "DeathIndex", nullptr, (EPropertyFlags)0x0010000000000014, UECodeGen_Private::EPropertyGenFlags::Int, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FEchoRecord, DeathIndex), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_DeathIndex_MetaData), NewProp_DeathIndex_MetaData) };
const UECodeGen_Private::FStrPropertyParams Z_Construct_UScriptStruct_FEchoRecord_Statics::NewProp_Cause = { "Cause", nullptr, (EPropertyFlags)0x0010000000000014, UECodeGen_Private::EPropertyGenFlags::Str, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(FEchoRecord, Cause), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Cause_MetaData), NewProp_Cause_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UScriptStruct_FEchoRecord_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FEchoRecord_Statics::NewProp_WorldLocation,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FEchoRecord_Statics::NewProp_WorldRotation,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FEchoRecord_Statics::NewProp_Timestamp,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FEchoRecord_Statics::NewProp_DeathIndex,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UScriptStruct_FEchoRecord_Statics::NewProp_Cause,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UScriptStruct_FEchoRecord_Statics::PropPointers) < 2048);
// ********** End ScriptStruct FEchoRecord Property Definitions ************************************
const UECodeGen_Private::FStructParams Z_Construct_UScriptStruct_FEchoRecord_Statics::StructParams = {
	(UObject* (*)())Z_Construct_UPackage__Script_DawnBeyondDeath,
	nullptr,
	&NewStructOps,
	"EchoRecord",
	Z_Construct_UScriptStruct_FEchoRecord_Statics::PropPointers,
	UE_ARRAY_COUNT(Z_Construct_UScriptStruct_FEchoRecord_Statics::PropPointers),
	sizeof(FEchoRecord),
	alignof(FEchoRecord),
	RF_Public|RF_Transient|RF_MarkAsNative,
	EStructFlags(0x00000001),
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UScriptStruct_FEchoRecord_Statics::Struct_MetaDataParams), Z_Construct_UScriptStruct_FEchoRecord_Statics::Struct_MetaDataParams)
};
UScriptStruct* Z_Construct_UScriptStruct_FEchoRecord()
{
	if (!Z_Registration_Info_UScriptStruct_FEchoRecord.InnerSingleton)
	{
		UECodeGen_Private::ConstructUScriptStruct(Z_Registration_Info_UScriptStruct_FEchoRecord.InnerSingleton, Z_Construct_UScriptStruct_FEchoRecord_Statics::StructParams);
	}
	return CastChecked<UScriptStruct>(Z_Registration_Info_UScriptStruct_FEchoRecord.InnerSingleton);
}
// ********** End ScriptStruct FEchoRecord *********************************************************

// ********** Begin Delegate FOnEchoRecorded *******************************************************
struct Z_Construct_UDelegateFunction_DawnBeyondDeath_OnEchoRecorded__DelegateSignature_Statics
{
	struct _Script_DawnBeyondDeath_eventOnEchoRecorded_Parms
	{
		FEchoRecord Echo;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "Components/EchoComponent.h" },
	};
#endif // WITH_METADATA

// ********** Begin Delegate FOnEchoRecorded constinit property declarations ***********************
	static const UECodeGen_Private::FStructPropertyParams NewProp_Echo;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Delegate FOnEchoRecorded constinit property declarations *************************
	static const UECodeGen_Private::FDelegateFunctionParams FuncParams;
};

// ********** Begin Delegate FOnEchoRecorded Property Definitions **********************************
const UECodeGen_Private::FStructPropertyParams Z_Construct_UDelegateFunction_DawnBeyondDeath_OnEchoRecorded__DelegateSignature_Statics::NewProp_Echo = { "Echo", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(_Script_DawnBeyondDeath_eventOnEchoRecorded_Parms, Echo), Z_Construct_UScriptStruct_FEchoRecord, METADATA_PARAMS(0, nullptr) }; // 429477108
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UDelegateFunction_DawnBeyondDeath_OnEchoRecorded__DelegateSignature_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UDelegateFunction_DawnBeyondDeath_OnEchoRecorded__DelegateSignature_Statics::NewProp_Echo,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UDelegateFunction_DawnBeyondDeath_OnEchoRecorded__DelegateSignature_Statics::PropPointers) < 2048);
// ********** End Delegate FOnEchoRecorded Property Definitions ************************************
const UECodeGen_Private::FDelegateFunctionParams Z_Construct_UDelegateFunction_DawnBeyondDeath_OnEchoRecorded__DelegateSignature_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UPackage__Script_DawnBeyondDeath, nullptr, "OnEchoRecorded__DelegateSignature", 	Z_Construct_UDelegateFunction_DawnBeyondDeath_OnEchoRecorded__DelegateSignature_Statics::PropPointers, 
	UE_ARRAY_COUNT(Z_Construct_UDelegateFunction_DawnBeyondDeath_OnEchoRecorded__DelegateSignature_Statics::PropPointers), 
sizeof(Z_Construct_UDelegateFunction_DawnBeyondDeath_OnEchoRecorded__DelegateSignature_Statics::_Script_DawnBeyondDeath_eventOnEchoRecorded_Parms),
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00130000, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UDelegateFunction_DawnBeyondDeath_OnEchoRecorded__DelegateSignature_Statics::Function_MetaDataParams), Z_Construct_UDelegateFunction_DawnBeyondDeath_OnEchoRecorded__DelegateSignature_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UDelegateFunction_DawnBeyondDeath_OnEchoRecorded__DelegateSignature_Statics::_Script_DawnBeyondDeath_eventOnEchoRecorded_Parms) < MAX_uint16);
UFunction* Z_Construct_UDelegateFunction_DawnBeyondDeath_OnEchoRecorded__DelegateSignature()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUDelegateFunction(&ReturnFunction, Z_Construct_UDelegateFunction_DawnBeyondDeath_OnEchoRecorded__DelegateSignature_Statics::FuncParams);
	}
	return ReturnFunction;
}
void FOnEchoRecorded_DelegateWrapper(const FMulticastScriptDelegate& OnEchoRecorded, FEchoRecord Echo)
{
	struct _Script_DawnBeyondDeath_eventOnEchoRecorded_Parms
	{
		FEchoRecord Echo;
	};
	_Script_DawnBeyondDeath_eventOnEchoRecorded_Parms Parms;
	Parms.Echo=Echo;
	OnEchoRecorded.ProcessMulticastDelegate<UObject>(&Parms);
}
// ********** End Delegate FOnEchoRecorded *********************************************************

// ********** Begin Class UEchoComponent Function ClearEchoes **************************************
struct Z_Construct_UFunction_UEchoComponent_ClearEchoes_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Dawn|Echo" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Clear all echoes (e.g. after a major story threshold is crossed) */" },
#endif
		{ "ModuleRelativePath", "Components/EchoComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Clear all echoes (e.g. after a major story threshold is crossed)" },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Function ClearEchoes constinit property declarations ***************************
// ********** End Function ClearEchoes constinit property declarations *****************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_UEchoComponent_ClearEchoes_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_UEchoComponent, nullptr, "ClearEchoes", 	nullptr, 
	0, 
0,
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_UEchoComponent_ClearEchoes_Statics::Function_MetaDataParams), Z_Construct_UFunction_UEchoComponent_ClearEchoes_Statics::Function_MetaDataParams)},  };
UFunction* Z_Construct_UFunction_UEchoComponent_ClearEchoes()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_UEchoComponent_ClearEchoes_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(UEchoComponent::execClearEchoes)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->ClearEchoes();
	P_NATIVE_END;
}
// ********** End Class UEchoComponent Function ClearEchoes ****************************************

// ********** Begin Class UEchoComponent Function GetLatestEcho ************************************
struct Z_Construct_UFunction_UEchoComponent_GetLatestEcho_Statics
{
	struct EchoComponent_eventGetLatestEcho_Parms
	{
		FEchoRecord OutEcho;
		bool ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Dawn|Echo" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Get the most recent echo */" },
#endif
		{ "ModuleRelativePath", "Components/EchoComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Get the most recent echo" },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Function GetLatestEcho constinit property declarations *************************
	static const UECodeGen_Private::FStructPropertyParams NewProp_OutEcho;
	static void NewProp_ReturnValue_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function GetLatestEcho constinit property declarations ***************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function GetLatestEcho Property Definitions ************************************
const UECodeGen_Private::FStructPropertyParams Z_Construct_UFunction_UEchoComponent_GetLatestEcho_Statics::NewProp_OutEcho = { "OutEcho", nullptr, (EPropertyFlags)0x0010000000000180, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(EchoComponent_eventGetLatestEcho_Parms, OutEcho), Z_Construct_UScriptStruct_FEchoRecord, METADATA_PARAMS(0, nullptr) }; // 429477108
void Z_Construct_UFunction_UEchoComponent_GetLatestEcho_Statics::NewProp_ReturnValue_SetBit(void* Obj)
{
	((EchoComponent_eventGetLatestEcho_Parms*)Obj)->ReturnValue = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UFunction_UEchoComponent_GetLatestEcho_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(EchoComponent_eventGetLatestEcho_Parms), &Z_Construct_UFunction_UEchoComponent_GetLatestEcho_Statics::NewProp_ReturnValue_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_UEchoComponent_GetLatestEcho_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UEchoComponent_GetLatestEcho_Statics::NewProp_OutEcho,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UEchoComponent_GetLatestEcho_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_UEchoComponent_GetLatestEcho_Statics::PropPointers) < 2048);
// ********** End Function GetLatestEcho Property Definitions **************************************
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_UEchoComponent_GetLatestEcho_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_UEchoComponent, nullptr, "GetLatestEcho", 	Z_Construct_UFunction_UEchoComponent_GetLatestEcho_Statics::PropPointers, 
	UE_ARRAY_COUNT(Z_Construct_UFunction_UEchoComponent_GetLatestEcho_Statics::PropPointers), 
sizeof(Z_Construct_UFunction_UEchoComponent_GetLatestEcho_Statics::EchoComponent_eventGetLatestEcho_Parms),
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x54420401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_UEchoComponent_GetLatestEcho_Statics::Function_MetaDataParams), Z_Construct_UFunction_UEchoComponent_GetLatestEcho_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_UEchoComponent_GetLatestEcho_Statics::EchoComponent_eventGetLatestEcho_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UEchoComponent_GetLatestEcho()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_UEchoComponent_GetLatestEcho_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(UEchoComponent::execGetLatestEcho)
{
	P_GET_STRUCT_REF(FEchoRecord,Z_Param_Out_OutEcho);
	P_FINISH;
	P_NATIVE_BEGIN;
	*(bool*)Z_Param__Result=P_THIS->GetLatestEcho(Z_Param_Out_OutEcho);
	P_NATIVE_END;
}
// ********** End Class UEchoComponent Function GetLatestEcho **************************************

// ********** Begin Class UEchoComponent Function RecordDeathEcho **********************************
struct Z_Construct_UFunction_UEchoComponent_RecordDeathEcho_Statics
{
	struct EchoComponent_eventRecordDeathEcho_Parms
	{
		FVector Location;
		FRotator Rotation;
		int32 DeathIndex;
		FString Cause;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Dawn|Echo" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Record a death echo at the given location */" },
#endif
		{ "ModuleRelativePath", "Components/EchoComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Record a death echo at the given location" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Cause_MetaData[] = {
		{ "NativeConst", "" },
	};
#endif // WITH_METADATA

// ********** Begin Function RecordDeathEcho constinit property declarations ***********************
	static const UECodeGen_Private::FStructPropertyParams NewProp_Location;
	static const UECodeGen_Private::FStructPropertyParams NewProp_Rotation;
	static const UECodeGen_Private::FIntPropertyParams NewProp_DeathIndex;
	static const UECodeGen_Private::FStrPropertyParams NewProp_Cause;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function RecordDeathEcho constinit property declarations *************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function RecordDeathEcho Property Definitions **********************************
const UECodeGen_Private::FStructPropertyParams Z_Construct_UFunction_UEchoComponent_RecordDeathEcho_Statics::NewProp_Location = { "Location", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(EchoComponent_eventRecordDeathEcho_Parms, Location), Z_Construct_UScriptStruct_FVector, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FStructPropertyParams Z_Construct_UFunction_UEchoComponent_RecordDeathEcho_Statics::NewProp_Rotation = { "Rotation", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(EchoComponent_eventRecordDeathEcho_Parms, Rotation), Z_Construct_UScriptStruct_FRotator, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FIntPropertyParams Z_Construct_UFunction_UEchoComponent_RecordDeathEcho_Statics::NewProp_DeathIndex = { "DeathIndex", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Int, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(EchoComponent_eventRecordDeathEcho_Parms, DeathIndex), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FStrPropertyParams Z_Construct_UFunction_UEchoComponent_RecordDeathEcho_Statics::NewProp_Cause = { "Cause", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Str, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(EchoComponent_eventRecordDeathEcho_Parms, Cause), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Cause_MetaData), NewProp_Cause_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_UEchoComponent_RecordDeathEcho_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UEchoComponent_RecordDeathEcho_Statics::NewProp_Location,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UEchoComponent_RecordDeathEcho_Statics::NewProp_Rotation,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UEchoComponent_RecordDeathEcho_Statics::NewProp_DeathIndex,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UEchoComponent_RecordDeathEcho_Statics::NewProp_Cause,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_UEchoComponent_RecordDeathEcho_Statics::PropPointers) < 2048);
// ********** End Function RecordDeathEcho Property Definitions ************************************
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_UEchoComponent_RecordDeathEcho_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_UEchoComponent, nullptr, "RecordDeathEcho", 	Z_Construct_UFunction_UEchoComponent_RecordDeathEcho_Statics::PropPointers, 
	UE_ARRAY_COUNT(Z_Construct_UFunction_UEchoComponent_RecordDeathEcho_Statics::PropPointers), 
sizeof(Z_Construct_UFunction_UEchoComponent_RecordDeathEcho_Statics::EchoComponent_eventRecordDeathEcho_Parms),
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04820401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_UEchoComponent_RecordDeathEcho_Statics::Function_MetaDataParams), Z_Construct_UFunction_UEchoComponent_RecordDeathEcho_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_UEchoComponent_RecordDeathEcho_Statics::EchoComponent_eventRecordDeathEcho_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UEchoComponent_RecordDeathEcho()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_UEchoComponent_RecordDeathEcho_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(UEchoComponent::execRecordDeathEcho)
{
	P_GET_STRUCT(FVector,Z_Param_Location);
	P_GET_STRUCT(FRotator,Z_Param_Rotation);
	P_GET_PROPERTY(FIntProperty,Z_Param_DeathIndex);
	P_GET_PROPERTY(FStrProperty,Z_Param_Cause);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->RecordDeathEcho(Z_Param_Location,Z_Param_Rotation,Z_Param_DeathIndex,Z_Param_Cause);
	P_NATIVE_END;
}
// ********** End Class UEchoComponent Function RecordDeathEcho ************************************

// ********** Begin Class UEchoComponent ***********************************************************
FClassRegistrationInfo Z_Registration_Info_UClass_UEchoComponent;
UClass* UEchoComponent::GetPrivateStaticClass()
{
	using TClass = UEchoComponent;
	if (!Z_Registration_Info_UClass_UEchoComponent.InnerSingleton)
	{
		GetPrivateStaticClassBody(
			TClass::StaticPackage(),
			TEXT("EchoComponent"),
			Z_Registration_Info_UClass_UEchoComponent.InnerSingleton,
			StaticRegisterNativesUEchoComponent,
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
	return Z_Registration_Info_UClass_UEchoComponent.InnerSingleton;
}
UClass* Z_Construct_UClass_UEchoComponent_NoRegister()
{
	return UEchoComponent::GetPrivateStaticClass();
}
struct Z_Construct_UClass_UEchoComponent_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Class_MetaDataParams[] = {
		{ "BlueprintSpawnableComponent", "" },
		{ "ClassGroupNames", "DawnBeyondDeath" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * UEchoComponent\n * Records Auren's deaths and key moments as Echoes.\n * These manifest as ghostly apparitions in the world \xe2\x80\x94 memory made visible.\n * Echoes affect world state and can unlock story reveals.\n */" },
#endif
		{ "IncludePath", "Components/EchoComponent.h" },
		{ "ModuleRelativePath", "Components/EchoComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "UEchoComponent\nRecords Auren's deaths and key moments as Echoes.\nThese manifest as ghostly apparitions in the world \xe2\x80\x94 memory made visible.\nEchoes affect world state and can unlock story reveals." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_OnEchoRecorded_MetaData[] = {
		{ "Category", "Dawn|Echo" },
		{ "ModuleRelativePath", "Components/EchoComponent.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Echoes_MetaData[] = {
		{ "Category", "Dawn|Echo" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** All recorded echoes this session */" },
#endif
		{ "ModuleRelativePath", "Components/EchoComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "All recorded echoes this session" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_MaxEchoes_MetaData[] = {
		{ "Category", "Dawn|Echo" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Maximum echoes kept in memory before oldest are dropped */" },
#endif
		{ "ModuleRelativePath", "Components/EchoComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Maximum echoes kept in memory before oldest are dropped" },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Class UEchoComponent constinit property declarations ***************************
	static const UECodeGen_Private::FMulticastDelegatePropertyParams NewProp_OnEchoRecorded;
	static const UECodeGen_Private::FStructPropertyParams NewProp_Echoes_Inner;
	static const UECodeGen_Private::FArrayPropertyParams NewProp_Echoes;
	static const UECodeGen_Private::FIntPropertyParams NewProp_MaxEchoes;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Class UEchoComponent constinit property declarations *****************************
	static constexpr UE::CodeGen::FClassNativeFunction Funcs[] = {
		{ .NameUTF8 = UTF8TEXT("ClearEchoes"), .Pointer = &UEchoComponent::execClearEchoes },
		{ .NameUTF8 = UTF8TEXT("GetLatestEcho"), .Pointer = &UEchoComponent::execGetLatestEcho },
		{ .NameUTF8 = UTF8TEXT("RecordDeathEcho"), .Pointer = &UEchoComponent::execRecordDeathEcho },
	};
	static UObject* (*const DependentSingletons[])();
	static constexpr FClassFunctionLinkInfo FuncInfo[] = {
		{ &Z_Construct_UFunction_UEchoComponent_ClearEchoes, "ClearEchoes" }, // 1339634638
		{ &Z_Construct_UFunction_UEchoComponent_GetLatestEcho, "GetLatestEcho" }, // 2707595754
		{ &Z_Construct_UFunction_UEchoComponent_RecordDeathEcho, "RecordDeathEcho" }, // 2454284053
	};
	static_assert(UE_ARRAY_COUNT(FuncInfo) < 2048);
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<UEchoComponent>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
}; // struct Z_Construct_UClass_UEchoComponent_Statics

// ********** Begin Class UEchoComponent Property Definitions **************************************
const UECodeGen_Private::FMulticastDelegatePropertyParams Z_Construct_UClass_UEchoComponent_Statics::NewProp_OnEchoRecorded = { "OnEchoRecorded", nullptr, (EPropertyFlags)0x0010000010080000, UECodeGen_Private::EPropertyGenFlags::InlineMulticastDelegate, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UEchoComponent, OnEchoRecorded), Z_Construct_UDelegateFunction_DawnBeyondDeath_OnEchoRecorded__DelegateSignature, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_OnEchoRecorded_MetaData), NewProp_OnEchoRecorded_MetaData) }; // 1413429942
const UECodeGen_Private::FStructPropertyParams Z_Construct_UClass_UEchoComponent_Statics::NewProp_Echoes_Inner = { "Echoes", nullptr, (EPropertyFlags)0x0000000000020000, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, 0, Z_Construct_UScriptStruct_FEchoRecord, METADATA_PARAMS(0, nullptr) }; // 429477108
const UECodeGen_Private::FArrayPropertyParams Z_Construct_UClass_UEchoComponent_Statics::NewProp_Echoes = { "Echoes", nullptr, (EPropertyFlags)0x0010000000020015, UECodeGen_Private::EPropertyGenFlags::Array, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UEchoComponent, Echoes), EArrayPropertyFlags::None, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Echoes_MetaData), NewProp_Echoes_MetaData) }; // 429477108
const UECodeGen_Private::FIntPropertyParams Z_Construct_UClass_UEchoComponent_Statics::NewProp_MaxEchoes = { "MaxEchoes", nullptr, (EPropertyFlags)0x0010000000000015, UECodeGen_Private::EPropertyGenFlags::Int, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UEchoComponent, MaxEchoes), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_MaxEchoes_MetaData), NewProp_MaxEchoes_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UClass_UEchoComponent_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UEchoComponent_Statics::NewProp_OnEchoRecorded,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UEchoComponent_Statics::NewProp_Echoes_Inner,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UEchoComponent_Statics::NewProp_Echoes,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UEchoComponent_Statics::NewProp_MaxEchoes,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_UEchoComponent_Statics::PropPointers) < 2048);
// ********** End Class UEchoComponent Property Definitions ****************************************
UObject* (*const Z_Construct_UClass_UEchoComponent_Statics::DependentSingletons[])() = {
	(UObject* (*)())Z_Construct_UClass_UActorComponent,
	(UObject* (*)())Z_Construct_UPackage__Script_DawnBeyondDeath,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_UEchoComponent_Statics::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams Z_Construct_UClass_UEchoComponent_Statics::ClassParams = {
	&UEchoComponent::StaticClass,
	"Engine",
	&StaticCppClassTypeInfo,
	DependentSingletons,
	FuncInfo,
	Z_Construct_UClass_UEchoComponent_Statics::PropPointers,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	UE_ARRAY_COUNT(FuncInfo),
	UE_ARRAY_COUNT(Z_Construct_UClass_UEchoComponent_Statics::PropPointers),
	0,
	0x00B000A4u,
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UClass_UEchoComponent_Statics::Class_MetaDataParams), Z_Construct_UClass_UEchoComponent_Statics::Class_MetaDataParams)
};
void UEchoComponent::StaticRegisterNativesUEchoComponent()
{
	UClass* Class = UEchoComponent::StaticClass();
	FNativeFunctionRegistrar::RegisterFunctions(Class, MakeConstArrayView(Z_Construct_UClass_UEchoComponent_Statics::Funcs));
}
UClass* Z_Construct_UClass_UEchoComponent()
{
	if (!Z_Registration_Info_UClass_UEchoComponent.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_UEchoComponent.OuterSingleton, Z_Construct_UClass_UEchoComponent_Statics::ClassParams);
	}
	return Z_Registration_Info_UClass_UEchoComponent.OuterSingleton;
}
DEFINE_VTABLE_PTR_HELPER_CTOR_NS(, UEchoComponent);
UEchoComponent::~UEchoComponent() {}
// ********** End Class UEchoComponent *************************************************************

// ********** Begin Registration *******************************************************************
struct Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_EchoComponent_h__Script_DawnBeyondDeath_Statics
{
	static constexpr FStructRegisterCompiledInInfo ScriptStructInfo[] = {
		{ FEchoRecord::StaticStruct, Z_Construct_UScriptStruct_FEchoRecord_Statics::NewStructOps, TEXT("EchoRecord"),&Z_Registration_Info_UScriptStruct_FEchoRecord, CONSTRUCT_RELOAD_VERSION_INFO(FStructReloadVersionInfo, sizeof(FEchoRecord), 429477108U) },
	};
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_UEchoComponent, UEchoComponent::StaticClass, TEXT("UEchoComponent"), &Z_Registration_Info_UClass_UEchoComponent, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(UEchoComponent), 1496665919U) },
	};
}; // Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_EchoComponent_h__Script_DawnBeyondDeath_Statics 
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_EchoComponent_h__Script_DawnBeyondDeath_668994129{
	TEXT("/Script/DawnBeyondDeath"),
	Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_EchoComponent_h__Script_DawnBeyondDeath_Statics::ClassInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_EchoComponent_h__Script_DawnBeyondDeath_Statics::ClassInfo),
	Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_EchoComponent_h__Script_DawnBeyondDeath_Statics::ScriptStructInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_EchoComponent_h__Script_DawnBeyondDeath_Statics::ScriptStructInfo),
	nullptr, 0,
};
// ********** End Registration *********************************************************************

PRAGMA_ENABLE_DEPRECATION_WARNINGS
