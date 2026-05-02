// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "SorenCharacter.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
static_assert(!UE_WITH_CONSTINIT_UOBJECT, "This generated code can only be compiled with !UE_WITH_CONSTINIT_OBJECT");
void EmptyLinkFunctionForGeneratedCodeSorenCharacter() {}

// ********** Begin Cross Module References ********************************************************
DAWNBEYONDDEATH_API UClass* Z_Construct_UClass_ADBDCharacterBase();
DAWNBEYONDDEATH_API UClass* Z_Construct_UClass_ASorenCharacter();
DAWNBEYONDDEATH_API UClass* Z_Construct_UClass_ASorenCharacter_NoRegister();
DAWNBEYONDDEATH_API UEnum* Z_Construct_UEnum_DawnBeyondDeath_ESorenPhase();
DAWNBEYONDDEATH_API UFunction* Z_Construct_UDelegateFunction_ASorenCharacter_OnFightResolved__DelegateSignature();
DAWNBEYONDDEATH_API UFunction* Z_Construct_UDelegateFunction_ASorenCharacter_OnFinishingMoveStarted__DelegateSignature();
DAWNBEYONDDEATH_API UFunction* Z_Construct_UDelegateFunction_ASorenCharacter_OnScriptedLossTriggered__DelegateSignature();
DAWNBEYONDDEATH_API UFunction* Z_Construct_UDelegateFunction_ASorenCharacter_OnSorenStrike__DelegateSignature();
DAWNBEYONDDEATH_API UFunction* Z_Construct_UDelegateFunction_ASorenCharacter_OnSorenWrath__DelegateSignature();
UPackage* Z_Construct_UPackage__Script_DawnBeyondDeath();
// ********** End Cross Module References **********************************************************

// ********** Begin Enum ESorenPhase ***************************************************************
static FEnumRegistrationInfo Z_Registration_Info_UEnum_ESorenPhase;
static UEnum* ESorenPhase_StaticEnum()
{
	if (!Z_Registration_Info_UEnum_ESorenPhase.OuterSingleton)
	{
		Z_Registration_Info_UEnum_ESorenPhase.OuterSingleton = GetStaticEnum(Z_Construct_UEnum_DawnBeyondDeath_ESorenPhase, (UObject*)Z_Construct_UPackage__Script_DawnBeyondDeath(), TEXT("ESorenPhase"));
	}
	return Z_Registration_Info_UEnum_ESorenPhase.OuterSingleton;
}
template<> DAWNBEYONDDEATH_NON_ATTRIBUTED_API UEnum* StaticEnum<ESorenPhase>()
{
	return ESorenPhase_StaticEnum();
}
struct Z_Construct_UEnum_DawnBeyondDeath_ESorenPhase_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Enum_MetaDataParams[] = {
		{ "BlueprintType", "true" },
		{ "Cinematic.DisplayName", "Cinematic" },
		{ "Cinematic.Name", "ESorenPhase::Cinematic" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * Boss phase \xe2\x80\x94 drives animation state and combat logic.\n * Cinematic  : Regional encounters. Soren speaks 1-2 lines, no combat.\n * Engaged    : Final boss arena. Auren can damage Soren.\n * ScriptedLoss : Soren drops below ScriptedLossThreshold. Auren is downed.\n * FinishingMove: Soren's finishing animation + dialogue plays.\n * Resolved   : Dawn fires. Grace granted. Fight is permanently over.\n */" },
#endif
		{ "Engaged.DisplayName", "Engaged" },
		{ "Engaged.Name", "ESorenPhase::Engaged" },
		{ "FinishingMove.DisplayName", "Finishing Move" },
		{ "FinishingMove.Name", "ESorenPhase::FinishingMove" },
		{ "ModuleRelativePath", "Characters/SorenCharacter.h" },
		{ "Resolved.DisplayName", "Resolved" },
		{ "Resolved.Name", "ESorenPhase::Resolved" },
		{ "ScriptedLoss.DisplayName", "Scripted Loss" },
		{ "ScriptedLoss.Name", "ESorenPhase::ScriptedLoss" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Boss phase \xe2\x80\x94 drives animation state and combat logic.\nCinematic  : Regional encounters. Soren speaks 1-2 lines, no combat.\nEngaged    : Final boss arena. Auren can damage Soren.\nScriptedLoss : Soren drops below ScriptedLossThreshold. Auren is downed.\nFinishingMove: Soren's finishing animation + dialogue plays.\nResolved   : Dawn fires. Grace granted. Fight is permanently over." },
#endif
	};
#endif // WITH_METADATA
	static constexpr UECodeGen_Private::FEnumeratorParam Enumerators[] = {
		{ "ESorenPhase::Cinematic", (int64)ESorenPhase::Cinematic },
		{ "ESorenPhase::Engaged", (int64)ESorenPhase::Engaged },
		{ "ESorenPhase::ScriptedLoss", (int64)ESorenPhase::ScriptedLoss },
		{ "ESorenPhase::FinishingMove", (int64)ESorenPhase::FinishingMove },
		{ "ESorenPhase::Resolved", (int64)ESorenPhase::Resolved },
	};
	static const UECodeGen_Private::FEnumParams EnumParams;
}; // struct Z_Construct_UEnum_DawnBeyondDeath_ESorenPhase_Statics 
const UECodeGen_Private::FEnumParams Z_Construct_UEnum_DawnBeyondDeath_ESorenPhase_Statics::EnumParams = {
	(UObject*(*)())Z_Construct_UPackage__Script_DawnBeyondDeath,
	nullptr,
	"ESorenPhase",
	"ESorenPhase",
	Z_Construct_UEnum_DawnBeyondDeath_ESorenPhase_Statics::Enumerators,
	RF_Public|RF_Transient|RF_MarkAsNative,
	UE_ARRAY_COUNT(Z_Construct_UEnum_DawnBeyondDeath_ESorenPhase_Statics::Enumerators),
	EEnumFlags::None,
	(uint8)UEnum::ECppForm::EnumClass,
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UEnum_DawnBeyondDeath_ESorenPhase_Statics::Enum_MetaDataParams), Z_Construct_UEnum_DawnBeyondDeath_ESorenPhase_Statics::Enum_MetaDataParams)
};
UEnum* Z_Construct_UEnum_DawnBeyondDeath_ESorenPhase()
{
	if (!Z_Registration_Info_UEnum_ESorenPhase.InnerSingleton)
	{
		UECodeGen_Private::ConstructUEnum(Z_Registration_Info_UEnum_ESorenPhase.InnerSingleton, Z_Construct_UEnum_DawnBeyondDeath_ESorenPhase_Statics::EnumParams);
	}
	return Z_Registration_Info_UEnum_ESorenPhase.InnerSingleton;
}
// ********** End Enum ESorenPhase *****************************************************************

