// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "BeamAbility.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
static_assert(!UE_WITH_CONSTINIT_UOBJECT, "This generated code can only be compiled with !UE_WITH_CONSTINIT_OBJECT");
void EmptyLinkFunctionForGeneratedCodeBeamAbility() {}

// ********** Begin Cross Module References ********************************************************
DAWNBEYONDDEATH_API UClass* Z_Construct_UClass_UBeamAbility();
DAWNBEYONDDEATH_API UClass* Z_Construct_UClass_UBeamAbility_NoRegister();
DAWNBEYONDDEATH_API UFunction* Z_Construct_UDelegateFunction_UBeamAbility_OnBeamStateChanged__DelegateSignature();
ENGINE_API UClass* Z_Construct_UClass_UActorComponent();
UPackage* Z_Construct_UPackage__Script_DawnBeyondDeath();
// ********** End Cross Module References **********************************************************

// ********** Begin Delegate FOnBeamStateChanged ***************************************************
struct Z_Construct_UDelegateFunction_UBeamAbility_OnBeamStateChanged__DelegateSignature_Statics
{
	struct BeamAbility_eventOnBeamStateChanged_Parms
	{
		bool bActive;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Broadcast when beam state changes \xe2\x80\x94 wire up VFX/SFX in Blueprint */" },
#endif
		{ "ModuleRelativePath", "Abilities/BeamAbility.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Broadcast when beam state changes \xe2\x80\x94 wire up VFX/SFX in Blueprint" },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Delegate FOnBeamStateChanged constinit property declarations *******************
	static void NewProp_bActive_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bActive;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Delegate FOnBeamStateChanged constinit property declarations *********************
	static const UECodeGen_Private::FDelegateFunctionParams FuncParams;
};

// ********** Begin Delegate FOnBeamStateChanged Property Definitions ******************************
void Z_Construct_UDelegateFunction_UBeamAbility_OnBeamStateChanged__DelegateSignature_Statics::NewProp_bActive_SetBit(void* Obj)
{
	((BeamAbility_eventOnBeamStateChanged_Parms*)Obj)->bActive = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UDelegateFunction_UBeamAbility_OnBeamStateChanged__DelegateSignature_Statics::NewProp_bActive = { "bActive", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(BeamAbility_eventOnBeamStateChanged_Parms), &Z_Construct_UDelegateFunction_UBeamAbility_OnBeamStateChanged__DelegateSignature_Statics::NewProp_bActive_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UDelegateFunction_UBeamAbility_OnBeamStateChanged__DelegateSignature_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UDelegateFunction_UBeamAbility_OnBeamStateChanged__DelegateSignature_Statics::NewProp_bActive,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UDelegateFunction_UBeamAbility_OnBeamStateChanged__DelegateSignature_Statics::PropPointers) < 2048);
// ********** End Delegate FOnBeamStateChanged Property Definitions ********************************
const UECodeGen_Private::FDelegateFunctionParams Z_Construct_UDelegateFunction_UBeamAbility_OnBeamStateChanged__DelegateSignature_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_UBeamAbility, nullptr, "OnBeamStateChanged__DelegateSignature", 	Z_Construct_UDelegateFunction_UBeamAbility_OnBeamStateChanged__DelegateSignature_Statics::PropPointers, 
	UE_ARRAY_COUNT(Z_Construct_UDelegateFunction_UBeamAbility_OnBeamStateChanged__DelegateSignature_Statics::PropPointers), 
sizeof(Z_Construct_UDelegateFunction_UBeamAbility_OnBeamStateChanged__DelegateSignature_Statics::BeamAbility_eventOnBeamStateChanged_Parms),
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00130000, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UDelegateFunction_UBeamAbility_OnBeamStateChanged__DelegateSignature_Statics::Function_MetaDataParams), Z_Construct_UDelegateFunction_UBeamAbility_OnBeamStateChanged__DelegateSignature_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UDelegateFunction_UBeamAbility_OnBeamStateChanged__DelegateSignature_Statics::BeamAbility_eventOnBeamStateChanged_Parms) < MAX_uint16);
UFunction* Z_Construct_UDelegateFunction_UBeamAbility_OnBeamStateChanged__DelegateSignature()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUDelegateFunction(&ReturnFunction, Z_Construct_UDelegateFunction_UBeamAbility_OnBeamStateChanged__DelegateSignature_Statics::FuncParams);
	}
	return ReturnFunction;
}
void UBeamAbility::FOnBeamStateChanged_DelegateWrapper(const FMulticastScriptDelegate& OnBeamStateChanged, bool bActive)
{
	struct BeamAbility_eventOnBeamStateChanged_Parms
	{
		bool bActive;
	};
	BeamAbility_eventOnBeamStateChanged_Parms Parms;
	Parms.bActive=bActive ? true : false;
	OnBeamStateChanged.ProcessMulticastDelegate<UObject>(&Parms);
}
// ********** End Delegate FOnBeamStateChanged *****************************************************

