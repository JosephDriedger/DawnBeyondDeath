// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "DeathSystemComponent.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
static_assert(!UE_WITH_CONSTINIT_UOBJECT, "This generated code can only be compiled with !UE_WITH_CONSTINIT_OBJECT");
void EmptyLinkFunctionForGeneratedCodeDeathSystemComponent() {}

// ********** Begin Cross Module References ********************************************************
COREUOBJECT_API UScriptStruct* Z_Construct_UScriptStruct_FVector();
DAWNBEYONDDEATH_API UClass* Z_Construct_UClass_UDeathSystemComponent();
DAWNBEYONDDEATH_API UClass* Z_Construct_UClass_UDeathSystemComponent_NoRegister();
DAWNBEYONDDEATH_API UEnum* Z_Construct_UEnum_DawnBeyondDeath_EDeathState();
DAWNBEYONDDEATH_API UFunction* Z_Construct_UDelegateFunction_DawnBeyondDeath_OnDeathCountChanged__DelegateSignature();
DAWNBEYONDDEATH_API UFunction* Z_Construct_UDelegateFunction_DawnBeyondDeath_OnDeathStateChanged__DelegateSignature();
ENGINE_API UClass* Z_Construct_UClass_UActorComponent();
UPackage* Z_Construct_UPackage__Script_DawnBeyondDeath();
// ********** End Cross Module References **********************************************************

// ********** Begin Enum EDeathState ***************************************************************
static FEnumRegistrationInfo Z_Registration_Info_UEnum_EDeathState;
static UEnum* EDeathState_StaticEnum()
{
	if (!Z_Registration_Info_UEnum_EDeathState.OuterSingleton)
	{
		Z_Registration_Info_UEnum_EDeathState.OuterSingleton = GetStaticEnum(Z_Construct_UEnum_DawnBeyondDeath_EDeathState, (UObject*)Z_Construct_UPackage__Script_DawnBeyondDeath(), TEXT("EDeathState"));
	}
	return Z_Registration_Info_UEnum_EDeathState.OuterSingleton;
}
template<> DAWNBEYONDDEATH_NON_ATTRIBUTED_API UEnum* StaticEnum<EDeathState>()
{
	return EDeathState_StaticEnum();
}
struct Z_Construct_UEnum_DawnBeyondDeath_EDeathState_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Enum_MetaDataParams[] = {
		{ "Alive.DisplayName", "Alive" },
		{ "Alive.Name", "EDeathState::Alive" },
		{ "BlueprintType", "true" },
		{ "Departed.Comment", "// Grace accepted, rising back\n" },
		{ "Departed.DisplayName", "Departed" },
		{ "Departed.Name", "EDeathState::Departed" },
		{ "Departed.ToolTip", "Grace accepted, rising back" },
		{ "Liminal.DisplayName", "Liminal" },
		{ "Liminal.Name", "EDeathState::Liminal" },
		{ "ModuleRelativePath", "Components/DeathSystemComponent.h" },
		{ "Returning.Comment", "// Between death and return \xe2\x80\x94 the soul threshold\n" },
		{ "Returning.DisplayName", "Returning" },
		{ "Returning.Name", "EDeathState::Returning" },
		{ "Returning.ToolTip", "Between death and return \xe2\x80\x94 the soul threshold" },
	};
#endif // WITH_METADATA
	static constexpr UECodeGen_Private::FEnumeratorParam Enumerators[] = {
		{ "EDeathState::Alive", (int64)EDeathState::Alive },
		{ "EDeathState::Liminal", (int64)EDeathState::Liminal },
		{ "EDeathState::Returning", (int64)EDeathState::Returning },
		{ "EDeathState::Departed", (int64)EDeathState::Departed },
	};
	static const UECodeGen_Private::FEnumParams EnumParams;
}; // struct Z_Construct_UEnum_DawnBeyondDeath_EDeathState_Statics 
const UECodeGen_Private::FEnumParams Z_Construct_UEnum_DawnBeyondDeath_EDeathState_Statics::EnumParams = {
	(UObject*(*)())Z_Construct_UPackage__Script_DawnBeyondDeath,
	nullptr,
	"EDeathState",
	"EDeathState",
	Z_Construct_UEnum_DawnBeyondDeath_EDeathState_Statics::Enumerators,
	RF_Public|RF_Transient|RF_MarkAsNative,
	UE_ARRAY_COUNT(Z_Construct_UEnum_DawnBeyondDeath_EDeathState_Statics::Enumerators),
	EEnumFlags::None,
	(uint8)UEnum::ECppForm::EnumClass,
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UEnum_DawnBeyondDeath_EDeathState_Statics::Enum_MetaDataParams), Z_Construct_UEnum_DawnBeyondDeath_EDeathState_Statics::Enum_MetaDataParams)
};
UEnum* Z_Construct_UEnum_DawnBeyondDeath_EDeathState()
{
	if (!Z_Registration_Info_UEnum_EDeathState.InnerSingleton)
	{
		UECodeGen_Private::ConstructUEnum(Z_Registration_Info_UEnum_EDeathState.InnerSingleton, Z_Construct_UEnum_DawnBeyondDeath_EDeathState_Statics::EnumParams);
	}
	return Z_Registration_Info_UEnum_EDeathState.InnerSingleton;
}
// ********** End Enum EDeathState *****************************************************************

