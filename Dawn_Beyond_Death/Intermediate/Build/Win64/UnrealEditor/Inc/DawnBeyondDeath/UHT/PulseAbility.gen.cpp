// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "PulseAbility.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
static_assert(!UE_WITH_CONSTINIT_UOBJECT, "This generated code can only be compiled with !UE_WITH_CONSTINIT_OBJECT");
void EmptyLinkFunctionForGeneratedCodePulseAbility() {}

// ********** Begin Cross Module References ********************************************************
DAWNBEYONDDEATH_API UClass* Z_Construct_UClass_UPulseAbility();
DAWNBEYONDDEATH_API UClass* Z_Construct_UClass_UPulseAbility_NoRegister();
DAWNBEYONDDEATH_API UFunction* Z_Construct_UDelegateFunction_UPulseAbility_OnPulseFired__DelegateSignature();
ENGINE_API UClass* Z_Construct_UClass_UActorComponent();
UPackage* Z_Construct_UPackage__Script_DawnBeyondDeath();
// ********** End Cross Module References **********************************************************

// ********** Begin Delegate FOnPulseFired *********************************************************
struct Z_Construct_UDelegateFunction_UPulseAbility_OnPulseFired__DelegateSignature_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Broadcast when pulse fires \xe2\x80\x94 wire up VFX/SFX in Blueprint */" },
#endif
		{ "ModuleRelativePath", "Abilities/PulseAbility.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Broadcast when pulse fires \xe2\x80\x94 wire up VFX/SFX in Blueprint" },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Delegate FOnPulseFired constinit property declarations *************************
// ********** End Delegate FOnPulseFired constinit property declarations ***************************
	static const UECodeGen_Private::FDelegateFunctionParams FuncParams;
};
const UECodeGen_Private::FDelegateFunctionParams Z_Construct_UDelegateFunction_UPulseAbility_OnPulseFired__DelegateSignature_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_UPulseAbility, nullptr, "OnPulseFired__DelegateSignature", 	nullptr, 
	0, 
0,
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00130000, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UDelegateFunction_UPulseAbility_OnPulseFired__DelegateSignature_Statics::Function_MetaDataParams), Z_Construct_UDelegateFunction_UPulseAbility_OnPulseFired__DelegateSignature_Statics::Function_MetaDataParams)},  };
UFunction* Z_Construct_UDelegateFunction_UPulseAbility_OnPulseFired__DelegateSignature()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUDelegateFunction(&ReturnFunction, Z_Construct_UDelegateFunction_UPulseAbility_OnPulseFired__DelegateSignature_Statics::FuncParams);
	}
	return ReturnFunction;
}
void UPulseAbility::FOnPulseFired_DelegateWrapper(const FMulticastScriptDelegate& OnPulseFired)
{
	OnPulseFired.ProcessMulticastDelegate<UObject>(NULL);
}
// ********** End Delegate FOnPulseFired ***********************************************************

// ********** Begin Class UPulseAbility Function ActivatePulse *************************************
struct Z_Construct_UFunction_UPulseAbility_ActivatePulse_Statics
{
	struct PulseAbility_eventActivatePulse_Parms
	{
		bool ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Dawn|Pulse" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n\x09 * Fire the pulse. Returns true if it executed.\n\x09 * Call from AurenCharacter::ActivatePulse.\n\x09 */" },
#endif
		{ "ModuleRelativePath", "Abilities/PulseAbility.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Fire the pulse. Returns true if it executed.\nCall from AurenCharacter::ActivatePulse." },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Function ActivatePulse constinit property declarations *************************
	static void NewProp_ReturnValue_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function ActivatePulse constinit property declarations ***************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function ActivatePulse Property Definitions ************************************
void Z_Construct_UFunction_UPulseAbility_ActivatePulse_Statics::NewProp_ReturnValue_SetBit(void* Obj)
{
	((PulseAbility_eventActivatePulse_Parms*)Obj)->ReturnValue = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UFunction_UPulseAbility_ActivatePulse_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(PulseAbility_eventActivatePulse_Parms), &Z_Construct_UFunction_UPulseAbility_ActivatePulse_Statics::NewProp_ReturnValue_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_UPulseAbility_ActivatePulse_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_UPulseAbility_ActivatePulse_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_UPulseAbility_ActivatePulse_Statics::PropPointers) < 2048);