// ********** Begin Delegate FOnScriptedLossTriggered **********************************************
struct Z_Construct_UDelegateFunction_ASorenCharacter_OnScriptedLossTriggered__DelegateSignature_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Fired when Soren HP crosses the scripted-loss threshold */" },
#endif
		{ "ModuleRelativePath", "Characters/SorenCharacter.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Fired when Soren HP crosses the scripted-loss threshold" },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Delegate FOnScriptedLossTriggered constinit property declarations **************
// ********** End Delegate FOnScriptedLossTriggered constinit property declarations ****************
	static const UECodeGen_Private::FDelegateFunctionParams FuncParams;
};
const UECodeGen_Private::FDelegateFunctionParams Z_Construct_UDelegateFunction_ASorenCharacter_OnScriptedLossTriggered__DelegateSignature_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_ASorenCharacter, nullptr, "OnScriptedLossTriggered__DelegateSignature", 	nullptr, 
	0, 
0,
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00130000, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UDelegateFunction_ASorenCharacter_OnScriptedLossTriggered__DelegateSignature_Statics::Function_MetaDataParams), Z_Construct_UDelegateFunction_ASorenCharacter_OnScriptedLossTriggered__DelegateSignature_Statics::Function_MetaDataParams)},  };
UFunction* Z_Construct_UDelegateFunction_ASorenCharacter_OnScriptedLossTriggered__DelegateSignature()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUDelegateFunction(&ReturnFunction, Z_Construct_UDelegateFunction_ASorenCharacter_OnScriptedLossTriggered__DelegateSignature_Statics::FuncParams);
	}
	return ReturnFunction;
}
void ASorenCharacter::FOnScriptedLossTriggered_DelegateWrapper(const FMulticastScriptDelegate& OnScriptedLossTriggered)
{
	OnScriptedLossTriggered.ProcessMulticastDelegate<UObject>(NULL);
}
// ********** End Delegate FOnScriptedLossTriggered ************************************************

// ********** Begin Delegate FOnFinishingMoveStarted ***********************************************
struct Z_Construct_UDelegateFunction_ASorenCharacter_OnFinishingMoveStarted__DelegateSignature_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Fired when the finishing move animation should play */" },
#endif
		{ "ModuleRelativePath", "Characters/SorenCharacter.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Fired when the finishing move animation should play" },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Delegate FOnFinishingMoveStarted constinit property declarations ***************
// ********** End Delegate FOnFinishingMoveStarted constinit property declarations *****************
	static const UECodeGen_Private::FDelegateFunctionParams FuncParams;
};
const UECodeGen_Private::FDelegateFunctionParams Z_Construct_UDelegateFunction_ASorenCharacter_OnFinishingMoveStarted__DelegateSignature_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_ASorenCharacter, nullptr, "OnFinishingMoveStarted__DelegateSignature", 	nullptr, 
	0, 
