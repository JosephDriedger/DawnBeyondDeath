// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "Characters/AurenCharacter.h"

#ifdef DAWNBEYONDDEATH_AurenCharacter_generated_h
#error "AurenCharacter.generated.h already included, missing '#pragma once' in AurenCharacter.h"
#endif
#define DAWNBEYONDDEATH_AurenCharacter_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS

// ********** Begin Class AAurenCharacter **********************************************************
struct Z_Construct_UClass_AAurenCharacter_Statics;
DAWNBEYONDDEATH_API UClass* Z_Construct_UClass_AAurenCharacter_NoRegister();

#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_AurenCharacter_h_32_INCLASS_NO_PURE_DECLS \
private: \
	static void StaticRegisterNativesAAurenCharacter(); \
	friend struct ::Z_Construct_UClass_AAurenCharacter_Statics; \
	static UClass* GetPrivateStaticClass(); \
	friend DAWNBEYONDDEATH_API UClass* ::Z_Construct_UClass_AAurenCharacter_NoRegister(); \
public: \
	DECLARE_CLASS2(AAurenCharacter, ADBDCharacterBase, COMPILED_IN_FLAGS(0 | CLASS_Config), CASTCLASS_None, TEXT("/Script/DawnBeyondDeath"), Z_Construct_UClass_AAurenCharacter_NoRegister) \
	DECLARE_SERIALIZER(AAurenCharacter)


#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_AurenCharacter_h_32_ENHANCED_CONSTRUCTORS \
	/** Deleted move- and copy-constructors, should never be used */ \
	AAurenCharacter(AAurenCharacter&&) = delete; \
	AAurenCharacter(const AAurenCharacter&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, AAurenCharacter); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(AAurenCharacter); \
	DEFINE_DEFAULT_CONSTRUCTOR_CALL(AAurenCharacter) \
	NO_API virtual ~AAurenCharacter();


#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_AurenCharacter_h_29_PROLOG
#define FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_AurenCharacter_h_32_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_AurenCharacter_h_32_INCLASS_NO_PURE_DECLS \
	FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_AurenCharacter_h_32_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class AAurenCharacter;

// ********** End Class AAurenCharacter ************************************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_Dawn_Beyond_Death_Source_DawnBeyondDeath_Characters_AurenCharacter_h

PRAGMA_ENABLE_DEPRECATION_WARNINGS
