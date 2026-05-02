// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "CorruptCharacter.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
static_assert(!UE_WITH_CONSTINIT_UOBJECT, "This generated code can only be compiled with !UE_WITH_CONSTINIT_OBJECT");
void EmptyLinkFunctionForGeneratedCodeCorruptCharacter() {}

// ********** Begin Cross Module References ********************************************************
DAWNBEYONDDEATH_API UClass* Z_Construct_UClass_ACorruptCharacter();
DAWNBEYONDDEATH_API UClass* Z_Construct_UClass_ACorruptCharacter_NoRegister();
DAWNBEYONDDEATH_API UClass* Z_Construct_UClass_AEnemyCharacterBase();
DAWNBEYONDDEATH_API UFunction* Z_Construct_UDelegateFunction_ACorruptCharacter_OnCorruptDestroyed__DelegateSignature();
DAWNBEYONDDEATH_API UFunction* Z_Construct_UDelegateFunction_ACorruptCharacter_OnPurificationStarted__DelegateSignature();
UPackage* Z_Construct_UPackage__Script_DawnBeyondDeath();
// ********** End Cross Module References **********************************************************

// ********** Begin Delegate FOnPurificationStarted ************************************************
struct Z_Construct_UDelegateFunction_ACorruptCharacter_OnPurificationStarted__DelegateSignature_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n\x09 * Broadcast when purification fires \xe2\x80\x94 hook up VFX (brighten, flash, dissolve into light).\n\x09 * The flash of the Corrupt's former Angelic self is driven from Blueprint.\n\x09 */" },
#endif
		{ "ModuleRelativePath", "Characters/CorruptCharacter.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Broadcast when purification fires \xe2\x80\x94 hook up VFX (brighten, flash, dissolve into light).\nThe flash of the Corrupt's former Angelic self is driven from Blueprint." },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Delegate FOnPurificationStarted constinit property declarations ****************
// ********** End Delegate FOnPurificationStarted constinit property declarations ******************
	static const UECodeGen_Private::FDelegateFunctionParams FuncParams;
};
const UECodeGen_Private::FDelegateFunctionParams Z_Construct_UDelegateFunction_ACorruptCharacter_OnPurificationStarted__DelegateSignature_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_ACorruptCharacter, nullptr, "OnPurificationStarted__DelegateSignature", 	nullptr, 
	0, 
0,
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00130000, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UDelegateFunction_ACorruptCharacter_OnPurificationStarted__DelegateSignature_Statics::Function_MetaDataParams), Z_Construct_UDelegateFunction_ACorruptCharacter_OnPurificationStarted__DelegateSignature_Statics::Function_MetaDataParams)},  };
UFunction* Z_Construct_UDelegateFunction_ACorruptCharacter_OnPurificationStarted__DelegateSignature()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUDelegateFunction(&ReturnFunction, Z_Construct_UDelegateFunction_ACorruptCharacter_OnPurificationStarted__DelegateSignature_Statics::FuncParams);
	}
	return ReturnFunction;
}
void ACorruptCharacter::FOnPurificationStarted_DelegateWrapper(const FMulticastScriptDelegate& OnPurificationStarted)
{
	OnPurificationStarted.ProcessMulticastDelegate<UObject>(NULL);
}
// ********** End Delegate FOnPurificationStarted **************************************************

// ********** Begin Delegate FOnCorruptDestroyed ***************************************************
struct Z_Construct_UDelegateFunction_ACorruptCharacter_OnCorruptDestroyed__DelegateSignature_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Broadcast when destroyed (not purified) \xe2\x80\x94 hook up dark particle dissolve VFX */" },
#endif
		{ "ModuleRelativePath", "Characters/CorruptCharacter.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Broadcast when destroyed (not purified) \xe2\x80\x94 hook up dark particle dissolve VFX" },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Delegate FOnCorruptDestroyed constinit property declarations *******************
// ********** End Delegate FOnCorruptDestroyed constinit property declarations *********************
	static const UECodeGen_Private::FDelegateFunctionParams FuncParams;
};
const UECodeGen_Private::FDelegateFunctionParams Z_Construct_UDelegateFunction_ACorruptCharacter_OnCorruptDestroyed__DelegateSignature_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_ACorruptCharacter, nullptr, "OnCorruptDestroyed__DelegateSignature", 	nullptr, 
	0, 