// ********** Begin Delegate FOnDeathStateChanged **************************************************
struct Z_Construct_UDelegateFunction_DawnBeyondDeath_OnDeathStateChanged__DelegateSignature_Statics
{
	struct _Script_DawnBeyondDeath_eventOnDeathStateChanged_Parms
	{
		EDeathState NewState;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "Components/DeathSystemComponent.h" },
	};
#endif // WITH_METADATA

// ********** Begin Delegate FOnDeathStateChanged constinit property declarations ******************
	static const UECodeGen_Private::FBytePropertyParams NewProp_NewState_Underlying;
	static const UECodeGen_Private::FEnumPropertyParams NewProp_NewState;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Delegate FOnDeathStateChanged constinit property declarations ********************
	static const UECodeGen_Private::FDelegateFunctionParams FuncParams;
};

// ********** Begin Delegate FOnDeathStateChanged Property Definitions *****************************
const UECodeGen_Private::FBytePropertyParams Z_Construct_UDelegateFunction_DawnBeyondDeath_OnDeathStateChanged__DelegateSignature_Statics::NewProp_NewState_Underlying = { "UnderlyingType", nullptr, (EPropertyFlags)0x0000000000000000, UECodeGen_Private::EPropertyGenFlags::Byte, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, 0, nullptr, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FEnumPropertyParams Z_Construct_UDelegateFunction_DawnBeyondDeath_OnDeathStateChanged__DelegateSignature_Statics::NewProp_NewState = { "NewState", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Enum, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(_Script_DawnBeyondDeath_eventOnDeathStateChanged_Parms, NewState), Z_Construct_UEnum_DawnBeyondDeath_EDeathState, METADATA_PARAMS(0, nullptr) }; // 3193483068
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UDelegateFunction_DawnBeyondDeath_OnDeathStateChanged__DelegateSignature_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UDelegateFunction_DawnBeyondDeath_OnDeathStateChanged__DelegateSignature_Statics::NewProp_NewState_Underlying,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UDelegateFunction_DawnBeyondDeath_OnDeathStateChanged__DelegateSignature_Statics::NewProp_NewState,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UDelegateFunction_DawnBeyondDeath_OnDeathStateChanged__DelegateSignature_Statics::PropPointers) < 2048);
// ********** End Delegate FOnDeathStateChanged Property Definitions *******************************
const UECodeGen_Private::FDelegateFunctionParams Z_Construct_UDelegateFunction_DawnBeyondDeath_OnDeathStateChanged__DelegateSignature_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UPackage__Script_DawnBeyondDeath, nullptr, "OnDeathStateChanged__DelegateSignature", 	Z_Construct_UDelegateFunction_DawnBeyondDeath_OnDeathStateChanged__DelegateSignature_Statics::PropPointers, 
	UE_ARRAY_COUNT(Z_Construct_UDelegateFunction_DawnBeyondDeath_OnDeathStateChanged__DelegateSignature_Statics::PropPointers), 
sizeof(Z_Construct_UDelegateFunction_DawnBeyondDeath_OnDeathStateChanged__DelegateSignature_Statics::_Script_DawnBeyondDeath_eventOnDeathStateChanged_Parms),
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00130000, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UDelegateFunction_DawnBeyondDeath_OnDeathStateChanged__DelegateSignature_Statics::Function_MetaDataParams), Z_Construct_UDelegateFunction_DawnBeyondDeath_OnDeathStateChanged__DelegateSignature_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UDelegateFunction_DawnBeyondDeath_OnDeathStateChanged__DelegateSignature_Statics::_Script_DawnBeyondDeath_eventOnDeathStateChanged_Parms) < MAX_uint16);
UFunction* Z_Construct_UDelegateFunction_DawnBeyondDeath_OnDeathStateChanged__DelegateSignature()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUDelegateFunction(&ReturnFunction, Z_Construct_UDelegateFunction_DawnBeyondDeath_OnDeathStateChanged__DelegateSignature_Statics::FuncParams);
	}
	return ReturnFunction;
}
void FOnDeathStateChanged_DelegateWrapper(const FMulticastScriptDelegate& OnDeathStateChanged, EDeathState NewState)
{
	struct _Script_DawnBeyondDeath_eventOnDeathStateChanged_Parms
	{
		EDeathState NewState;
	};
	_Script_DawnBeyondDeath_eventOnDeathStateChanged_Parms Parms;
	Parms.NewState=NewState;
	OnDeathStateChanged.ProcessMulticastDelegate<UObject>(&Parms);
}
// ********** End Delegate FOnDeathStateChanged ****************************************************