// ********** Begin Class UBeamAbility Function StartBeam ******************************************
struct Z_Construct_UFunction_UBeamAbility_StartBeam_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Dawn|Beam" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Begin firing the beam (call on input Started) */" },
#endif
		{ "ModuleRelativePath", "Abilities/BeamAbility.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Begin firing the beam (call on input Started)" },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Function StartBeam constinit property declarations *****************************
// ********** End Function StartBeam constinit property declarations *******************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_UBeamAbility_StartBeam_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_UBeamAbility, nullptr, "StartBeam", 	nullptr, 
	0, 
0,
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_UBeamAbility_StartBeam_Statics::Function_MetaDataParams), Z_Construct_UFunction_UBeamAbility_StartBeam_Statics::Function_MetaDataParams)},  };
UFunction* Z_Construct_UFunction_UBeamAbility_StartBeam()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_UBeamAbility_StartBeam_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(UBeamAbility::execStartBeam)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->StartBeam();
	P_NATIVE_END;
}
// ********** End Class UBeamAbility Function StartBeam ********************************************

// ********** Begin Class UBeamAbility Function StopBeam *******************************************
struct Z_Construct_UFunction_UBeamAbility_StopBeam_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Dawn|Beam" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Release the beam (call on input Completed/Canceled) */" },
#endif
		{ "ModuleRelativePath", "Abilities/BeamAbility.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Release the beam (call on input Completed/Canceled)" },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Function StopBeam constinit property declarations ******************************
// ********** End Function StopBeam constinit property declarations ********************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_UBeamAbility_StopBeam_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_UBeamAbility, nullptr, "StopBeam", 	nullptr, 
	0, 
0,
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_UBeamAbility_StopBeam_Statics::Function_MetaDataParams), Z_Construct_UFunction_UBeamAbility_StopBeam_Statics::Function_MetaDataParams)},  };
UFunction* Z_Construct_UFunction_UBeamAbility_StopBeam()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_UBeamAbility_StopBeam_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(UBeamAbility::execStopBeam)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->StopBeam();
	P_NATIVE_END;
}
// ********** End Class UBeamAbility Function StopBeam *********************************************