0,
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00130000, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UDelegateFunction_ASorenCharacter_OnFinishingMoveStarted__DelegateSignature_Statics::Function_MetaDataParams), Z_Construct_UDelegateFunction_ASorenCharacter_OnFinishingMoveStarted__DelegateSignature_Statics::Function_MetaDataParams)},  };
UFunction* Z_Construct_UDelegateFunction_ASorenCharacter_OnFinishingMoveStarted__DelegateSignature()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUDelegateFunction(&ReturnFunction, Z_Construct_UDelegateFunction_ASorenCharacter_OnFinishingMoveStarted__DelegateSignature_Statics::FuncParams);
	}
	return ReturnFunction;
}
void ASorenCharacter::FOnFinishingMoveStarted_DelegateWrapper(const FMulticastScriptDelegate& OnFinishingMoveStarted)
{
	OnFinishingMoveStarted.ProcessMulticastDelegate<UObject>(NULL);
}
// ********** End Delegate FOnFinishingMoveStarted *************************************************

// ********** Begin Delegate FOnFightResolved ******************************************************
struct Z_Construct_UDelegateFunction_ASorenCharacter_OnFightResolved__DelegateSignature_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Fired when the dawn resolves the fight \xe2\x80\x94 trigger Grace cutscene from here */" },
#endif
		{ "ModuleRelativePath", "Characters/SorenCharacter.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Fired when the dawn resolves the fight \xe2\x80\x94 trigger Grace cutscene from here" },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Delegate FOnFightResolved constinit property declarations **********************
// ********** End Delegate FOnFightResolved constinit property declarations ************************
	static const UECodeGen_Private::FDelegateFunctionParams FuncParams;
};
const UECodeGen_Private::FDelegateFunctionParams Z_Construct_UDelegateFunction_ASorenCharacter_OnFightResolved__DelegateSignature_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_ASorenCharacter, nullptr, "OnFightResolved__DelegateSignature", 	nullptr, 
	0, 
0,
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00130000, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UDelegateFunction_ASorenCharacter_OnFightResolved__DelegateSignature_Statics::Function_MetaDataParams), Z_Construct_UDelegateFunction_ASorenCharacter_OnFightResolved__DelegateSignature_Statics::Function_MetaDataParams)},  };
UFunction* Z_Construct_UDelegateFunction_ASorenCharacter_OnFightResolved__DelegateSignature()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUDelegateFunction(&ReturnFunction, Z_Construct_UDelegateFunction_ASorenCharacter_OnFightResolved__DelegateSignature_Statics::FuncParams);
	}
	return ReturnFunction;
}
void ASorenCharacter::FOnFightResolved_DelegateWrapper(const FMulticastScriptDelegate& OnFightResolved)
{
	OnFightResolved.ProcessMulticastDelegate<UObject>(NULL);
}
// ********** End Delegate FOnFightResolved ********************************************************

// ********** Begin Delegate FOnSorenStrike ********************************************************
struct Z_Construct_UDelegateFunction_ASorenCharacter_OnSorenStrike__DelegateSignature_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Fired when Soren begins a melee strike \xe2\x80\x94 play anim, apply damage at keyframe */" },
#endif
		{ "ModuleRelativePath", "Characters/SorenCharacter.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Fired when Soren begins a melee strike \xe2\x80\x94 play anim, apply damage at keyframe" },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Delegate FOnSorenStrike constinit property declarations ************************
// ********** End Delegate FOnSorenStrike constinit property declarations **************************
	static const UECodeGen_Private::FDelegateFunctionParams FuncParams;
};
const UECodeGen_Private::FDelegateFunctionParams Z_Construct_UDelegateFunction_ASorenCharacter_OnSorenStrike__DelegateSignature_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_ASorenCharacter, nullptr, "OnSorenStrike__DelegateSignature", 	nullptr, 
	0, 
0,
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00130000, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UDelegateFunction_ASorenCharacter_OnSorenStrike__DelegateSignature_Statics::Function_MetaDataParams), Z_Construct_UDelegateFunction_ASorenCharacter_OnSorenStrike__DelegateSignature_Statics::Function_MetaDataParams)},  };
UFunction* Z_Construct_UDelegateFunction_ASorenCharacter_OnSorenStrike__DelegateSignature()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUDelegateFunction(&ReturnFunction, Z_Construct_UDelegateFunction_ASorenCharacter_OnSorenStrike__DelegateSignature_Statics::FuncParams);
	}
	return ReturnFunction;
}
void ASorenCharacter::FOnSorenStrike_DelegateWrapper(const FMulticastScriptDelegate& OnSorenStrike)
{
	OnSorenStrike.ProcessMulticastDelegate<UObject>(NULL);
}
// ********** End Delegate FOnSorenStrike **********************************************************

// ********** Begin Delegate FOnSorenWrath *********************************************************
struct Z_Construct_UDelegateFunction_ASorenCharacter_OnSorenWrath__DelegateSignature_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Fired when Soren uses his Angel's Wrath area burst \xe2\x80\x94 play VFX, apply damage */" },
#endif
		{ "ModuleRelativePath", "Characters/SorenCharacter.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Fired when Soren uses his Angel's Wrath area burst \xe2\x80\x94 play VFX, apply damage" },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Delegate FOnSorenWrath constinit property declarations *************************
