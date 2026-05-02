// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "DBDGameMode.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
static_assert(!UE_WITH_CONSTINIT_UOBJECT, "This generated code can only be compiled with !UE_WITH_CONSTINIT_OBJECT");
void EmptyLinkFunctionForGeneratedCodeDBDGameMode() {}

// ********** Begin Cross Module References ********************************************************
DAWNBEYONDDEATH_API UClass* Z_Construct_UClass_ADBDGameMode();
DAWNBEYONDDEATH_API UClass* Z_Construct_UClass_ADBDGameMode_NoRegister();
ENGINE_API UClass* Z_Construct_UClass_AGameModeBase();
UPackage* Z_Construct_UPackage__Script_DawnBeyondDeath();
// ********** End Cross Module References **********************************************************

// ********** Begin Class ADBDGameMode Function OnPlayerDeparted ***********************************
struct Z_Construct_UFunction_ADBDGameMode_OnPlayerDeparted_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Dawn|World" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Called when Auren fully departs (no Grace, no return) */" },
#endif
		{ "ModuleRelativePath", "Game/DBDGameMode.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Called when Auren fully departs (no Grace, no return)" },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Function OnPlayerDeparted constinit property declarations **********************
// ********** End Function OnPlayerDeparted constinit property declarations ************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_ADBDGameMode_OnPlayerDeparted_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_ADBDGameMode, nullptr, "OnPlayerDeparted", 	nullptr, 
	0, 
0,
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_ADBDGameMode_OnPlayerDeparted_Statics::Function_MetaDataParams), Z_Construct_UFunction_ADBDGameMode_OnPlayerDeparted_Statics::Function_MetaDataParams)},  };
UFunction* Z_Construct_UFunction_ADBDGameMode_OnPlayerDeparted()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_ADBDGameMode_OnPlayerDeparted_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(ADBDGameMode::execOnPlayerDeparted)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->OnPlayerDeparted();
	P_NATIVE_END;
}
// ********** End Class ADBDGameMode Function OnPlayerDeparted *************************************

// ********** Begin Class ADBDGameMode Function OnRepentanceLevelChanged ***************************
struct Z_Construct_UFunction_ADBDGameMode_OnRepentanceLevelChanged_Statics
{
	struct DBDGameMode_eventOnRepentanceLevelChanged_Parms
	{
		uint8 NewLevel;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Dawn|World" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Called by RepentanceComponent when the level changes */" },
#endif
		{ "ModuleRelativePath", "Game/DBDGameMode.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Called by RepentanceComponent when the level changes" },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Function OnRepentanceLevelChanged constinit property declarations **************
	static const UECodeGen_Private::FBytePropertyParams NewProp_NewLevel;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function OnRepentanceLevelChanged constinit property declarations ****************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function OnRepentanceLevelChanged Property Definitions *************************
const UECodeGen_Private::FBytePropertyParams Z_Construct_UFunction_ADBDGameMode_OnRepentanceLevelChanged_Statics::NewProp_NewLevel = { "NewLevel", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Byte, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(DBDGameMode_eventOnRepentanceLevelChanged_Parms, NewLevel), nullptr, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_ADBDGameMode_OnRepentanceLevelChanged_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_ADBDGameMode_OnRepentanceLevelChanged_Statics::NewProp_NewLevel,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_ADBDGameMode_OnRepentanceLevelChanged_Statics::PropPointers) < 2048);
// ********** End Function OnRepentanceLevelChanged Property Definitions ***************************
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_ADBDGameMode_OnRepentanceLevelChanged_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_ADBDGameMode, nullptr, "OnRepentanceLevelChanged", 	Z_Construct_UFunction_ADBDGameMode_OnRepentanceLevelChanged_Statics::PropPointers, 
	UE_ARRAY_COUNT(Z_Construct_UFunction_ADBDGameMode_OnRepentanceLevelChanged_Statics::PropPointers), 
sizeof(Z_Construct_UFunction_ADBDGameMode_OnRepentanceLevelChanged_Statics::DBDGameMode_eventOnRepentanceLevelChanged_Parms),
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_ADBDGameMode_OnRepentanceLevelChanged_Statics::Function_MetaDataParams), Z_Construct_UFunction_ADBDGameMode_OnRepentanceLevelChanged_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_ADBDGameMode_OnRepentanceLevelChanged_Statics::DBDGameMode_eventOnRepentanceLevelChanged_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_ADBDGameMode_OnRepentanceLevelChanged()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_ADBDGameMode_OnRepentanceLevelChanged_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(ADBDGameMode::execOnRepentanceLevelChanged)
{
	P_GET_PROPERTY(FByteProperty,Z_Param_NewLevel);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->OnRepentanceLevelChanged(Z_Param_NewLevel);
	P_NATIVE_END;
}
// ********** End Class ADBDGameMode Function OnRepentanceLevelChanged *****************************