// ********** Begin Delegate FOnDeathCountChanged **************************************************
struct Z_Construct_UDelegateFunction_DawnBeyondDeath_OnDeathCountChanged__DelegateSignature_Statics
{
	struct _Script_DawnBeyondDeath_eventOnDeathCountChanged_Parms
	{
		int32 NewCount;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "Components/DeathSystemComponent.h" },
	};
#endif // WITH_METADATA

// ********** Begin Delegate FOnDeathCountChanged constinit property declarations ******************
	static const UECodeGen_Private::FIntPropertyParams NewProp_NewCount;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Delegate FOnDeathCountChanged constinit property declarations ********************
	static const UECodeGen_Private::FDelegateFunctionParams FuncParams;
};

// ********** Begin Delegate FOnDeathCountChanged Property Definitions *****************************
const UECodeGen_Private::FIntPropertyParams Z_Construct_UDelegateFunction_DawnBeyondDeath_OnDeathCountChanged__DelegateSignature_Statics::NewProp_NewCount = { "NewCount", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Int, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(_Script_DawnBeyondDeath_eventOnDeathCountChanged_Parms, NewCount), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UDelegateFunction_DawnBeyondDeath_OnDeathCountChanged__DelegateSignature_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UDelegateFunction_DawnBeyondDeath_OnDeathCountChanged__DelegateSignature_Statics::NewProp_NewCount,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UDelegateFunction_DawnBeyondDeath_OnDeathCountChanged__DelegateSignature_Statics::PropPointers) < 2048);
// ********** End Delegate FOnDeathCountChanged Property Definitions *******************************
const UECodeGen_Private::FDelegateFunctionParams Z_Construct_UDelegateFunction_DawnBeyondDeath_OnDeathCountChanged__DelegateSignature_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UPackage__Script_DawnBeyondDeath, nullptr, "OnDeathCountChanged__DelegateSignature", 	Z_Construct_UDelegateFunction_DawnBeyondDeath_OnDeathCountChanged__DelegateSignature_Statics::PropPointers, 
	UE_ARRAY_COUNT(Z_Construct_UDelegateFunction_DawnBeyondDeath_OnDeathCountChanged__DelegateSignature_Statics::PropPointers), 
sizeof(Z_Construct_UDelegateFunction_DawnBeyondDeath_OnDeathCountChanged__DelegateSignature_Statics::_Script_DawnBeyondDeath_eventOnDeathCountChanged_Parms),
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00130000, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UDelegateFunction_DawnBeyondDeath_OnDeathCountChanged__DelegateSignature_Statics::Function_MetaDataParams), Z_Construct_UDelegateFunction_DawnBeyondDeath_OnDeathCountChanged__DelegateSignature_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UDelegateFunction_DawnBeyondDeath_OnDeathCountChanged__DelegateSignature_Statics::_Script_DawnBeyondDeath_eventOnDeathCountChanged_Parms) < MAX_uint16);
UFunction* Z_Construct_UDelegateFunction_DawnBeyondDeath_OnDeathCountChanged__DelegateSignature()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUDelegateFunction(&ReturnFunction, Z_Construct_UDelegateFunction_DawnBeyondDeath_OnDeathCountChanged__DelegateSignature_Statics::FuncParams);
	}
	return ReturnFunction;
}
void FOnDeathCountChanged_DelegateWrapper(const FMulticastScriptDelegate& OnDeathCountChanged, int32 NewCount)
{
	struct _Script_DawnBeyondDeath_eventOnDeathCountChanged_Parms
	{
		int32 NewCount;
	};
	_Script_DawnBeyondDeath_eventOnDeathCountChanged_Parms Parms;
	Parms.NewCount=NewCount;
	OnDeathCountChanged.ProcessMulticastDelegate<UObject>(&Parms);
}
// ********** End Delegate FOnDeathCountChanged ****************************************************

// ********** Begin Class UDeathSystemComponent Function AcceptGrace *******************************
struct Z_Construct_UFunction_UDeathSystemComponent_AcceptGrace_Statics
{
	struct DeathSystemComponent_eventAcceptGrace_Parms
	{
		bool ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Dawn|Death" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Accept Grace and return to life. Must be in Liminal state. */" },
#endif
		{ "ModuleRelativePath", "Components/DeathSystemComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Accept Grace and return to life. Must be in Liminal state." },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Function AcceptGrace constinit property declarations ***************************
	static void NewProp_ReturnValue_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function AcceptGrace constinit property declarations *****************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function AcceptGrace Property Definitions **************************************
void Z_Construct_UFunction_UDeathSystemComponent_AcceptGrace_Statics::NewProp_ReturnValue_SetBit(void* Obj)
{
	((DeathSystemComponent_eventAcceptGrace_Parms*)Obj)->ReturnValue = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UFunction_UDeathSystemComponent_AcceptGrace_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(DeathSystemComponent_eventAcceptGrace_Parms), &Z_Construct_UFunction_UDeathSystemComponent_AcceptGrace_Statics::NewProp_ReturnValue_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_UDeathSystemComponent_AcceptGrace_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UDeathSystemComponent_AcceptGrace_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_UDeathSystemComponent_AcceptGrace_Statics::PropPointers) < 2048);