// ********** End Delegate FOnSorenWrath constinit property declarations ***************************
	static const UECodeGen_Private::FDelegateFunctionParams FuncParams;
};
const UECodeGen_Private::FDelegateFunctionParams Z_Construct_UDelegateFunction_ASorenCharacter_OnSorenWrath__DelegateSignature_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_ASorenCharacter, nullptr, "OnSorenWrath__DelegateSignature", 	nullptr, 
	0, 
0,
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00130000, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UDelegateFunction_ASorenCharacter_OnSorenWrath__DelegateSignature_Statics::Function_MetaDataParams), Z_Construct_UDelegateFunction_ASorenCharacter_OnSorenWrath__DelegateSignature_Statics::Function_MetaDataParams)},  };
UFunction* Z_Construct_UDelegateFunction_ASorenCharacter_OnSorenWrath__DelegateSignature()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUDelegateFunction(&ReturnFunction, Z_Construct_UDelegateFunction_ASorenCharacter_OnSorenWrath__DelegateSignature_Statics::FuncParams);
	}
	return ReturnFunction;
}
void ASorenCharacter::FOnSorenWrath_DelegateWrapper(const FMulticastScriptDelegate& OnSorenWrath)
{
	OnSorenWrath.ProcessMulticastDelegate<UObject>(NULL);
}
// ********** End Delegate FOnSorenWrath ***********************************************************

// ********** Begin Class ASorenCharacter Function ApplyStrikeDamageToPlayer ***********************
struct Z_Construct_UFunction_ASorenCharacter_ApplyStrikeDamageToPlayer_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Dawn|Soren" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// \xe2\x94\x80\xe2\x94\x80 Attack helpers called from Blueprint at animation keyframes \xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\n" },
#endif
		{ "ModuleRelativePath", "Characters/SorenCharacter.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "\xe2\x94\x80\xe2\x94\x80 Attack helpers called from Blueprint at animation keyframes \xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80" },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Function ApplyStrikeDamageToPlayer constinit property declarations *************
// ********** End Function ApplyStrikeDamageToPlayer constinit property declarations ***************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_ASorenCharacter_ApplyStrikeDamageToPlayer_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_ASorenCharacter, nullptr, "ApplyStrikeDamageToPlayer", 	nullptr, 
	0, 
0,
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_ASorenCharacter_ApplyStrikeDamageToPlayer_Statics::Function_MetaDataParams), Z_Construct_UFunction_ASorenCharacter_ApplyStrikeDamageToPlayer_Statics::Function_MetaDataParams)},  };
UFunction* Z_Construct_UFunction_ASorenCharacter_ApplyStrikeDamageToPlayer()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_ASorenCharacter_ApplyStrikeDamageToPlayer_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(ASorenCharacter::execApplyStrikeDamageToPlayer)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->ApplyStrikeDamageToPlayer();
	P_NATIVE_END;
}
// ********** End Class ASorenCharacter Function ApplyStrikeDamageToPlayer *************************

// ********** Begin Class ASorenCharacter Function ApplyWrathDamageToPlayer ************************
struct Z_Construct_UFunction_ASorenCharacter_ApplyWrathDamageToPlayer_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Dawn|Soren" },
		{ "ModuleRelativePath", "Characters/SorenCharacter.h" },
	};
#endif // WITH_METADATA

// ********** Begin Function ApplyWrathDamageToPlayer constinit property declarations **************
// ********** End Function ApplyWrathDamageToPlayer constinit property declarations ****************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_ASorenCharacter_ApplyWrathDamageToPlayer_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_ASorenCharacter, nullptr, "ApplyWrathDamageToPlayer", 	nullptr, 
	0, 
0,
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_ASorenCharacter_ApplyWrathDamageToPlayer_Statics::Function_MetaDataParams), Z_Construct_UFunction_ASorenCharacter_ApplyWrathDamageToPlayer_Statics::Function_MetaDataParams)},  };
UFunction* Z_Construct_UFunction_ASorenCharacter_ApplyWrathDamageToPlayer()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_ASorenCharacter_ApplyWrathDamageToPlayer_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(ASorenCharacter::execApplyWrathDamageToPlayer)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->ApplyWrathDamageToPlayer();
	P_NATIVE_END;
}
// ********** End Class ASorenCharacter Function ApplyWrathDamageToPlayer **************************

// ********** Begin Class ASorenCharacter Function BeginBossFight **********************************
struct Z_Construct_UFunction_ASorenCharacter_BeginBossFight_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Dawn|Soren" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Call this from the level Blueprint / cinematic trigger to begin the boss fight */" },
#endif
		{ "ModuleRelativePath", "Characters/SorenCharacter.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Call this from the level Blueprint / cinematic trigger to begin the boss fight" },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Function BeginBossFight constinit property declarations ************************