// ********** Begin Class ADBDGameMode *************************************************************
FClassRegistrationInfo Z_Registration_Info_UClass_ADBDGameMode;
UClass* ADBDGameMode::GetPrivateStaticClass()
{
	using TClass = ADBDGameMode;
	if (!Z_Registration_Info_UClass_ADBDGameMode.InnerSingleton)
	{
		GetPrivateStaticClassBody(
			TClass::StaticPackage(),
			TEXT("DBDGameMode"),
			Z_Registration_Info_UClass_ADBDGameMode.InnerSingleton,
			StaticRegisterNativesADBDGameMode,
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
	return Z_Registration_Info_UClass_ADBDGameMode.InnerSingleton;
}
UClass* Z_Construct_UClass_ADBDGameMode_NoRegister()
{
	return ADBDGameMode::GetPrivateStaticClass();
}
struct Z_Construct_UClass_ADBDGameMode_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Class_MetaDataParams[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * ADBDGameMode\n * Game mode for Dawn Beyond Death.\n * Manages world state, Repentance-driven world changes, and session flow.\n */" },
#endif
		{ "HideCategories", "Info Rendering MovementReplication Replication Actor Input Movement Collision Rendering HLOD WorldPartition DataLayers Transformation" },
		{ "IncludePath", "Game/DBDGameMode.h" },
		{ "ModuleRelativePath", "Game/DBDGameMode.h" },
		{ "ShowCategories", "Input|MouseInput Input|TouchInput" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "ADBDGameMode\nGame mode for Dawn Beyond Death.\nManages world state, Repentance-driven world changes, and session flow." },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Class ADBDGameMode constinit property declarations *****************************
// ********** End Class ADBDGameMode constinit property declarations *******************************
	static constexpr UE::CodeGen::FClassNativeFunction Funcs[] = {
		{ .NameUTF8 = UTF8TEXT("OnPlayerDeparted"), .Pointer = &ADBDGameMode::execOnPlayerDeparted },
		{ .NameUTF8 = UTF8TEXT("OnRepentanceLevelChanged"), .Pointer = &ADBDGameMode::execOnRepentanceLevelChanged },
	};
	static UObject* (*const DependentSingletons[])();
	static constexpr FClassFunctionLinkInfo FuncInfo[] = {
		{ &Z_Construct_UFunction_ADBDGameMode_OnPlayerDeparted, "OnPlayerDeparted" }, // 2769181427
		{ &Z_Construct_UFunction_ADBDGameMode_OnRepentanceLevelChanged, "OnRepentanceLevelChanged" }, // 2661926925
	};
	static_assert(UE_ARRAY_COUNT(FuncInfo) < 2048);
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<ADBDGameMode>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
}; // struct Z_Construct_UClass_ADBDGameMode_Statics
UObject* (*const Z_Construct_UClass_ADBDGameMode_Statics::DependentSingletons[])() = {
	(UObject* (*)())Z_Construct_UClass_AGameModeBase,
	(UObject* (*)())Z_Construct_UPackage__Script_DawnBeyondDeath,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_ADBDGameMode_Statics::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams Z_Construct_UClass_ADBDGameMode_Statics::ClassParams = {
	&ADBDGameMode::StaticClass,
	"Game",
	&StaticCppClassTypeInfo,
	DependentSingletons,
	FuncInfo,
	nullptr,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	UE_ARRAY_COUNT(FuncInfo),
	0,
	0,
	0x009002ACu,
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UClass_ADBDGameMode_Statics::Class_MetaDataParams), Z_Construct_UClass_ADBDGameMode_Statics::Class_MetaDataParams)
};
void ADBDGameMode::StaticRegisterNativesADBDGameMode()
{
	UClass* Class = ADBDGameMode::StaticClass();
	FNativeFunctionRegistrar::RegisterFunctions(Class, MakeConstArrayView(Z_Construct_UClass_ADBDGameMode_Statics::Funcs));
}
UClass* Z_Construct_UClass_ADBDGameMode()
{
	if (!Z_Registration_Info_UClass_ADBDGameMode.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_ADBDGameMode.OuterSingleton, Z_Construct_UClass_ADBDGameMode_Statics::ClassParams);
	}
	return Z_Registration_Info_UClass_ADBDGameMode.OuterSingleton;
}
DEFINE_VTABLE_PTR_HELPER_CTOR_NS(, ADBDGameMode);
ADBDGameMode::~ADBDGameMode() {}
// ********** End Class ADBDGameMode ***************************************************************

// ********** Begin Registration *******************************************************************
struct Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Game_DBDGameMode_h__Script_DawnBeyondDeath_Statics
{
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_ADBDGameMode, ADBDGameMode::StaticClass, TEXT("ADBDGameMode"), &Z_Registration_Info_UClass_ADBDGameMode, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(ADBDGameMode), 2728126158U) },
	};
}; // Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Game_DBDGameMode_h__Script_DawnBeyondDeath_Statics 
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Game_DBDGameMode_h__Script_DawnBeyondDeath_176667868{
	TEXT("/Script/DawnBeyondDeath"),
	Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Game_DBDGameMode_h__Script_DawnBeyondDeath_Statics::ClassInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Game_DBDGameMode_h__Script_DawnBeyondDeath_Statics::ClassInfo),
	nullptr, 0,
	nullptr, 0,
};
// ********** End Registration *********************************************************************

PRAGMA_ENABLE_DEPRECATION_WARNINGS