// ********** End Function AcceptGrace Property Definitions ****************************************
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_UDeathSystemComponent_AcceptGrace_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_UDeathSystemComponent, nullptr, "AcceptGrace", 	Z_Construct_UFunction_UDeathSystemComponent_AcceptGrace_Statics::PropPointers, 
	UE_ARRAY_COUNT(Z_Construct_UFunction_UDeathSystemComponent_AcceptGrace_Statics::PropPointers), 
sizeof(Z_Construct_UFunction_UDeathSystemComponent_AcceptGrace_Statics::DeathSystemComponent_eventAcceptGrace_Parms),
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_UDeathSystemComponent_AcceptGrace_Statics::Function_MetaDataParams), Z_Construct_UFunction_UDeathSystemComponent_AcceptGrace_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_UDeathSystemComponent_AcceptGrace_Statics::DeathSystemComponent_eventAcceptGrace_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UDeathSystemComponent_AcceptGrace()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_UDeathSystemComponent_AcceptGrace_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(UDeathSystemComponent::execAcceptGrace)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	*(bool*)Z_Param__Result=P_THIS->AcceptGrace();
	P_NATIVE_END;
}
// ********** End Class UDeathSystemComponent Function AcceptGrace *********************************

// ********** Begin Class UDeathSystemComponent Function IsAlive ***********************************
struct Z_Construct_UFunction_UDeathSystemComponent_IsAlive_Statics
{
	struct DeathSystemComponent_eventIsAlive_Parms
	{
		bool ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Dawn|Death" },
		{ "ModuleRelativePath", "Components/DeathSystemComponent.h" },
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
void Z_Construct_UFunction_UDeathSystemComponent_IsAlive_Statics::NewProp_ReturnValue_SetBit(void* Obj)
{
	((DeathSystemComponent_eventIsAlive_Parms*)Obj)->ReturnValue = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UFunction_UDeathSystemComponent_IsAlive_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(DeathSystemComponent_eventIsAlive_Parms), &Z_Construct_UFunction_UDeathSystemComponent_IsAlive_Statics::NewProp_ReturnValue_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_UDeathSystemComponent_IsAlive_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UDeathSystemComponent_IsAlive_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_UDeathSystemComponent_IsAlive_Statics::PropPointers) < 2048);
// ********** End Function IsAlive Property Definitions ********************************************
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_UDeathSystemComponent_IsAlive_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_UDeathSystemComponent, nullptr, "IsAlive", 	Z_Construct_UFunction_UDeathSystemComponent_IsAlive_Statics::PropPointers, 
	UE_ARRAY_COUNT(Z_Construct_UFunction_UDeathSystemComponent_IsAlive_Statics::PropPointers), 
sizeof(Z_Construct_UFunction_UDeathSystemComponent_IsAlive_Statics::DeathSystemComponent_eventIsAlive_Parms),
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x54020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_UDeathSystemComponent_IsAlive_Statics::Function_MetaDataParams), Z_Construct_UFunction_UDeathSystemComponent_IsAlive_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_UDeathSystemComponent_IsAlive_Statics::DeathSystemComponent_eventIsAlive_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UDeathSystemComponent_IsAlive()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_UDeathSystemComponent_IsAlive_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(UDeathSystemComponent::execIsAlive)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	*(bool*)Z_Param__Result=P_THIS->IsAlive();
	P_NATIVE_END;
}
// ********** End Class UDeathSystemComponent Function IsAlive *************************************

// ********** Begin Class UDeathSystemComponent Function IsInLiminal *******************************
struct Z_Construct_UFunction_UDeathSystemComponent_IsInLiminal_Statics
{
	struct DeathSystemComponent_eventIsInLiminal_Parms
	{
		bool ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Dawn|Death" },
		{ "ModuleRelativePath", "Components/DeathSystemComponent.h" },
	};
#endif // WITH_METADATA

// ********** Begin Function IsInLiminal constinit property declarations ***************************
	static void NewProp_ReturnValue_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function IsInLiminal constinit property declarations *****************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function IsInLiminal Property Definitions **************************************
void Z_Construct_UFunction_UDeathSystemComponent_IsInLiminal_Statics::NewProp_ReturnValue_SetBit(void* Obj)
{
	((DeathSystemComponent_eventIsInLiminal_Parms*)Obj)->ReturnValue = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UFunction_UDeathSystemComponent_IsInLiminal_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(DeathSystemComponent_eventIsInLiminal_Parms), &Z_Construct_UFunction_UDeathSystemComponent_IsInLiminal_Statics::NewProp_ReturnValue_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_UDeathSystemComponent_IsInLiminal_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UDeathSystemComponent_IsInLiminal_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_UDeathSystemComponent_IsInLiminal_Statics::PropPointers) < 2048);
// ********** End Function IsInLiminal Property Definitions ****************************************
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_UDeathSystemComponent_IsInLiminal_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_UDeathSystemComponent, nullptr, "IsInLiminal", 	Z_Construct_UFunction_UDeathSystemComponent_IsInLiminal_Statics::PropPointers, 
	UE_ARRAY_COUNT(Z_Construct_UFunction_UDeathSystemComponent_IsInLiminal_Statics::PropPointers), 