// ********** End Function BeginBossFight constinit property declarations **************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_ASorenCharacter_BeginBossFight_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_ASorenCharacter, nullptr, "BeginBossFight", 	nullptr, 
	0, 
0,
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_ASorenCharacter_BeginBossFight_Statics::Function_MetaDataParams), Z_Construct_UFunction_ASorenCharacter_BeginBossFight_Statics::Function_MetaDataParams)},  };
UFunction* Z_Construct_UFunction_ASorenCharacter_BeginBossFight()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_ASorenCharacter_BeginBossFight_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(ASorenCharacter::execBeginBossFight)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->BeginBossFight();
	P_NATIVE_END;
}
// ********** End Class ASorenCharacter Function BeginBossFight ************************************

// ********** Begin Class ASorenCharacter Function FinishingMoveComplete ***************************
struct Z_Construct_UFunction_ASorenCharacter_FinishingMoveComplete_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "Category", "Dawn|Soren" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Call from Blueprint after the finishing move animation completes */" },
#endif
		{ "ModuleRelativePath", "Characters/SorenCharacter.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Call from Blueprint after the finishing move animation completes" },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Function FinishingMoveComplete constinit property declarations *****************
// ********** End Function FinishingMoveComplete constinit property declarations *******************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_ASorenCharacter_FinishingMoveComplete_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_ASorenCharacter, nullptr, "FinishingMoveComplete", 	nullptr, 
	0, 
0,
RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_ASorenCharacter_FinishingMoveComplete_Statics::Function_MetaDataParams), Z_Construct_UFunction_ASorenCharacter_FinishingMoveComplete_Statics::Function_MetaDataParams)},  };
UFunction* Z_Construct_UFunction_ASorenCharacter_FinishingMoveComplete()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_ASorenCharacter_FinishingMoveComplete_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(ASorenCharacter::execFinishingMoveComplete)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->FinishingMoveComplete();
	P_NATIVE_END;
}
// ********** End Class ASorenCharacter Function FinishingMoveComplete *****************************