// ********** End Function ActivatePulse Property Definitions **************************************
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_UPulseAbility_ActivatePulse_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_UPulseAbility, nullptr, "ActivatePulse", 	Z_Construct_UFunction_UPulseAbility_ActivatePulse_Statics::PropPointers, 
	UE_ARRAY_COUNT(Z_Construct_UFunction_UPulseAbility_ActivatePulse_Statics::PropPointers), 
sizeof(Z_Construct_UFunction_UPulseAbility_ActivatePulse_Statics::PulseAbility_eventActivatePulse_Parms),
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_UPulseAbility_ActivatePulse_Statics::Function_MetaDataParams), Z_Construct_UFunction_UPulseAbility_ActivatePulse_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_UPulseAbility_ActivatePulse_Statics::PulseAbility_eventActivatePulse_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UPulseAbility_ActivatePulse()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_UPulseAbility_ActivatePulse_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(UPulseAbility::execActivatePulse)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	*(bool*)Z_Param__Result=P_THIS->ActivatePulse();
	P_NATIVE_END;
}
// ********** End Class UPulseAbility Function ActivatePulse ***************************************

// ********** Begin Class UPulseAbility ************************************************************
FClassRegistrationInfo Z_Registration_Info_UClass_UPulseAbility;
UClass* UPulseAbility::GetPrivateStaticClass()
{
	using TClass = UPulseAbility;
	if (!Z_Registration_Info_UClass_UPulseAbility.InnerSingleton)
	{
		GetPrivateStaticClassBody(
			TClass::StaticPackage(),
			TEXT("PulseAbility"),
			Z_Registration_Info_UClass_UPulseAbility.InnerSingleton,
			StaticRegisterNativesUPulseAbility,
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
	return Z_Registration_Info_UClass_UPulseAbility.InnerSingleton;
}
UClass* Z_Construct_UClass_UPulseAbility_NoRegister()
{
	return UPulseAbility::GetPrivateStaticClass();
}
struct Z_Construct_UClass_UPulseAbility_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Class_MetaDataParams[] = {
		{ "BlueprintSpawnableComponent", "" },
		{ "ClassGroupNames", "Dawn" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * UPulseAbility\n * Radial burst of light emitted from Auren (Left Mouse Button).\n * Pushes back all darkness enemies in radius. Damage scales with Light level.\n * Costs no Light. Short cooldown.\n * GDD \xc2\xa7""8.3 \xe2\x80\x94 Pulse\n */" },
#endif
		{ "IncludePath", "Abilities/PulseAbility.h" },
		{ "ModuleRelativePath", "Abilities/PulseAbility.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "UPulseAbility\nRadial burst of light emitted from Auren (Left Mouse Button).\nPushes back all darkness enemies in radius. Damage scales with Light level.\nCosts no Light. Short cooldown.\nGDD \xc2\xa7""8.3 \xe2\x80\x94 Pulse" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_PulseRadius_MetaData[] = {
		{ "Category", "Dawn|Pulse" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** World-space radius of the pulse */" },
#endif
		{ "ModuleRelativePath", "Abilities/PulseAbility.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "World-space radius of the pulse" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_BaseDamage_MetaData[] = {
		{ "Category", "Dawn|Pulse" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Base damage at full light level */" },
#endif
		{ "ModuleRelativePath", "Abilities/PulseAbility.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Base damage at full light level" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_RepelImpulse_MetaData[] = {
		{ "Category", "Dawn|Pulse" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Outward impulse applied to hit enemies */" },
#endif
		{ "ModuleRelativePath", "Abilities/PulseAbility.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Outward impulse applied to hit enemies" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_CooldownSeconds_MetaData[] = {
		{ "Category", "Dawn|Pulse" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Seconds between pulses */" },
#endif
		{ "ModuleRelativePath", "Abilities/PulseAbility.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Seconds between pulses" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bOnCooldown_MetaData[] = {
		{ "Category", "Dawn|Pulse" },
		{ "ModuleRelativePath", "Abilities/PulseAbility.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_OnPulseFired_MetaData[] = {
		{ "Category", "Dawn|Pulse" },
		{ "ModuleRelativePath", "Abilities/PulseAbility.h" },
	};
#endif // WITH_METADATA

// ********** Begin Class UPulseAbility constinit property declarations ****************************
	static const UECodeGen_Private::FFloatPropertyParams NewProp_PulseRadius;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_BaseDamage;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_RepelImpulse;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_CooldownSeconds;
	static void NewProp_bOnCooldown_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bOnCooldown;
	static const UECodeGen_Private::FMulticastDelegatePropertyParams NewProp_OnPulseFired;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Class UPulseAbility constinit property declarations ******************************
	static constexpr UE::CodeGen::FClassNativeFunction Funcs[] = {
		{ .NameUTF8 = UTF8TEXT("ActivatePulse"), .Pointer = &UPulseAbility::execActivatePulse },
	};
	static UObject* (*const DependentSingletons[])();
	static constexpr FClassFunctionLinkInfo FuncInfo[] = {
		{ &Z_Construct_UFunction_UPulseAbility_ActivatePulse, "ActivatePulse" }, // 4055657559
		{ &Z_Construct_UDelegateFunction_UPulseAbility_OnPulseFired__DelegateSignature, "OnPulseFired__DelegateSignature" }, // 566480444
	};
	static_assert(UE_ARRAY_COUNT(FuncInfo) < 2048);
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<UPulseAbility>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
}; // struct Z_Construct_UClass_UPulseAbility_Statics

// ********** Begin Class UPulseAbility Property Definitions ***************************************
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UPulseAbility_Statics::NewProp_PulseRadius = { "PulseRadius", nullptr, (EPropertyFlags)0x0010000000000015, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UPulseAbility, PulseRadius), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_PulseRadius_MetaData), NewProp_PulseRadius_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UPulseAbility_Statics::NewProp_BaseDamage = { "BaseDamage", nullptr, (EPropertyFlags)0x0010000000000015, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UPulseAbility, BaseDamage), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_BaseDamage_MetaData), NewProp_BaseDamage_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UPulseAbility_Statics::NewProp_RepelImpulse = { "RepelImpulse", nullptr, (EPropertyFlags)0x0010000000000015, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UPulseAbility, RepelImpulse), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_RepelImpulse_MetaData), NewProp_RepelImpulse_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_UPulseAbility_Statics::NewProp_CooldownSeconds = { "CooldownSeconds", nullptr, (EPropertyFlags)0x0010000000000015, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UPulseAbility, CooldownSeconds), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_CooldownSeconds_MetaData), NewProp_CooldownSeconds_MetaData) };
void Z_Construct_UClass_UPulseAbility_Statics::NewProp_bOnCooldown_SetBit(void* Obj)
{
	((UPulseAbility*)Obj)->bOnCooldown = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UClass_UPulseAbility_Statics::NewProp_bOnCooldown = { "bOnCooldown", nullptr, (EPropertyFlags)0x0010000000020015, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(UPulseAbility), &Z_Construct_UClass_UPulseAbility_Statics::NewProp_bOnCooldown_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bOnCooldown_MetaData), NewProp_bOnCooldown_MetaData) };
const UECodeGen_Private::FMulticastDelegatePropertyParams Z_Construct_UClass_UPulseAbility_Statics::NewProp_OnPulseFired = { "OnPulseFired", nullptr, (EPropertyFlags)0x0010000010080000, UECodeGen_Private::EPropertyGenFlags::InlineMulticastDelegate, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(UPulseAbility, OnPulseFired), Z_Construct_UDelegateFunction_UPulseAbility_OnPulseFired__DelegateSignature, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_OnPulseFired_MetaData), NewProp_OnPulseFired_MetaData) }; // 566480444
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UClass_UPulseAbility_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UPulseAbility_Statics::NewProp_PulseRadius,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UPulseAbility_Statics::NewProp_BaseDamage,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UPulseAbility_Statics::NewProp_RepelImpulse,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UPulseAbility_Statics::NewProp_CooldownSeconds,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UPulseAbility_Statics::NewProp_bOnCooldown,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_UPulseAbility_Statics::NewProp_OnPulseFired,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_UPulseAbility_Statics::PropPointers) < 2048);
// ********** End Class UPulseAbility Property Definitions *****************************************
UObject* (*const Z_Construct_UClass_UPulseAbility_Statics::DependentSingletons[])() = {
	(UObject* (*)())Z_Construct_UClass_UActorComponent,
	(UObject* (*)())Z_Construct_UPackage__Script_DawnBeyondDeath,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_UPulseAbility_Statics::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams Z_Construct_UClass_UPulseAbility_Statics::ClassParams = {
	&UPulseAbility::StaticClass,
	"Engine",
	&StaticCppClassTypeInfo,
	DependentSingletons,
	FuncInfo,
	Z_Construct_UClass_UPulseAbility_Statics::PropPointers,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	UE_ARRAY_COUNT(FuncInfo),
	UE_ARRAY_COUNT(Z_Construct_UClass_UPulseAbility_Statics::PropPointers),
	0,
	0x00B000A4u,
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UClass_UPulseAbility_Statics::Class_MetaDataParams), Z_Construct_UClass_UPulseAbility_Statics::Class_MetaDataParams)
};
void UPulseAbility::StaticRegisterNativesUPulseAbility()
{
	UClass* Class = UPulseAbility::StaticClass();
	FNativeFunctionRegistrar::RegisterFunctions(Class, MakeConstArrayView(Z_Construct_UClass_UPulseAbility_Statics::Funcs));
}
UClass* Z_Construct_UClass_UPulseAbility()
{
	if (!Z_Registration_Info_UClass_UPulseAbility.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_UPulseAbility.OuterSingleton, Z_Construct_UClass_UPulseAbility_Statics::ClassParams);
	}
	return Z_Registration_Info_UClass_UPulseAbility.OuterSingleton;
}
DEFINE_VTABLE_PTR_HELPER_CTOR_NS(, UPulseAbility);
UPulseAbility::~UPulseAbility() {}
// ********** End Class UPulseAbility **************************************************************

// ********** Begin Registration *******************************************************************
struct Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Abilities_PulseAbility_h__Script_DawnBeyondDeath_Statics
{
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_UPulseAbility, UPulseAbility::StaticClass, TEXT("UPulseAbility"), &Z_Registration_Info_UClass_UPulseAbility, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(UPulseAbility), 1339078098U) },
	};
}; // Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Abilities_PulseAbility_h__Script_DawnBeyondDeath_Statics 
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Abilities_PulseAbility_h__Script_DawnBeyondDeath_1339346602{
	TEXT("/Script/DawnBeyondDeath"),
	Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Abilities_PulseAbility_h__Script_DawnBeyondDeath_Statics::ClassInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Abilities_PulseAbility_h__Script_DawnBeyondDeath_Statics::ClassInfo),
	nullptr, 0,
	nullptr, 0,
};
// ********** End Registration *********************************************************************

PRAGMA_ENABLE_DEPRECATION_WARNINGS