sizeof(Z_Construct_UFunction_UDeathSystemComponent_IsInLiminal_Statics::DeathSystemComponent_eventIsInLiminal_Parms),
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x54020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_UDeathSystemComponent_IsInLiminal_Statics::Function_MetaDataParams), Z_Construct_UFunction_UDeathSystemComponent_IsInLiminal_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_UDeathSystemComponent_IsInLiminal_Statics::DeathSystemComponent_eventIsInLiminal_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UDeathSystemComponent_IsInLiminal()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_UDeathSystemComponent_IsInLiminal_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(UDeathSystemComponent::execIsInLiminal)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	*(bool*)Z_Param__Result=P_THIS->IsInLiminal();
	P_NATIVE_END;
}
// ********** End Class UDeathSystemComponent Function IsInLiminal *********************************

// ********** Begin Class UDeathSystemComponent Function SetShrineLocation *************************
struct Z_Construct_UFunction_UDeathSystemComponent_SetShrineLocation_Statics
{
	struct DeathSystemComponent_eventSetShrineLocation_Parms
	{
		FVector Location;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Dawn|Death" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Record the last shrine touched for resurrection position */" },
#endif
		{ "ModuleRelativePath", "Components/DeathSystemComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Record the last shrine touched for resurrection position" },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Function SetShrineLocation constinit property declarations *********************
	static const UECodeGen_Private::FStructPropertyParams NewProp_Location;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function SetShrineLocation constinit property declarations ***********************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function SetShrineLocation Property Definitions ********************************
const UECodeGen_Private::FStructPropertyParams Z_Construct_UFunction_UDeathSystemComponent_SetShrineLocation_Statics::NewProp_Location = { "Location", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(DeathSystemComponent_eventSetShrineLocation_Parms, Location), Z_Construct_UScriptStruct_FVector, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_UDeathSystemComponent_SetShrineLocation_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UDeathSystemComponent_SetShrineLocation_Statics::NewProp_Location,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_UDeathSystemComponent_SetShrineLocation_Statics::PropPointers) < 2048);
// ********** End Function SetShrineLocation Property Definitions **********************************
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_UDeathSystemComponent_SetShrineLocation_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_UDeathSystemComponent, nullptr, "SetShrineLocation", 	Z_Construct_UFunction_UDeathSystemComponent_SetShrineLocation_Statics::PropPointers, 
	UE_ARRAY_COUNT(Z_Construct_UFunction_UDeathSystemComponent_SetShrineLocation_Statics::PropPointers), 
sizeof(Z_Construct_UFunction_UDeathSystemComponent_SetShrineLocation_Statics::DeathSystemComponent_eventSetShrineLocation_Parms),
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04820401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_UDeathSystemComponent_SetShrineLocation_Statics::Function_MetaDataParams), Z_Construct_UFunction_UDeathSystemComponent_SetShrineLocation_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_UDeathSystemComponent_SetShrineLocation_Statics::DeathSystemComponent_eventSetShrineLocation_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UDeathSystemComponent_SetShrineLocation()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_UDeathSystemComponent_SetShrineLocation_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(UDeathSystemComponent::execSetShrineLocation)
{
	P_GET_STRUCT(FVector,Z_Param_Location);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->SetShrineLocation(Z_Param_Location);
	P_NATIVE_END;
}
// ********** End Class UDeathSystemComponent Function SetShrineLocation ***************************

// ********** Begin Class UDeathSystemComponent Function TriggerDeath ******************************
struct Z_Construct_UFunction_UDeathSystemComponent_TriggerDeath_Statics
{
	struct DeathSystemComponent_eventTriggerDeath_Parms
	{
		FVector DeathLocation;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Dawn|Death" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Trigger death \xe2\x80\x94 enters Liminal state. Call when health reaches zero. */" },
#endif
		{ "ModuleRelativePath", "Components/DeathSystemComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Trigger death \xe2\x80\x94 enters Liminal state. Call when health reaches zero." },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Function TriggerDeath constinit property declarations **************************
	static const UECodeGen_Private::FStructPropertyParams NewProp_DeathLocation;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function TriggerDeath constinit property declarations ****************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function TriggerDeath Property Definitions *************************************
const UECodeGen_Private::FStructPropertyParams Z_Construct_UFunction_UDeathSystemComponent_TriggerDeath_Statics::NewProp_DeathLocation = { "DeathLocation", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(DeathSystemComponent_eventTriggerDeath_Parms, DeathLocation), Z_Construct_UScriptStruct_FVector, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_UDeathSystemComponent_TriggerDeath_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UDeathSystemComponent_TriggerDeath_Statics::NewProp_DeathLocation,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_UDeathSystemComponent_TriggerDeath_Statics::PropPointers) < 2048);
// ********** End Function TriggerDeath Property Definitions ***************************************
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_UDeathSystemComponent_TriggerDeath_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_UDeathSystemComponent, nullptr, "TriggerDeath", 	Z_Construct_UFunction_UDeathSystemComponent_TriggerDeath_Statics::PropPointers, 
	UE_ARRAY_COUNT(Z_Construct_UFunction_UDeathSystemComponent_TriggerDeath_Statics::PropPointers), 