// ********** Begin Class ASorenCharacter **********************************************************
FClassRegistrationInfo Z_Registration_Info_UClass_ASorenCharacter;
UClass* ASorenCharacter::GetPrivateStaticClass()
{
	using TClass = ASorenCharacter;
	if (!Z_Registration_Info_UClass_ASorenCharacter.InnerSingleton)
	{
		GetPrivateStaticClassBody(
			TClass::StaticPackage(),
			TEXT("SorenCharacter"),
			Z_Registration_Info_UClass_ASorenCharacter.InnerSingleton,
			StaticRegisterNativesASorenCharacter,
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
	return Z_Registration_Info_UClass_ASorenCharacter.InnerSingleton;
}
UClass* Z_Construct_UClass_ASorenCharacter_NoRegister()
{
	return ASorenCharacter::GetPrivateStaticClass();
}
struct Z_Construct_UClass_ASorenCharacter_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Class_MetaDataParams[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n * ASorenCharacter\n * The antagonist. An Angel who refused to pass through death and now\n * enforces the darkness \xe2\x80\x94 believing suffering is the only true grace.\n *\n * Combat design (GDD \xc2\xa7""10.1):\n *   The final boss fight is scripted to be unwinnable.\n *   Auren damages Soren normally until ScriptedLossThreshold is reached.\n *   At that point the fight stops \xe2\x80\x94 Soren executes a finishing move,\n *   Auren falls, and the Dawn fires the ending Grace event.\n *\n * Blueprint handles: movement AI, attack anims, cinematic sequences.\n * C++ handles: HP tracking, threshold detection, phase transitions, death prevention.\n */" },
#endif
		{ "HideCategories", "Navigation" },
		{ "IncludePath", "Characters/SorenCharacter.h" },
		{ "ModuleRelativePath", "Characters/SorenCharacter.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "ASorenCharacter\nThe antagonist. An Angel who refused to pass through death and now\nenforces the darkness \xe2\x80\x94 believing suffering is the only true grace.\n\nCombat design (GDD \xc2\xa7""10.1):\n  The final boss fight is scripted to be unwinnable.\n  Auren damages Soren normally until ScriptedLossThreshold is reached.\n  At that point the fight stops \xe2\x80\x94 Soren executes a finishing move,\n  Auren falls, and the Dawn fires the ending Grace event.\n\nBlueprint handles: movement AI, attack anims, cinematic sequences.\nC++ handles: HP tracking, threshold detection, phase transitions, death prevention." },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Phase_MetaData[] = {
		{ "Category", "Dawn|Soren" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "// \xe2\x94\x80\xe2\x94\x80 Boss Phase \xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\n" },
#endif
		{ "ModuleRelativePath", "Characters/SorenCharacter.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "\xe2\x94\x80\xe2\x94\x80 Boss Phase \xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_ScriptedLossThreshold_MetaData[] = {
		{ "Category", "Dawn|Soren" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Normalised HP at which the scripted loss sequence fires (GDD: 0.40) */" },
#endif
		{ "ModuleRelativePath", "Characters/SorenCharacter.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Normalised HP at which the scripted loss sequence fires (GDD: 0.40)" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_GraceOnResolution_MetaData[] = {
		{ "Category", "Dawn|Soren" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** How much Grace is granted to Auren when the dawn resolves the fight */" },
#endif
		{ "ModuleRelativePath", "Characters/SorenCharacter.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "How much Grace is granted to Auren when the dawn resolves the fight" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_StrikeDamage_MetaData[] = {
		{ "Category", "Dawn|Soren" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Damage Soren deals per melee strike */" },
#endif
		{ "ModuleRelativePath", "Characters/SorenCharacter.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Damage Soren deals per melee strike" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_WrathDamage_MetaData[] = {
		{ "Category", "Dawn|Soren" },
#if !UE_BUILD_SHIPPING
		{ "Comment", "/** Damage Soren's area wrath attack deals */" },
#endif
		{ "ModuleRelativePath", "Characters/SorenCharacter.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Damage Soren's area wrath attack deals" },
#endif
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_OnScriptedLossTriggered_MetaData[] = {
		{ "Category", "Dawn|Soren" },
		{ "ModuleRelativePath", "Characters/SorenCharacter.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_OnFinishingMoveStarted_MetaData[] = {
		{ "Category", "Dawn|Soren" },
		{ "ModuleRelativePath", "Characters/SorenCharacter.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_OnFightResolved_MetaData[] = {
		{ "Category", "Dawn|Soren" },
		{ "ModuleRelativePath", "Characters/SorenCharacter.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_OnSorenStrike_MetaData[] = {
		{ "Category", "Dawn|Soren" },
		{ "ModuleRelativePath", "Characters/SorenCharacter.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_OnSorenWrath_MetaData[] = {
		{ "Category", "Dawn|Soren" },
		{ "ModuleRelativePath", "Characters/SorenCharacter.h" },
	};
#endif // WITH_METADATA

// ********** Begin Class ASorenCharacter constinit property declarations **************************
	static const UECodeGen_Private::FBytePropertyParams NewProp_Phase_Underlying;
	static const UECodeGen_Private::FEnumPropertyParams NewProp_Phase;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_ScriptedLossThreshold;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_GraceOnResolution;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_StrikeDamage;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_WrathDamage;
	static const UECodeGen_Private::FMulticastDelegatePropertyParams NewProp_OnScriptedLossTriggered;
	static const UECodeGen_Private::FMulticastDelegatePropertyParams NewProp_OnFinishingMoveStarted;
	static const UECodeGen_Private::FMulticastDelegatePropertyParams NewProp_OnFightResolved;
	static const UECodeGen_Private::FMulticastDelegatePropertyParams NewProp_OnSorenStrike;
	static const UECodeGen_Private::FMulticastDelegatePropertyParams NewProp_OnSorenWrath;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Class ASorenCharacter constinit property declarations ****************************
	static constexpr UE::CodeGen::FClassNativeFunction Funcs[] = {
		{ .NameUTF8 = UTF8TEXT("ApplyStrikeDamageToPlayer"), .Pointer = &ASorenCharacter::execApplyStrikeDamageToPlayer },
		{ .NameUTF8 = UTF8TEXT("ApplyWrathDamageToPlayer"), .Pointer = &ASorenCharacter::execApplyWrathDamageToPlayer },
		{ .NameUTF8 = UTF8TEXT("BeginBossFight"), .Pointer = &ASorenCharacter::execBeginBossFight },
		{ .NameUTF8 = UTF8TEXT("FinishingMoveComplete"), .Pointer = &ASorenCharacter::execFinishingMoveComplete },
	};
	static UObject* (*const DependentSingletons[])();
	static constexpr FClassFunctionLinkInfo FuncInfo[] = {
		{ &Z_Construct_UFunction_ASorenCharacter_ApplyStrikeDamageToPlayer, "ApplyStrikeDamageToPlayer" }, // 2028677632
		{ &Z_Construct_UFunction_ASorenCharacter_ApplyWrathDamageToPlayer, "ApplyWrathDamageToPlayer" }, // 1796362524
		{ &Z_Construct_UFunction_ASorenCharacter_BeginBossFight, "BeginBossFight" }, // 65182000
		{ &Z_Construct_UFunction_ASorenCharacter_FinishingMoveComplete, "FinishingMoveComplete" }, // 2640434342
		{ &Z_Construct_UDelegateFunction_ASorenCharacter_OnFightResolved__DelegateSignature, "OnFightResolved__DelegateSignature" }, // 3560547127
		{ &Z_Construct_UDelegateFunction_ASorenCharacter_OnFinishingMoveStarted__DelegateSignature, "OnFinishingMoveStarted__DelegateSignature" }, // 3072537456
		{ &Z_Construct_UDelegateFunction_ASorenCharacter_OnScriptedLossTriggered__DelegateSignature, "OnScriptedLossTriggered__DelegateSignature" }, // 3377202292
		{ &Z_Construct_UDelegateFunction_ASorenCharacter_OnSorenStrike__DelegateSignature, "OnSorenStrike__DelegateSignature" }, // 2265601842
		{ &Z_Construct_UDelegateFunction_ASorenCharacter_OnSorenWrath__DelegateSignature, "OnSorenWrath__DelegateSignature" }, // 536486586
	};
	static_assert(UE_ARRAY_COUNT(FuncInfo) < 2048);
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<ASorenCharacter>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
}; // struct Z_Construct_UClass_ASorenCharacter_Statics

// ********** Begin Class ASorenCharacter Property Definitions *************************************
const UECodeGen_Private::FBytePropertyParams Z_Construct_UClass_ASorenCharacter_Statics::NewProp_Phase_Underlying = { "UnderlyingType", nullptr, (EPropertyFlags)0x0000000000000000, UECodeGen_Private::EPropertyGenFlags::Byte, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, 0, nullptr, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FEnumPropertyParams Z_Construct_UClass_ASorenCharacter_Statics::NewProp_Phase = { "Phase", nullptr, (EPropertyFlags)0x0010000000020015, UECodeGen_Private::EPropertyGenFlags::Enum, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ASorenCharacter, Phase), Z_Construct_UEnum_DawnBeyondDeath_ESorenPhase, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Phase_MetaData), NewProp_Phase_MetaData) }; // 866297365
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_ASorenCharacter_Statics::NewProp_ScriptedLossThreshold = { "ScriptedLossThreshold", nullptr, (EPropertyFlags)0x0010000000000015, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ASorenCharacter, ScriptedLossThreshold), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_ScriptedLossThreshold_MetaData), NewProp_ScriptedLossThreshold_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_ASorenCharacter_Statics::NewProp_GraceOnResolution = { "GraceOnResolution", nullptr, (EPropertyFlags)0x0010000000000015, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ASorenCharacter, GraceOnResolution), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_GraceOnResolution_MetaData), NewProp_GraceOnResolution_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_ASorenCharacter_Statics::NewProp_StrikeDamage = { "StrikeDamage", nullptr, (EPropertyFlags)0x0010000000000015, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ASorenCharacter, StrikeDamage), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_StrikeDamage_MetaData), NewProp_StrikeDamage_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_ASorenCharacter_Statics::NewProp_WrathDamage = { "WrathDamage", nullptr, (EPropertyFlags)0x0010000000000015, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ASorenCharacter, WrathDamage), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_WrathDamage_MetaData), NewProp_WrathDamage_MetaData) };
const UECodeGen_Private::FMulticastDelegatePropertyParams Z_Construct_UClass_ASorenCharacter_Statics::NewProp_OnScriptedLossTriggered = { "OnScriptedLossTriggered", nullptr, (EPropertyFlags)0x0010000010080000, UECodeGen_Private::EPropertyGenFlags::InlineMulticastDelegate, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ASorenCharacter, OnScriptedLossTriggered), Z_Construct_UDelegateFunction_ASorenCharacter_OnScriptedLossTriggered__DelegateSignature, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_OnScriptedLossTriggered_MetaData), NewProp_OnScriptedLossTriggered_MetaData) }; // 3377202292
const UECodeGen_Private::FMulticastDelegatePropertyParams Z_Construct_UClass_ASorenCharacter_Statics::NewProp_OnFinishingMoveStarted = { "OnFinishingMoveStarted", nullptr, (EPropertyFlags)0x0010000010080000, UECodeGen_Private::EPropertyGenFlags::InlineMulticastDelegate, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ASorenCharacter, OnFinishingMoveStarted), Z_Construct_UDelegateFunction_ASorenCharacter_OnFinishingMoveStarted__DelegateSignature, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_OnFinishingMoveStarted_MetaData), NewProp_OnFinishingMoveStarted_MetaData) }; // 3072537456
const UECodeGen_Private::FMulticastDelegatePropertyParams Z_Construct_UClass_ASorenCharacter_Statics::NewProp_OnFightResolved = { "OnFightResolved", nullptr, (EPropertyFlags)0x0010000010080000, UECodeGen_Private::EPropertyGenFlags::InlineMulticastDelegate, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ASorenCharacter, OnFightResolved), Z_Construct_UDelegateFunction_ASorenCharacter_OnFightResolved__DelegateSignature, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_OnFightResolved_MetaData), NewProp_OnFightResolved_MetaData) }; // 3560547127
const UECodeGen_Private::FMulticastDelegatePropertyParams Z_Construct_UClass_ASorenCharacter_Statics::NewProp_OnSorenStrike = { "OnSorenStrike", nullptr, (EPropertyFlags)0x0010000010080000, UECodeGen_Private::EPropertyGenFlags::InlineMulticastDelegate, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ASorenCharacter, OnSorenStrike), Z_Construct_UDelegateFunction_ASorenCharacter_OnSorenStrike__DelegateSignature, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_OnSorenStrike_MetaData), NewProp_OnSorenStrike_MetaData) }; // 2265601842
const UECodeGen_Private::FMulticastDelegatePropertyParams Z_Construct_UClass_ASorenCharacter_Statics::NewProp_OnSorenWrath = { "OnSorenWrath", nullptr, (EPropertyFlags)0x0010000010080000, UECodeGen_Private::EPropertyGenFlags::InlineMulticastDelegate, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(ASorenCharacter, OnSorenWrath), Z_Construct_UDelegateFunction_ASorenCharacter_OnSorenWrath__DelegateSignature, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_OnSorenWrath_MetaData), NewProp_OnSorenWrath_MetaData) }; // 536486586
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UClass_ASorenCharacter_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ASorenCharacter_Statics::NewProp_Phase_Underlying,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ASorenCharacter_Statics::NewProp_Phase,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ASorenCharacter_Statics::NewProp_ScriptedLossThreshold,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ASorenCharacter_Statics::NewProp_GraceOnResolution,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ASorenCharacter_Statics::NewProp_StrikeDamage,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ASorenCharacter_Statics::NewProp_WrathDamage,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ASorenCharacter_Statics::NewProp_OnScriptedLossTriggered,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ASorenCharacter_Statics::NewProp_OnFinishingMoveStarted,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ASorenCharacter_Statics::NewProp_OnFightResolved,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ASorenCharacter_Statics::NewProp_OnSorenStrike,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_ASorenCharacter_Statics::NewProp_OnSorenWrath,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_ASorenCharacter_Statics::PropPointers) < 2048);
// ********** End Class ASorenCharacter Property Definitions ***************************************
UObject* (*const Z_Construct_UClass_ASorenCharacter_Statics::DependentSingletons[])() = {
	(UObject* (*)())Z_Construct_UClass_ADBDCharacterBase,
	(UObject* (*)())Z_Construct_UPackage__Script_DawnBeyondDeath,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_ASorenCharacter_Statics::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams Z_Construct_UClass_ASorenCharacter_Statics::ClassParams = {
	&ASorenCharacter::StaticClass,
	"Game",
	&StaticCppClassTypeInfo,
	DependentSingletons,
	FuncInfo,
	Z_Construct_UClass_ASorenCharacter_Statics::PropPointers,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	UE_ARRAY_COUNT(FuncInfo),
	UE_ARRAY_COUNT(Z_Construct_UClass_ASorenCharacter_Statics::PropPointers),
	0,
	0x009000A4u,
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UClass_ASorenCharacter_Statics::Class_MetaDataParams), Z_Construct_UClass_ASorenCharacter_Statics::Class_MetaDataParams)
};
void ASorenCharacter::StaticRegisterNativesASorenCharacter()
{
	UClass* Class = ASorenCharacter::StaticClass();
	FNativeFunctionRegistrar::RegisterFunctions(Class, MakeConstArrayView(Z_Construct_UClass_ASorenCharacter_Statics::Funcs));
}
UClass* Z_Construct_UClass_ASorenCharacter()
{
	if (!Z_Registration_Info_UClass_ASorenCharacter.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_ASorenCharacter.OuterSingleton, Z_Construct_UClass_ASorenCharacter_Statics::ClassParams);
	}
	return Z_Registration_Info_UClass_ASorenCharacter.OuterSingleton;
}
DEFINE_VTABLE_PTR_HELPER_CTOR_NS(, ASorenCharacter);
ASorenCharacter::~ASorenCharacter() {}
// ********** End Class ASorenCharacter ************************************************************