// ********** Begin Class UBeamAbility *************************************************************
FClassRegistrationInfo Z_Registration_Info_UClass_UBeamAbility;
UClass* UBeamAbility::GetPrivateStaticClass()
{
	using TClass = UBeamAbility;
	if (!Z_Registration_Info_UClass_UBeamAbility.InnerSingleton)
	{
		GetPrivateStaticClassBody(
			TClass::StaticPackage(),
			TEXT("BeamAbility"),
			Z_Registration_Info_UClass_UBeamAbility.InnerSingleton,
			StaticRegisterNativesUBeamAbility,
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
	return Z_Registration_Info_UClass_UBeamAbility.InnerSingleton;
}
UClass* Z_Construct_UClass_UBeamAbility_NoRegister()
{
	return UBeamAbility::GetPrivateStaticClass();
}
struct Z_Construct_UClass_UBeamAbility_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Class_MetaDataParams[] = {
		{ "BlueprintSpawnableComponent", "" },
		{ "ClassGroupNames", "Dawn" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * UBeamAbility\n * Sustained directed beam of light (hold Right Mouse Button).\n * Continuously damages a targeted enemy. Drains Auren's Light while active.\n * Locked when Light drops below LightLockThreshold.\n * If held on a Corrupt until HP reaches 0 \xe2\x86\x92 purification fires instead of\n * standard dissolution (the Corrupt's OnBeamKilled delegate is broadcast).\n * GDD \xc2\xa7""8.3 \xe2\x80\x94 Beam\n */" },
#endif
		{ "IncludePath", "Abilities/BeamAbility.h" },
		{ "ModuleRelativePath", "Abilities/BeamAbility.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "UBeamAbility\nSustained directed beam of light (hold Right Mouse Button).\nContinuously damages a targeted enemy. Drains Auren's Light while active.\nLocked when Light drops below LightLockThreshold.\nIf held on a Corrupt until HP reaches 0 \xe2\x86\x92 purification fires instead of\nstandard dissolution (the Corrupt's OnBeamKilled delegate is broadcast).\nGDD \xc2\xa7""8.3 \xe2\x80\x94 Beam" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_BeamRange_MetaData[] = {
		{ "Category", "Dawn|Beam" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Maximum trace distance for the beam */" },
#endif
		{ "ModuleRelativePath", "Abilities/BeamAbility.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Maximum trace distance for the beam" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_DamagePerSecond_MetaData[] = {
		{ "Category", "Dawn|Beam" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Damage per second while beam is held on a target */" },
#endif
		{ "ModuleRelativePath", "Abilities/BeamAbility.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Damage per second while beam is held on a target" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_LightDrainPerSecond_MetaData[] = {
		{ "Category", "Dawn|Beam" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Normalised light drained per second while beam is active (0\xe2\x80\x93""1) */" },
#endif
		{ "ModuleRelativePath", "Abilities/BeamAbility.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Normalised light drained per second while beam is active (0\xe2\x80\x93""1)" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_LightLockThreshold_MetaData[] = {
		{ "Category", "Dawn|Beam" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Beam locks when Light drops below this normalised value */" },
#endif
		{ "ModuleRelativePath", "Abilities/BeamAbility.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Beam locks when Light drops below this normalised value" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bBeamActive_MetaData[] = {
		{ "Category", "Dawn|Beam" },
		{ "ModuleRelativePath", "Abilities/BeamAbility.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_OnBeamStateChanged_MetaData[] = {
		{ "Category", "Dawn|Beam" },
		{ "ModuleRelativePath", "Abilities/BeamAbility.h" },
	};
#endif // WITH_METADATA

// ********** Begin Class UBeamAbility constinit property declarations *****************************
	static const UECodeGen_Private::FFloatPropertyParams NewProp_BeamRange;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_DamagePerSecond;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_LightDrainPerSecond;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_LightLockThreshold;
	static void NewProp_bBeamActive_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bBeamActive;
	static const UECodeGen_Private::FMulticastDelegatePropertyParams NewProp_OnBeamStateChanged;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Class UBeamAbility constinit property declarations *******************************
	static constexpr UE::CodeGen::FClassNativeFunction Funcs[] = {
		{ .NameUTF8 = UTF8TEXT("StartBeam"), .Pointer = &UBeamAbility::execStartBeam },
		{ .NameUTF8 = UTF8TEXT("StopBeam"), .Pointer = &UBeamAbility::execStopBeam },
	};
	static UObject* (*const DependentSingletons[])();
	static constexpr FClassFunctionLinkInfo FuncInfo[] = {
		{ &Z_Construct_UDelegateFunction_UBeamAbility_OnBeamStateChanged__DelegateSignature, "OnBeamStateChanged__DelegateSignature" }, // 245880144
		{ &Z_Construct_UFunction_UBeamAbility_StartBeam, "StartBeam" }, // 589231663
		{ &Z_Construct_UFunction_UBeamAbility_StopBeam, "StopBeam" }, // 2088034164
	};
	static_assert(UE_ARRAY_COUNT(FuncInfo) < 2048);
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<UBeamAbility>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
}; // struct Z_Construct_UClass_UBeamAbility_Statics

// ********** Begin Class UBeamAbility Property Definitions ****************************************
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UBeamAbility_Statics::NewProp_BeamRange = { "BeamRange", nullptr, (EPropertyFlags)0x0010000000000015, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UBeamAbility, BeamRange), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_BeamRange_MetaData), NewProp_BeamRange_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UBeamAbility_Statics::NewProp_DamagePerSecond = { "DamagePerSecond", nullptr, (EPropertyFlags)0x0010000000000015, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UBeamAbility, DamagePerSecond), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_DamagePerSecond_MetaData), NewProp_DamagePerSecond_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UBeamAbility_Statics::NewProp_LightDrainPerSecond = { "LightDrainPerSecond", nullptr, (EPropertyFlags)0x0010000000000015, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UBeamAbility, LightDrainPerSecond), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_LightDrainPerSecond_MetaData), NewProp_LightDrainPerSecond_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UBeamAbility_Statics::NewProp_LightLockThreshold = { "LightLockThreshold", nullptr, (EPropertyFlags)0x0010000000000015, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UBeamAbility, LightLockThreshold), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_LightLockThreshold_MetaData), NewProp_LightLockThreshold_MetaData) };
void Z_Construct_UClass_UBeamAbility_Statics::NewProp_bBeamActive_SetBit(void* Obj)
{
	((UBeamAbility*)Obj)->bBeamActive = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UClass_UBeamAbility_Statics::NewProp_bBeamActive = { "bBeamActive", nullptr, (EPropertyFlags)0x0010000000020015, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(UBeamAbility), &Z_Construct_UClass_UBeamAbility_Statics::NewProp_bBeamActive_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bBeamActive_MetaData), NewProp_bBeamActive_MetaData) };
const UECodeGen_Private::FMulticastDelegatePropertyParams Z_Construct_UClass_UBeamAbility_Statics::NewProp_OnBeamStateChanged = { "OnBeamStateChanged", nullptr, (EPropertyFlags)0x0010000010080000, UECodeGen_Private::EPropertyGenFlags::InlineMulticastDelegate, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UBeamAbility, OnBeamStateChanged), Z_Construct_UDelegateFunction_UBeamAbility_OnBeamStateChanged__DelegateSignature, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_OnBeamStateChanged_MetaData), NewProp_OnBeamStateChanged_MetaData) }; // 245880144
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UClass_UBeamAbility_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UBeamAbility_Statics::NewProp_BeamRange,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UBeamAbility_Statics::NewProp_DamagePerSecond,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UBeamAbility_Statics::NewProp_LightDrainPerSecond,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UBeamAbility_Statics::NewProp_LightLockThreshold,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UBeamAbility_Statics::NewProp_bBeamActive,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UBeamAbility_Statics::NewProp_OnBeamStateChanged,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_UBeamAbility_Statics::PropPointers) < 2048);
// ********** End Class UBeamAbility Property Definitions ******************************************
UObject* (*const Z_Construct_UClass_UBeamAbility_Statics::DependentSingletons[])() = {
	(UObject* (*)())Z_Construct_UClass_UActorComponent,
	(UObject* (*)())Z_Construct_UPackage__Script_DawnBeyondDeath,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_UBeamAbility_Statics::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams Z_Construct_UClass_UBeamAbility_Statics::ClassParams = {
	&UBeamAbility::StaticClass,
	"Engine",
	&StaticCppClassTypeInfo,
	DependentSingletons,
	FuncInfo,
	Z_Construct_UClass_UBeamAbility_Statics::PropPointers,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	UE_ARRAY_COUNT(FuncInfo),
	UE_ARRAY_COUNT(Z_Construct_UClass_UBeamAbility_Statics::PropPointers),
	0,
	0x00B000A4u,
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UClass_UBeamAbility_Statics::Class_MetaDataParams), Z_Construct_UClass_UBeamAbility_Statics::Class_MetaDataParams)
};
void UBeamAbility::StaticRegisterNativesUBeamAbility()
{
	UClass* Class = UBeamAbility::StaticClass();
	FNativeFunctionRegistrar::RegisterFunctions(Class, MakeConstArrayView(Z_Construct_UClass_UBeamAbility_Statics::Funcs));
}
UClass* Z_Construct_UClass_UBeamAbility()
{
	if (!Z_Registration_Info_UClass_UBeamAbility.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_UBeamAbility.OuterSingleton, Z_Construct_UClass_UBeamAbility_Statics::ClassParams);
	}
	return Z_Registration_Info_UClass_UBeamAbility.OuterSingleton;
}
DEFINE_VTABLE_PTR_HELPER_CTOR_NS(, UBeamAbility);
UBeamAbility::~UBeamAbility() {}
// ********** End Class UBeamAbility ***************************************************************

// ********** Begin Registration *******************************************************************
struct Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Abilities_BeamAbility_h__Script_DawnBeyondDeath_Statics
{
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_UBeamAbility, UBeamAbility::StaticClass, TEXT("UBeamAbility"), &Z_Registration_Info_UClass_UBeamAbility, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(UBeamAbility), 4289737154U) },
	};
}; // Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Abilities_BeamAbility_h__Script_DawnBeyondDeath_Statics 
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Abilities_BeamAbility_h__Script_DawnBeyondDeath_495238823{
	TEXT("/Script/DawnBeyondDeath"),
	Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Abilities_BeamAbility_h__Script_DawnBeyondDeath_Statics::ClassInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Abilities_BeamAbility_h__Script_DawnBeyondDeath_Statics::ClassInfo),
	nullptr, 0,
	nullptr, 0,
};
// ********** End Registration *********************************************************************

PRAGMA_ENABLE_DEPRECATION_WARNINGS