sizeof(Z_Construct_UFunction_UDeathSystemComponent_TriggerDeath_Statics::DeathSystemComponent_eventTriggerDeath_Parms),
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04820401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_UDeathSystemComponent_TriggerDeath_Statics::Function_MetaDataParams), Z_Construct_UFunction_UDeathSystemComponent_TriggerDeath_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_UDeathSystemComponent_TriggerDeath_Statics::DeathSystemComponent_eventTriggerDeath_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UDeathSystemComponent_TriggerDeath()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_UDeathSystemComponent_TriggerDeath_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(UDeathSystemComponent::execTriggerDeath)
{
	P_GET_STRUCT(FVector,Z_Param_DeathLocation);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->TriggerDeath(Z_Param_DeathLocation);
	P_NATIVE_END;
}
// ********** End Class UDeathSystemComponent Function TriggerDeath ********************************

// ********** Begin Class UDeathSystemComponent ****************************************************
FClassRegistrationInfo Z_Registration_Info_UClass_UDeathSystemComponent;
UClass* UDeathSystemComponent::GetPrivateStaticClass()
{
	using TClass = UDeathSystemComponent;
	if (!Z_Registration_Info_UClass_UDeathSystemComponent.InnerSingleton)
	{
		GetPrivateStaticClassBody(
			TClass::StaticPackage(),
			TEXT("DeathSystemComponent"),
			Z_Registration_Info_UClass_UDeathSystemComponent.InnerSingleton,
			StaticRegisterNativesUDeathSystemComponent,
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
	return Z_Registration_Info_UClass_UDeathSystemComponent.InnerSingleton;
}
UClass* Z_Construct_UClass_UDeathSystemComponent_NoRegister()
{
	return UDeathSystemComponent::GetPrivateStaticClass();
}
struct Z_Construct_UClass_UDeathSystemComponent_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Class_MetaDataParams[] = {
		{ "BlueprintSpawnableComponent", "" },
		{ "ClassGroupNames", "DawnBeyondDeath" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * UDeathSystemComponent\n * Manages Auren's death and return cycle.\n * Death leads to a Liminal state \xe2\x80\x94 a threshold between worlds.\n * Grace can pull Auren back. Without Grace, departure is permanent.\n */" },
#endif
		{ "IncludePath", "Components/DeathSystemComponent.h" },
		{ "ModuleRelativePath", "Components/DeathSystemComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "UDeathSystemComponent\nManages Auren's death and return cycle.\nDeath leads to a Liminal state \xe2\x80\x94 a threshold between worlds.\nGrace can pull Auren back. Without Grace, departure is permanent." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_OnDeathStateChanged_MetaData[] = {
		{ "Category", "Dawn|Death" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// \xe2\x94\x80\xe2\x94\x80 Events \xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\n" },
#endif
		{ "ModuleRelativePath", "Components/DeathSystemComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "\xe2\x94\x80\xe2\x94\x80 Events \xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_OnDeathCountChanged_MetaData[] = {
		{ "Category", "Dawn|Death" },
		{ "ModuleRelativePath", "Components/DeathSystemComponent.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_LiminalWindowSeconds_MetaData[] = {
		{ "Category", "Dawn|Death" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** How long the liminal window stays open before departure */" },
#endif
		{ "ModuleRelativePath", "Components/DeathSystemComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "How long the liminal window stays open before departure" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_LastShrineLocation_MetaData[] = {
		{ "Category", "Dawn|Death" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Location to return to on resurrection */" },
#endif
		{ "ModuleRelativePath", "Components/DeathSystemComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Location to return to on resurrection" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_DeathState_MetaData[] = {
		{ "Category", "Dawn|Death" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// \xe2\x94\x80\xe2\x94\x80 State \xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\n" },
#endif
		{ "ModuleRelativePath", "Components/DeathSystemComponent.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "\xe2\x94\x80\xe2\x94\x80 State \xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_DeathCount_MetaData[] = {
		{ "Category", "Dawn|Death" },
		{ "ModuleRelativePath", "Components/DeathSystemComponent.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_LiminalTimeRemaining_MetaData[] = {
		{ "Category", "Dawn|Death" },
		{ "ModuleRelativePath", "Components/DeathSystemComponent.h" },
	};
#endif // WITH_METADATA

// ********** Begin Class UDeathSystemComponent constinit property declarations ********************
	static const UECodeGen_Private::FMulticastDelegatePropertyParams NewProp_OnDeathStateChanged;
	static const UECodeGen_Private::FMulticastDelegatePropertyParams NewProp_OnDeathCountChanged;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_LiminalWindowSeconds;
	static const UECodeGen_Private::FStructPropertyParams NewProp_LastShrineLocation;
	static const UECodeGen_Private::FBytePropertyParams NewProp_DeathState_Underlying;
	static const UECodeGen_Private::FEnumPropertyParams NewProp_DeathState;
	static const UECodeGen_Private::FIntPropertyParams NewProp_DeathCount;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_LiminalTimeRemaining;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Class UDeathSystemComponent constinit property declarations **********************
	static constexpr UE::CodeGen::FClassNativeFunction Funcs[] = {
		{ .NameUTF8 = UTF8TEXT("AcceptGrace"), .Pointer = &UDeathSystemComponent::execAcceptGrace },
		{ .NameUTF8 = UTF8TEXT("IsAlive"), .Pointer = &UDeathSystemComponent::execIsAlive },
		{ .NameUTF8 = UTF8TEXT("IsInLiminal"), .Pointer = &UDeathSystemComponent::execIsInLiminal },
		{ .NameUTF8 = UTF8TEXT("SetShrineLocation"), .Pointer = &UDeathSystemComponent::execSetShrineLocation },
		{ .NameUTF8 = UTF8TEXT("TriggerDeath"), .Pointer = &UDeathSystemComponent::execTriggerDeath },
	};
	static UObject* (*const DependentSingletons[])();
	static constexpr FClassFunctionLinkInfo FuncInfo[] = {
		{ &Z_Construct_UFunction_UDeathSystemComponent_AcceptGrace, "AcceptGrace" }, // 398188068
		{ &Z_Construct_UFunction_UDeathSystemComponent_IsAlive, "IsAlive" }, // 3896583154
		{ &Z_Construct_UFunction_UDeathSystemComponent_IsInLiminal, "IsInLiminal" }, // 1721079263
		{ &Z_Construct_UFunction_UDeathSystemComponent_SetShrineLocation, "SetShrineLocation" }, // 2158219061
		{ &Z_Construct_UFunction_UDeathSystemComponent_TriggerDeath, "TriggerDeath" }, // 1693929562
	};
	static_assert(UE_ARRAY_COUNT(FuncInfo) < 2048);
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<UDeathSystemComponent>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
}; // struct Z_Construct_UClass_UDeathSystemComponent_Statics

// ********** Begin Class UDeathSystemComponent Property Definitions *******************************
const UECodeGen_Private::FMulticastDelegatePropertyParams Z_Construct_UClass_UDeathSystemComponent_Statics::NewProp_OnDeathStateChanged = { "OnDeathStateChanged", nullptr, (EPropertyFlags)0x0010000010080000, UECodeGen_Private::EPropertyGenFlags::InlineMulticastDelegate, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UDeathSystemComponent, OnDeathStateChanged), Z_Construct_UDelegateFunction_DawnBeyondDeath_OnDeathStateChanged__DelegateSignature, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_OnDeathStateChanged_MetaData), NewProp_OnDeathStateChanged_MetaData) }; // 530229289
const UECodeGen_Private::FMulticastDelegatePropertyParams Z_Construct_UClass_UDeathSystemComponent_Statics::NewProp_OnDeathCountChanged = { "OnDeathCountChanged", nullptr, (EPropertyFlags)0x0010000010080000, UECodeGen_Private::EPropertyGenFlags::InlineMulticastDelegate, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UDeathSystemComponent, OnDeathCountChanged), Z_Construct_UDelegateFunction_DawnBeyondDeath_OnDeathCountChanged__DelegateSignature, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_OnDeathCountChanged_MetaData), NewProp_OnDeathCountChanged_MetaData) }; // 3304301848
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UDeathSystemComponent_Statics::NewProp_LiminalWindowSeconds = { "LiminalWindowSeconds", nullptr, (EPropertyFlags)0x0010000000000015, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UDeathSystemComponent, LiminalWindowSeconds), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_LiminalWindowSeconds_MetaData), NewProp_LiminalWindowSeconds_MetaData) };
const UECodeGen_Private::FStructPropertyParams Z_Construct_UClass_UDeathSystemComponent_Statics::NewProp_LastShrineLocation = { "LastShrineLocation", nullptr, (EPropertyFlags)0x0010000000020015, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UDeathSystemComponent, LastShrineLocation), Z_Construct_UScriptStruct_FVector, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_LastShrineLocation_MetaData), NewProp_LastShrineLocation_MetaData) };
const UECodeGen_Private::FBytePropertyParams Z_Construct_UClass_UDeathSystemComponent_Statics::NewProp_DeathState_Underlying = { "UnderlyingType", nullptr, (EPropertyFlags)0x0000000000000000, UECodeGen_Private::EPropertyGenFlags::Byte, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, 0, nullptr, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FEnumPropertyParams Z_Construct_UClass_UDeathSystemComponent_Statics::NewProp_DeathState = { "DeathState", nullptr, (EPropertyFlags)0x0010000000020015, UECodeGen_Private::EPropertyGenFlags::Enum, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UDeathSystemComponent, DeathState), Z_Construct_UEnum_DawnBeyondDeath_EDeathState, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_DeathState_MetaData), NewProp_DeathState_MetaData) }; // 3193483068
const UECodeGen_Private::FIntPropertyParams Z_Construct_UClass_UDeathSystemComponent_Statics::NewProp_DeathCount = { "DeathCount", nullptr, (EPropertyFlags)0x0010000000020015, UECodeGen_Private::EPropertyGenFlags::Int, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UDeathSystemComponent, DeathCount), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_DeathCount_MetaData), NewProp_DeathCount_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UDeathSystemComponent_Statics::NewProp_LiminalTimeRemaining = { "LiminalTimeRemaining", nullptr, (EPropertyFlags)0x0010000000020015, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UDeathSystemComponent, LiminalTimeRemaining), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_LiminalTimeRemaining_MetaData), NewProp_LiminalTimeRemaining_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UClass_UDeathSystemComponent_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UDeathSystemComponent_Statics::NewProp_OnDeathStateChanged,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UDeathSystemComponent_Statics::NewProp_OnDeathCountChanged,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UDeathSystemComponent_Statics::NewProp_LiminalWindowSeconds,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UDeathSystemComponent_Statics::NewProp_LastShrineLocation,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UDeathSystemComponent_Statics::NewProp_DeathState_Underlying,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UDeathSystemComponent_Statics::NewProp_DeathState,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UDeathSystemComponent_Statics::NewProp_DeathCount,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UDeathSystemComponent_Statics::NewProp_LiminalTimeRemaining,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_UDeathSystemComponent_Statics::PropPointers) < 2048);
// ********** End Class UDeathSystemComponent Property Definitions *********************************
UObject* (*const Z_Construct_UClass_UDeathSystemComponent_Statics::DependentSingletons[])() = {
	(UObject* (*)())Z_Construct_UClass_UActorComponent,
	(UObject* (*)())Z_Construct_UPackage__Script_DawnBeyondDeath,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_UDeathSystemComponent_Statics::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams Z_Construct_UClass_UDeathSystemComponent_Statics::ClassParams = {
	&UDeathSystemComponent::StaticClass,
	"Engine",
	&StaticCppClassTypeInfo,
	DependentSingletons,
	FuncInfo,
	Z_Construct_UClass_UDeathSystemComponent_Statics::PropPointers,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	UE_ARRAY_COUNT(FuncInfo),
	UE_ARRAY_COUNT(Z_Construct_UClass_UDeathSystemComponent_Statics::PropPointers),
	0,
	0x00B000A4u,
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UClass_UDeathSystemComponent_Statics::Class_MetaDataParams), Z_Construct_UClass_UDeathSystemComponent_Statics::Class_MetaDataParams)
};
void UDeathSystemComponent::StaticRegisterNativesUDeathSystemComponent()
{
	UClass* Class = UDeathSystemComponent::StaticClass();
	FNativeFunctionRegistrar::RegisterFunctions(Class, MakeConstArrayView(Z_Construct_UClass_UDeathSystemComponent_Statics::Funcs));
}
UClass* Z_Construct_UClass_UDeathSystemComponent()
{
	if (!Z_Registration_Info_UClass_UDeathSystemComponent.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_UDeathSystemComponent.OuterSingleton, Z_Construct_UClass_UDeathSystemComponent_Statics::ClassParams);
	}
	return Z_Registration_Info_UClass_UDeathSystemComponent.OuterSingleton;
}
DEFINE_VTABLE_PTR_HELPER_CTOR_NS(, UDeathSystemComponent);
UDeathSystemComponent::~UDeathSystemComponent() {}
// ********** End Class UDeathSystemComponent ******************************************************