0,
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00130000, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UDelegateFunction_ACorruptCharacter_OnCorruptDestroyed__DelegateSignature_Statics::Function_MetaDataParams), Z_Construct_UDelegateFunction_ACorruptCharacter_OnCorruptDestroyed__DelegateSignature_Statics::Function_MetaDataParams)},  };
UFunction* Z_Construct_UDelegateFunction_ACorruptCharacter_OnCorruptDestroyed__DelegateSignature()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUDelegateFunction(&ReturnFunction, Z_Construct_UDelegateFunction_ACorruptCharacter_OnCorruptDestroyed__DelegateSignature_Statics::FuncParams);
	}
	return ReturnFunction;
}
void ACorruptCharacter::FOnCorruptDestroyed_DelegateWrapper(const FMulticastScriptDelegate& OnCorruptDestroyed)
{
	OnCorruptDestroyed.ProcessMulticastDelegate<UObject>(NULL);
}
// ********** End Delegate FOnCorruptDestroyed *****************************************************

// ********** Begin Class ACorruptCharacter Function IsBeingBeamed *********************************
struct Z_Construct_UFunction_ACorruptCharacter_IsBeingBeamed_Statics
{
	struct CorruptCharacter_eventIsBeingBeamed_Parms
	{
		bool ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Dawn|Corrupt" },
		{ "ModuleRelativePath", "Characters/CorruptCharacter.h" },
	};
#endif // WITH_METADATA

// ********** Begin Function IsBeingBeamed constinit property declarations *************************
	static void NewProp_ReturnValue_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function IsBeingBeamed constinit property declarations ***************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function IsBeingBeamed Property Definitions ************************************
void Z_Construct_UFunction_ACorruptCharacter_IsBeingBeamed_Statics::NewProp_ReturnValue_SetBit(void* Obj)
{
	((CorruptCharacter_eventIsBeingBeamed_Parms*)Obj)->ReturnValue = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UFunction_ACorruptCharacter_IsBeingBeamed_Statics::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(CorruptCharacter_eventIsBeingBeamed_Parms), &Z_Construct_UFunction_ACorruptCharacter_IsBeingBeamed_Statics::NewProp_ReturnValue_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_ACorruptCharacter_IsBeingBeamed_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_ACorruptCharacter_IsBeingBeamed_Statics::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_ACorruptCharacter_IsBeingBeamed_Statics::PropPointers) < 2048);
// ********** End Function IsBeingBeamed Property Definitions **************************************
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_ACorruptCharacter_IsBeingBeamed_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_ACorruptCharacter, nullptr, "IsBeingBeamed", 	Z_Construct_UFunction_ACorruptCharacter_IsBeingBeamed_Statics::PropPointers, 
	UE_ARRAY_COUNT(Z_Construct_UFunction_ACorruptCharacter_IsBeingBeamed_Statics::PropPointers), 
sizeof(Z_Construct_UFunction_ACorruptCharacter_IsBeingBeamed_Statics::CorruptCharacter_eventIsBeingBeamed_Parms),
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x54020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_ACorruptCharacter_IsBeingBeamed_Statics::Function_MetaDataParams), Z_Construct_UFunction_ACorruptCharacter_IsBeingBeamed_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_ACorruptCharacter_IsBeingBeamed_Statics::CorruptCharacter_eventIsBeingBeamed_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_ACorruptCharacter_IsBeingBeamed()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_ACorruptCharacter_IsBeingBeamed_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(ACorruptCharacter::execIsBeingBeamed)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	*(bool*)Z_Param__Result=P_THIS->IsBeingBeamed();
	P_NATIVE_END;
}
// ********** End Class ACorruptCharacter Function IsBeingBeamed ***********************************