// ********** Begin Registration *******************************************************************
struct Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_SorenCharacter_h__Script_DawnBeyondDeath_Statics
{
	static constexpr FEnumRegisterCompiledInInfo EnumInfo[] = {
		{ ESorenPhase_StaticEnum, TEXT("ESorenPhase"), &Z_Registration_Info_UEnum_ESorenPhase, CONSTRUCT_RELOAD_VERSION_INFO(FEnumReloadVersionInfo, 866297365U) },
	};
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_ASorenCharacter, ASorenCharacter::StaticClass, TEXT("ASorenCharacter"), &Z_Registration_Info_UClass_ASorenCharacter, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(ASorenCharacter), 3177543604U) },
	};
}; // Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_SorenCharacter_h__Script_DawnBeyondDeath_Statics 
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_SorenCharacter_h__Script_DawnBeyondDeath_3858430865{
	TEXT("/Script/DawnBeyondDeath"),
	Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_SorenCharacter_h__Script_DawnBeyondDeath_Statics::ClassInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_SorenCharacter_h__Script_DawnBeyondDeath_Statics::ClassInfo),
	nullptr, 0,
	Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_SorenCharacter_h__Script_DawnBeyondDeath_Statics::EnumInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_SorenCharacter_h__Script_DawnBeyondDeath_Statics::EnumInfo),
};
// ********** End Registration *********************************************************************

PRAGMA_ENABLE_DEPRECATION_WARNINGS
