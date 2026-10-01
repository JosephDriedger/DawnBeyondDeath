#pragma once

#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"

DECLARE_DELEGATE(FDBDSettingsBack);

/**
 * SDBDSettingsWidget
 * The Settings panel, shared by the main menu (ADBDMainMenuHUD) and the pause menu (ADBDHUD).
 * Pure Slate, like the rest of the UI. Every change applies and saves immediately through
 * UDBDGameUserSettings - there is no separate Apply step to forget.
 */
class DAWNBEYONDDEATH_API SDBDSettingsWidget : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SDBDSettingsWidget) {}
		SLATE_EVENT(FDBDSettingsBack, OnBack)
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);

private:
	TSharedRef<SWidget> MakeRow(const FText& Label, TFunction<FText()> GetValue, TFunction<void(int32)> Step);

	FDBDSettingsBack OnBack;
};
