#pragma once

#include "CoreMinimal.h"
#include "Abilities/DBDAbilityTypes.h"
#include "Widgets/SCompoundWidget.h"

/**
 * The game's controls, for people (PRESENTATION.md §2). The keys come from IMC_Default itself, so the Controls screen and
 * the ability notices can never disagree with the real bindings; only the names and what each action does live here.
 */
namespace DBDControls
{
	/** The keys bound to an input action (by asset name, e.g. "IA_Beam"), keyboard/mouse or gamepad, ready to show. */
	DAWNBEYONDDEATH_API FText KeysFor(FName ActionName, bool bGamepad);

	/** The input action an ability is used with. */
	DAWNBEYONDDEATH_API FName ActionFor(EDBDAbility Ability);

	/** What an ability does, in the Controls screen's words ("Hold. Held on a Corrupt to the end, it purifies"). */
	DAWNBEYONDDEATH_API FText WhatFor(EDBDAbility Ability);
}

DECLARE_DELEGATE(FDBDControlsBack);

/**
 * SDBDControlsWidget
 * Every action with its keyboard/mouse keys and its gamepad button, in groups. In play (bInGame) the abilities Auren has
 * not been given yet are listed dimmed, "not yet found".
 */
class DAWNBEYONDDEATH_API SDBDControlsWidget : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SDBDControlsWidget) : _bInGame(false) {}
		SLATE_ARGUMENT(bool, bInGame)
		SLATE_ARGUMENT(TWeakObjectPtr<class UDBDGameInstance>, GameInstance)
		SLATE_EVENT(FDBDControlsBack, OnBack)
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);
};