// ********** Begin Registration *******************************************************************
struct Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_DeathSystemComponent_h__Script_DawnBeyondDeath_Statics
{
	static constexpr FEnumRegisterCompiledInInfo EnumInfo[] = {
		{ EDeathState_StaticEnum, TEXT("EDeathState"), &Z_Registration_Info_UEnum_EDeathState, CONSTRUCT_RELOAD_VERSION_INFO(FEnumReloadVersionInfo, 3193483068U) },
	};
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_UDeathSystemComponent, UDeathSystemComponent::StaticClass, TEXT("UDeathSystemComponent"), &Z_Registration_Info_UClass_UDeathSystemComponent, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(UDeathSystemComponent), 2610489181U) },
	};
}; // Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_DeathSystemComponent_h__Script_DawnBeyondDeath_Statics 
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_DeathSystemComponent_h__Script_DawnBeyondDeath_108116733{
	TEXT("/Script/DawnBeyondDeath"),
	Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_DeathSystemComponent_h__Script_DawnBeyondDeath_Statics::ClassInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_DeathSystemComponent_h__Script_DawnBeyondDeath_Statics::ClassInfo),
	nullptr, 0,
	Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_DeathSystemComponent_h__Script_DawnBeyondDeath_Statics::EnumInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Components_DeathSystemComponent_h__Script_DawnBeyondDeath_Statics::EnumInfo),
};
// ********** End Registration *********************************************************************

PRAGMA_ENABLE_DEPRECATION_WARNINGS
