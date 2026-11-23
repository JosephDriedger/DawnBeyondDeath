#include "Game/DBDUIStyle.h"

#include "Game/DBDAudio.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "Styling/CoreStyle.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Text/STextBlock.h"

FSlateFontInfo DBDUI::Font(const ANSICHAR* Weight, int32 Size, int32 LetterSpacing)
{
	FSlateFontInfo F = FCoreStyle::GetDefaultFontStyle(Weight, Size);
	F.LetterSpacing = LetterSpacing;
	return F;
}

TSharedRef<SWidget> DBDUI::Heading(const FText& Text, int32 Size)
{
	return SNew(STextBlock)
		.Text(Text.ToUpper())
		.Font(Font("Light", Size, 320))
		.ColorAndOpacity(Ink)
		.ShadowOffset(FVector2D(0.0f, 2.0f))
		.ShadowColorAndOpacity(FLinearColor(0.0f, 0.0f, 0.0f, 0.7f));
}

TSharedRef<SWidget> DBDUI::Rule(float Width)
{
	return SNew(SBox).WidthOverride(Width).HeightOverride(1.5f)
		[
			SNew(SBorder)
			.BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush"))
			.BorderBackgroundColor(FLinearColor(Gold.R, Gold.G, Gold.B, 0.75f))
		];
}

TSharedRef<SWidget> DBDUI::Panel(const TSharedRef<SWidget>& Content)
{
	return SNew(SVerticalBox)
		+ SVerticalBox::Slot().AutoHeight()
		[
			SNew(SBox).HeightOverride(1.5f)
			[
				SNew(SBorder)
				.BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush"))
				.BorderBackgroundColor(FLinearColor(Gold.R, Gold.G, Gold.B, 0.6f))
			]
		]
		+ SVerticalBox::Slot().AutoHeight()
		[
			SNew(SBorder)
			.BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush"))
			.BorderBackgroundColor(Shade)
			.Padding(FMargin(56.0f, 36.0f))
			[
				Content
			]
		];
}

void SDBDMenuButton::Construct(const FArguments& InArgs)
{
	const FDBDMenuClicked OnClicked = InArgs._OnClicked;
	const bool bDim = InArgs._bDim;
	ChildSlot
	[
		SAssignNew(Button, SButton)
		.ButtonStyle(FCoreStyle::Get(), "NoBorder")
		.ContentPadding(FMargin(0.0f, 5.0f))
		.IsFocusable(true)
		.OnClicked_Lambda([OnClicked]() { DBDAudio::PlayUi(TEXT("Ui_Click")); OnClicked.ExecuteIfBound(); return FReply::Handled(); })
		.OnHovered_Lambda([this]() { DBDAudio::PlayUi(TEXT("Ui_Hover")); })
		[
			SNew(SHorizontalBox)
			// the gold bar that grows in front of the focused entry
			+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(FMargin(0.0f, 0.0f, 12.0f, 0.0f))
			[
				SNew(SBox)
				.WidthOverride_Lambda([this]() { return FOptionalSize(IsLit() ? 22.0f : 6.0f); })
				.HeightOverride(2.0f)
				[
					SNew(SBorder)
					.BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush"))
					.BorderBackgroundColor_Lambda([this]() { return FSlateColor(IsLit() ? DBDUI::Gold : FLinearColor(1.0f, 1.0f, 1.0f, 0.18f)); })
				]
			]
			+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)
			[
				SNew(STextBlock)
				.Text(InArgs._Label.ToUpper())
				.Font(DBDUI::Font("Regular", InArgs._Size, 180))
				.ColorAndOpacity_Lambda([this, bDim]() { return FSlateColor(IsLit() ? DBDUI::Gold : (bDim ? DBDUI::InkDim : DBDUI::Ink)); })
				.ShadowOffset(FVector2D(1.0f, 1.0f))
				.ShadowColorAndOpacity(FLinearColor(0.0f, 0.0f, 0.0f, 0.85f))
			]
		]
	];
}

bool SDBDMenuButton::IsLit() const
{
	return Button.IsValid() && (Button->IsHovered() || Button->HasKeyboardFocus());
}

UWorld* DBDUI::GameWorld()
{
	if (GWorld && GWorld->IsGameWorld()) return GWorld;
	if (GEngine)
	{
		for (const FWorldContext& Context : GEngine->GetWorldContexts())
		{
			UWorld* World = Context.World();
			if (World && World->IsGameWorld()) return World;
		}
	}
	return nullptr;
}
