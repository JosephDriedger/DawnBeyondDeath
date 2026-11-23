#include "Game/DBDSettingsWidget.h"
#include "Game/DBDAudio.h"

#include "Game/DBDGameUserSettings.h"
#include "Game/DBDUIStyle.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Styling/CoreStyle.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Text/STextBlock.h"

#define LOCTEXT_NAMESPACE "DBDSettings"

namespace
{
	const FLinearColor SettingsLabelColor = DBDUI::InkDim;
	const FLinearColor SettingsValueColor = DBDUI::Ink;

	void ApplySettingsNow(UDBDGameUserSettings* S)
	{
		S->ApplySettings(false);    // applies resolution + everything else, then saves
	}

	const TCHAR* SettingsQualityName(int32 Level)
	{
		static const TCHAR* Names[] = {TEXT("Low"), TEXT("Medium"), TEXT("High"), TEXT("Epic"), TEXT("Cinematic")};
		return (Level >= 0 && Level < UE_ARRAY_COUNT(Names)) ? Names[Level] : TEXT("Custom");
	}

	const EWindowMode::Type SettingsWindowModes[] = {EWindowMode::Fullscreen, EWindowMode::WindowedFullscreen, EWindowMode::Windowed};

	const TCHAR* SettingsWindowModeName(EWindowMode::Type Mode)
	{
		switch (Mode)
		{
		case EWindowMode::Fullscreen: return TEXT("Fullscreen");
		case EWindowMode::WindowedFullscreen: return TEXT("Borderless");
		default: return TEXT("Windowed");
		}
	}

	TArray<FIntPoint> SettingsResolutions()
	{
		TArray<FIntPoint> Out;
		UKismetSystemLibrary::GetSupportedFullscreenResolutions(Out);
		return Out;
	}
}

void SDBDSettingsWidget::Construct(const FArguments& InArgs)
{
	OnBack = InArgs._OnBack;

	TSharedRef<SVerticalBox> Rows = SNew(SVerticalBox);
	auto AddRow = [&Rows](TSharedRef<SWidget> Row)
	{
		Rows->AddSlot().AutoHeight().Padding(FMargin(0.0f, 4.0f))[Row];
	};

	AddRow(MakeRow(LOCTEXT("Quality", "Graphics Quality"),
		[]() { const UDBDGameUserSettings* S = UDBDGameUserSettings::Get(); return FText::FromString(S ? SettingsQualityName(S->GetOverallScalabilityLevel()) : TEXT("-")); },
		[](int32 Dir)
		{
			if (UDBDGameUserSettings* S = UDBDGameUserSettings::Get())
			{
				const int32 Current = S->GetOverallScalabilityLevel();
				S->SetOverallScalabilityLevel(FMath::Clamp((Current < 0 ? 3 : Current) + Dir, 0, 4));
				ApplySettingsNow(S);
			}
		}));

	AddRow(MakeRow(LOCTEXT("Display", "Display Mode"),
		[]() { const UDBDGameUserSettings* S = UDBDGameUserSettings::Get(); return FText::FromString(S ? SettingsWindowModeName(S->GetFullscreenMode()) : TEXT("-")); },
		[](int32 Dir)
		{
			if (UDBDGameUserSettings* S = UDBDGameUserSettings::Get())
			{
				int32 Index = 0;
				for (int32 i = 0; i < UE_ARRAY_COUNT(SettingsWindowModes); ++i)
				{
					if (SettingsWindowModes[i] == S->GetFullscreenMode()) { Index = i; }
				}
				Index = FMath::Clamp(Index + Dir, 0, int32(UE_ARRAY_COUNT(SettingsWindowModes)) - 1);
				S->SetFullscreenMode(SettingsWindowModes[Index]);
				ApplySettingsNow(S);
			}
		}));

	AddRow(MakeRow(LOCTEXT("Resolution", "Resolution"),
		[]()
		{
			const UDBDGameUserSettings* S = UDBDGameUserSettings::Get();
			if (!S) return FText::FromString(TEXT("-"));
			const FIntPoint R = S->GetScreenResolution();
			return FText::FromString(FString::Printf(TEXT("%d x %d"), R.X, R.Y));
		},
		[](int32 Dir)
		{
			UDBDGameUserSettings* S = UDBDGameUserSettings::Get();
			const TArray<FIntPoint> All = SettingsResolutions();
			if (!S || All.Num() == 0) return;
			// The current resolution may not be in the list (a windowed size) - start from the closest.
			const FIntPoint Current = S->GetScreenResolution();
			int32 Index = 0;
			int64 Best = TNumericLimits<int64>::Max();
			for (int32 i = 0; i < All.Num(); ++i)
			{
				const int64 D = FMath::Abs(int64(All[i].X) * All[i].Y - int64(Current.X) * Current.Y);
				if (D < Best) { Best = D; Index = i; }
			}
			S->SetScreenResolution(All[FMath::Clamp(Index + Dir, 0, All.Num() - 1)]);
			ApplySettingsNow(S);
		}));

	AddRow(MakeRow(LOCTEXT("VSync", "VSync"),
		[]() { const UDBDGameUserSettings* S = UDBDGameUserSettings::Get(); return FText::FromString(S && S->IsVSyncEnabled() ? TEXT("On") : TEXT("Off")); },
		[](int32)
		{
			if (UDBDGameUserSettings* S = UDBDGameUserSettings::Get())
			{
				S->SetVSyncEnabled(!S->IsVSyncEnabled());
				ApplySettingsNow(S);
			}
		}));

	AddRow(MakeRow(LOCTEXT("Sensitivity", "Look Sensitivity"),
		[]() { const UDBDGameUserSettings* S = UDBDGameUserSettings::Get(); return FText::FromString(FString::Printf(TEXT("%.2f"), S ? S->LookSensitivity : 1.0f)); },
		[](int32 Dir)
		{
			if (UDBDGameUserSettings* S = UDBDGameUserSettings::Get())
			{
				S->LookSensitivity = FMath::Clamp(S->LookSensitivity + 0.25f * Dir, 0.25f, 3.0f);
				S->SaveSettings();
			}
		}));

	AddRow(MakeRow(LOCTEXT("Volume", "Master Volume"),
		[]() { const UDBDGameUserSettings* S = UDBDGameUserSettings::Get(); return FText::FromString(FString::Printf(TEXT("%d %%"), FMath::RoundToInt((S ? S->MasterVolume : 1.0f) * 100.0f))); },
		[](int32 Dir)
		{
			if (UDBDGameUserSettings* S = UDBDGameUserSettings::Get())
			{
				S->MasterVolume = FMath::Clamp(S->MasterVolume + 0.1f * Dir, 0.0f, 1.0f);
				S->SaveSettings();
				DBDAudio::PlayUi(TEXT("Ui_Hover"));
			}
		}));

	AddRow(MakeRow(LOCTEXT("Invert", "Invert Look"),
		[]() { const UDBDGameUserSettings* S = UDBDGameUserSettings::Get(); return FText::FromString(S && S->bInvertLook ? TEXT("On") : TEXT("Off")); },
		[](int32)
		{
			if (UDBDGameUserSettings* S = UDBDGameUserSettings::Get())
			{
				S->bInvertLook = !S->bInvertLook;
				S->SaveSettings();
			}
		}));

	AddRow(MakeRow(LOCTEXT("Objectives", "Objectives"),
		[]()
		{
			const UDBDGameUserSettings* S = UDBDGameUserSettings::Get();
			switch (S ? S->ObjectiveGuide : 0)
			{
			case 1: return LOCTEXT("ObjectivesText", "Text Only");
			case 2: return LOCTEXT("ObjectivesOff", "Hidden");
			default: return LOCTEXT("ObjectivesOn", "Text and Marker");
			}
		},
		[](int32 Dir)
		{
			if (UDBDGameUserSettings* S = UDBDGameUserSettings::Get())
			{
				S->ObjectiveGuide = (FMath::Clamp(S->ObjectiveGuide, 0, 2) + (Dir < 0 ? 2 : 1)) % 3;
				S->SaveSettings();
			}
		}));

	ChildSlot
	[
		DBDUI::Panel(
			SNew(SVerticalBox)
			+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 0.0f, 0.0f, 10.0f))[DBDUI::Heading(LOCTEXT("Title", "Settings"))]
			+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 0.0f, 0.0f, 20.0f))[DBDUI::Rule()]
			+ SVerticalBox::Slot().AutoHeight()[Rows]
			+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 28.0f, 0.0f, 0.0f))
			[
				SNew(SDBDMenuButton).Label(LOCTEXT("Back", "Back")).Size(18)
				.OnClicked(FDBDMenuClicked::CreateLambda([this]() { OnBack.ExecuteIfBound(); }))
			])
	];
}