// ********** Begin Class ACorruptCharacter Function SetBeingBeamed ********************************
struct Z_Construct_UFunction_ACorruptCharacter_SetBeingBeamed_Statics
{
	struct CorruptCharacter_eventSetBeingBeamed_Parms
	{
		bool bActive;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Dawn|Corrupt" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Set by BeamAbility each tick while this Corrupt is the active beam target */" },
#endif
		{ "ModuleRelativePath", "Characters/CorruptCharacter.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Set by BeamAbility each tick while this Corrupt is the active beam target" },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Function SetBeingBeamed constinit property declarations ************************
	static void NewProp_bActive_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bActive;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function SetBeingBeamed constinit property declarations **************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function SetBeingBeamed Property Definitions ***********************************
void Z_Construct_UFunction_ACorruptCharacter_SetBeingBeamed_Statics::NewProp_bActive_SetBit(void* Obj)
{
	((CorruptCharacter_eventSetBeingBeamed_Parms*)Obj)->bActive = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UFunction_ACorruptCharacter_SetBeingBeamed_Statics::NewProp_bActive = { "bActive", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(CorruptCharacter_eventSetBeingBeamed_Parms), &Z_Construct_UFunction_ACorruptCharacter_SetBeingBeamed_Statics::NewProp_bActive_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_ACorruptCharacter_SetBeingBeamed_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_ACorruptCharacter_SetBeingBeamed_Statics::NewProp_bActive,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_ACorruptCharacter_SetBeingBeamed_Statics::PropPointers) < 2048);
// ********** End Function SetBeingBeamed Property Definitions *************************************
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_ACorruptCharacter_SetBeingBeamed_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_ACorruptCharacter, nullptr, "SetBeingBeamed", 	Z_Construct_UFunction_ACorruptCharacter_SetBeingBeamed_Statics::PropPointers, 
	UE_ARRAY_COUNT(Z_Construct_UFunction_ACorruptCharacter_SetBeingBeamed_Statics::PropPointers), 
sizeof(Z_Construct_UFunction_ACorruptCharacter_SetBeingBeamed_Statics::CorruptCharacter_eventSetBeingBeamed_Parms),
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_ACorruptCharacter_SetBeingBeamed_Statics::Function_MetaDataParams), Z_Construct_UFunction_ACorruptCharacter_SetBeingBeamed_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_ACorruptCharacter_SetBeingBeamed_Statics::CorruptCharacter_eventSetBeingBeamed_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_ACorruptCharacter_SetBeingBeamed()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_ACorruptCharacter_SetBeingBeamed_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(ACorruptCharacter::execSetBeingBeamed)
{
	P_GET_UBOOL(Z_Param_bActive);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->SetBeingBeamed(Z_Param_bActive);
	P_NATIVE_END;
}
// ********** End Class ACorruptCharacter Function SetBeingBeamed **********************************

