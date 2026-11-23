#pragma once

#include "CoreMinimal.h"
#include "Fonts/SlateFontInfo.h"
#include "Widgets/SCompoundWidget.h"

class SButton;

/**
 * The look of every menu (PRESENTATION.md §3), in one place: colours, type, the menu button, the panel.
 * The main menu, the pause menu, Settings and Controls all build from these, so they read as one game.
 */
namespace DBDUI
{
	/** Text, dimmed text, the gold of focus, and the shade behind panels. */
	inline const FLinearColor Ink(0.95f, 0.92f, 0.85f);
	inline const FLinearColor InkDim(0.62f, 0.60f, 0.56f);
	inline const FLinearColor InkFaint(0.40f, 0.39f, 0.37f);
	inline const FLinearColor Gold(1.0f, 0.78f, 0.42f);
	inline const FLinearColor Shade(0.01f, 0.01f, 0.014f, 0.80f);

	/** Roboto at a weight ("Light", "Regular", "Bold"...), size and letter spacing (1/1000 em). */
	DAWNBEYONDDEATH_API FSlateFontInfo Font(const ANSICHAR* Weight, int32 Size, int32 LetterSpacing = 0);

	/** A heading in spaced capitals. */
	DAWNBEYONDDEATH_API TSharedRef<SWidget> Heading(const FText& Text, int32 Size = 30);

	/** A thin gold rule. */
	DAWNBEYONDDEATH_API TSharedRef<SWidget> Rule(float Width = 220.0f);

	/**
	 * The world the game is playing in, for widgets, which have no world of their own. Not GWorld: when Slate ticks
	 * in the editor's Play mode GWorld is the editor's world, so a widget that used it never found Auren.
	 */
	DAWNBEYONDDEATH_API UWorld* GameWorld();

	/** A translucent dark panel with a gold rule along its top. */
	DAWNBEYONDDEATH_API TSharedRef<SWidget> Panel(const TSharedRef<SWidget>& Content);
}

DECLARE_DELEGATE(FDBDMenuClicked);

/**
 * SDBDMenuButton
 * A menu entry: warm white text; on hover or keyboard/gamepad focus it turns gold and a short gold bar grows in front of
 * it. Clicks and hovers make the UI sounds.
 */
class DAWNBEYONDDEATH_API SDBDMenuButton : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SDBDMenuButton) : _Size(22), _bDim(false) {}
		SLATE_ARGUMENT(FText, Label)
		SLATE_ARGUMENT(int32, Size)
		SLATE_ARGUMENT(bool, bDim)
		SLATE_EVENT(FDBDMenuClicked, OnClicked)
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);

	/** The focusable part (give it keyboard focus to start menu navigation here). */
	TSharedPtr<SButton> GetButton() const { return Button; }

private:
	TSharedPtr<SButton> Button;
	bool IsLit() const;
};