TSharedRef<SWidget> SDBDSettingsWidget::MakeRow(const FText& Label, TFunction<FText()> GetValue, TFunction<void(int32)> Step)
{
	auto Arrow = [Step](const TCHAR* Glyph, int32 Dir) -> TSharedRef<SWidget>
	{
		// The highlight asks the button whether it is hovered; the button is only known once made, hence the holder.
		const TSharedRef<TWeakPtr<SButton>> Self = MakeShared<TWeakPtr<SButton>>();
		TSharedPtr<SButton> Button;
		SAssignNew(Button, SButton)
			.ButtonStyle(FCoreStyle::Get(), "NoBorder")
			.ContentPadding(FMargin(10.0f, 2.0f))
			.OnClicked_Lambda([Step, Dir]() { DBDAudio::PlayUi(TEXT("Ui_Click")); Step(Dir); return FReply::Handled(); })
			[
				SNew(STextBlock)
				.Text(FText::FromString(Glyph))
				.Font(DBDUI::Font("Bold", 19))
				.ColorAndOpacity_Lambda([Self]()
				{
					const TSharedPtr<SButton> B = Self->Pin();
					return FSlateColor(B.IsValid() && (B->IsHovered() || B->HasKeyboardFocus()) ? DBDUI::Gold : DBDUI::InkDim);
				})
			];
		*Self = Button;
		return Button.ToSharedRef();
	};

	return SNew(SHorizontalBox)
		+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)
		[
			SNew(SBox).WidthOverride(240.0f)
			[
				SNew(STextBlock)
				.Text(Label)
				.Font(DBDUI::Font("Regular", 19))
				.ColorAndOpacity(SettingsLabelColor)
			]
		]
		+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)[Arrow(TEXT("<"), -1)]
		+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)
		[
			SNew(SBox).WidthOverride(200.0f).HAlign(HAlign_Center)
			[
				SNew(STextBlock)
				.Text(TAttribute<FText>::CreateLambda(GetValue))
				.Font(DBDUI::Font("Regular", 19))
				.ColorAndOpacity(SettingsValueColor)
			]
		]
		+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)[Arrow(TEXT(">"), 1)];
}

#undef LOCTEXT_NAMESPACE