// ********** Begin Class ACorruptCharacter ********************************************************
FClassRegistrationInfo Z_Registration_Info_UClass_ACorruptCharacter;
UClass* ACorruptCharacter::GetPrivateStaticClass()
{
	using TClass = ACorruptCharacter;
	if (!Z_Registration_Info_UClass_ACorruptCharacter.InnerSingleton)
	{
		GetPrivateStaticClassBody(
			TClass::StaticPackage(),
			TEXT("CorruptCharacter"),
			Z_Registration_Info_UClass_ACorruptCharacter.InnerSingleton,
			StaticRegisterNativesACorruptCharacter,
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
	return Z_Registration_Info_UClass_ACorruptCharacter.InnerSingleton;
}
UClass* Z_Construct_UClass_ACorruptCharacter_NoRegister()
{
	return ACorruptCharacter::GetPrivateStaticClass();
}
struct Z_Construct_UClass_ACorruptCharacter_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Class_MetaDataParams[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * ACorruptCharacter\n * A former Angel consumed before he could pass through death.\n * Still carries a remnant of original light \xe2\x80\x94 can be reached by Auren's Beam.\n *\n * Two defeat paths (GDD \xc2\xa7""9.3):\n *   Destroy  \xe2\x80\x94 Pulse or melee to HP 0. Dissolves into dark particles. Repentance decreases.\n *   Purify   \xe2\x80\x94 Beam held to HP 0 while bBeingBeamed=true. Purification sequence fires.\n *              Repentance increases. Small Light restore pulse emitted.\n *\n * BeamAbility sets bBeingBeamed each tick while targeting this actor.\n */" },
#endif
		{ "HideCategories", "Navigation" },
		{ "IncludePath", "Characters/CorruptCharacter.h" },
		{ "ModuleRelativePath", "Characters/CorruptCharacter.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "ACorruptCharacter\nA former Angel consumed before he could pass through death.\nStill carries a remnant of original light \xe2\x80\x94 can be reached by Auren's Beam.\n\nTwo defeat paths (GDD \xc2\xa7""9.3):\n  Destroy  \xe2\x80\x94 Pulse or melee to HP 0. Dissolves into dark particles. Repentance decreases.\n  Purify   \xe2\x80\x94 Beam held to HP 0 while bBeingBeamed=true. Purification sequence fires.\n             Repentance increases. Small Light restore pulse emitted.\n\nBeamAbility sets bBeingBeamed each tick while targeting this actor." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_PurificationLightRestore_MetaData[] = {
		{ "Category", "Dawn|Corrupt" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Light restored to Auren on successful purification (normalised 0\xe2\x80\x93""1) */" },
#endif
		{ "ModuleRelativePath", "Characters/CorruptCharacter.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Light restored to Auren on successful purification (normalised 0\xe2\x80\x93""1)" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_PurificationRepentanceGain_MetaData[] = {
		{ "Category", "Dawn|Corrupt" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Repentance added to player on purification */" },
#endif
		{ "ModuleRelativePath", "Characters/CorruptCharacter.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Repentance added to player on purification" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_DestructionRepentanceLoss_MetaData[] = {
		{ "Category", "Dawn|Corrupt" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Repentance removed from player on destruction */" },
#endif
		{ "ModuleRelativePath", "Characters/CorruptCharacter.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Repentance removed from player on destruction" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_OnPurificationStarted_MetaData[] = {
		{ "Category", "Dawn|Corrupt" },
		{ "ModuleRelativePath", "Characters/CorruptCharacter.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_OnCorruptDestroyed_MetaData[] = {
		{ "Category", "Dawn|Corrupt" },
		{ "ModuleRelativePath", "Characters/CorruptCharacter.h" },
	};
#endif // WITH_METADATA

// ********** Begin Class ACorruptCharacter constinit property declarations ************************
	static const UECodeGen_Private::FFloatPropertyParams NewProp_PurificationLightRestore;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_PurificationRepentanceGain;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_DestructionRepentanceLoss;
	static const UECodeGen_Private::FMulticastDelegatePropertyParams NewProp_OnPurificationStarted;
	static const UECodeGen_Private::FMulticastDelegatePropertyParams NewProp_OnCorruptDestroyed;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Class ACorruptCharacter constinit property declarations **************************
	static constexpr UE::CodeGen::FClassNativeFunction Funcs[] = {
		{ .NameUTF8 = UTF8TEXT("IsBeingBeamed"), .Pointer = &ACorruptCharacter::execIsBeingBeamed },
		{ .NameUTF8 = UTF8TEXT("SetBeingBeamed"), .Pointer = &ACorruptCharacter::execSetBeingBeamed },
	};
	static UObject* (*const DependentSingletons[])();
	static constexpr FClassFunctionLinkInfo FuncInfo[] = {
		{ &Z_Construct_UFunction_ACorruptCharacter_IsBeingBeamed, "IsBeingBeamed" }, // 3951314506
		{ &Z_Construct_UDelegateFunction_ACorruptCharacter_OnCorruptDestroyed__DelegateSignature, "OnCorruptDestroyed__DelegateSignature" }, // 4069484720
		{ &Z_Construct_UDelegateFunction_ACorruptCharacter_OnPurificationStarted__DelegateSignature, "OnPurificationStarted__DelegateSignature" }, // 502621321
		{ &Z_Construct_UFunction_ACorruptCharacter_SetBeingBeamed, "SetBeingBeamed" }, // 2503320555
	};
	static_assert(UE_ARRAY_COUNT(FuncInfo) < 2048);
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<ACorruptCharacter>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
}; // struct Z_Construct_UClass_ACorruptCharacter_Statics

// ********** Begin Class ACorruptCharacter Property Definitions ***********************************
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_ACorruptCharacter_Statics::NewProp_PurificationLightRestore = { "PurificationLightRestore", nullptr, (EPropertyFlags)0x0010000000000015, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ACorruptCharacter, PurificationLightRestore), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_PurificationLightRestore_MetaData), NewProp_PurificationLightRestore_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_ACorruptCharacter_Statics::NewProp_PurificationRepentanceGain = { "PurificationRepentanceGain", nullptr, (EPropertyFlags)0x0010000000000015, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ACorruptCharacter, PurificationRepentanceGain), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_PurificationRepentanceGain_MetaData), NewProp_PurificationRepentanceGain_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_ACorruptCharacter_Statics::NewProp_DestructionRepentanceLoss = { "DestructionRepentanceLoss", nullptr, (EPropertyFlags)0x0010000000000015, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ACorruptCharacter, DestructionRepentanceLoss), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_DestructionRepentanceLoss_MetaData), NewProp_DestructionRepentanceLoss_MetaData) };
const UECodeGen_Private::FMulticastDelegatePropertyParams Z_Construct_UClass_ACorruptCharacter_Statics::NewProp_OnPurificationStarted = { "OnPurificationStarted", nullptr, (EPropertyFlags)0x0010000010080000, UECodeGen_Private::EPropertyGenFlags::InlineMulticastDelegate, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ACorruptCharacter, OnPurificationStarted), Z_Construct_UDelegateFunction_ACorruptCharacter_OnPurificationStarted__DelegateSignature, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_OnPurificationStarted_MetaData), NewProp_OnPurificationStarted_MetaData) }; // 502621321
const UECodeGen_Private::FMulticastDelegatePropertyParams Z_Construct_UClass_ACorruptCharacter_Statics::NewProp_OnCorruptDestroyed = { "OnCorruptDestroyed", nullptr, (EPropertyFlags)0x0010000010080000, UECodeGen_Private::EPropertyGenFlags::InlineMulticastDelegate, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ACorruptCharacter, OnCorruptDestroyed), Z_Construct_UDelegateFunction_ACorruptCharacter_OnCorruptDestroyed__DelegateSignature, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_OnCorruptDestroyed_MetaData), NewProp_OnCorruptDestroyed_MetaData) }; // 4069484720
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UClass_ACorruptCharacter_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ACorruptCharacter_Statics::NewProp_PurificationLightRestore,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ACorruptCharacter_Statics::NewProp_PurificationRepentanceGain,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ACorruptCharacter_Statics::NewProp_DestructionRepentanceLoss,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ACorruptCharacter_Statics::NewProp_OnPurificationStarted,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ACorruptCharacter_Statics::NewProp_OnCorruptDestroyed,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_ACorruptCharacter_Statics::PropPointers) < 2048);
// ********** End Class ACorruptCharacter Property Definitions *************************************
UObject* (*const Z_Construct_UClass_ACorruptCharacter_Statics::DependentSingletons[])() = {
	(UObject* (*)())Z_Construct_UClass_AEnemyCharacterBase,
	(UObject* (*)())Z_Construct_UPackage__Script_DawnBeyondDeath,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_ACorruptCharacter_Statics::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams Z_Construct_UClass_ACorruptCharacter_Statics::ClassParams = {
	&ACorruptCharacter::StaticClass,
	"Game",
	&StaticCppClassTypeInfo,
	DependentSingletons,
	FuncInfo,
	Z_Construct_UClass_ACorruptCharacter_Statics::PropPointers,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	UE_ARRAY_COUNT(FuncInfo),
	UE_ARRAY_COUNT(Z_Construct_UClass_ACorruptCharacter_Statics::PropPointers),
	0,
	0x009000A4u,
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UClass_ACorruptCharacter_Statics::Class_MetaDataParams), Z_Construct_UClass_ACorruptCharacter_Statics::Class_MetaDataParams)
};
void ACorruptCharacter::StaticRegisterNativesACorruptCharacter()
{
	UClass* Class = ACorruptCharacter::StaticClass();
	FNativeFunctionRegistrar::RegisterFunctions(Class, MakeConstArrayView(Z_Construct_UClass_ACorruptCharacter_Statics::Funcs));
}
UClass* Z_Construct_UClass_ACorruptCharacter()
{
	if (!Z_Registration_Info_UClass_ACorruptCharacter.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_ACorruptCharacter.OuterSingleton, Z_Construct_UClass_ACorruptCharacter_Statics::ClassParams);
	}
	return Z_Registration_Info_UClass_ACorruptCharacter.OuterSingleton;
}
DEFINE_VTABLE_PTR_HELPER_CTOR_NS(, ACorruptCharacter);
ACorruptCharacter::~ACorruptCharacter() {}
// ********** End Class ACorruptCharacter **********************************************************

// ********** Begin Registration *******************************************************************
struct Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_CorruptCharacter_h__Script_DawnBeyondDeath_Statics
{
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_ACorruptCharacter, ACorruptCharacter::StaticClass, TEXT("ACorruptCharacter"), &Z_Registration_Info_UClass_ACorruptCharacter, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(ACorruptCharacter), 2440602759U) },
	};
}; // Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_CorruptCharacter_h__Script_DawnBeyondDeath_Statics 
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_CorruptCharacter_h__Script_DawnBeyondDeath_3926782355{
	TEXT("/Script/DawnBeyondDeath"),
	Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_CorruptCharacter_h__Script_DawnBeyondDeath_Statics::ClassInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_CorruptCharacter_h__Script_DawnBeyondDeath_Statics::ClassInfo),
	nullptr, 0,
	nullptr, 0,
};
// ********** End Registration *********************************************************************

PRAGMA_ENABLE_DEPRECATION_WARNINGS
