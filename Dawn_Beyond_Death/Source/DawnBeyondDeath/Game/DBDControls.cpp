#include "Game/DBDControls.h"

#include "Game/DBDGameInstance.h"
#include "Game/DBDUIStyle.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Text/STextBlock.h"

#define LOCTEXT_NAMESPACE "DBDControls"

namespace
{
	constexpr const TCHAR* ControlsMappingPath = TEXT("/Game/Input/IMC_Default.IMC_Default");

	/** One line of the Controls screen: which action, what it is called, what it does, and the ability it needs. */
	struct FControlRow
	{
		const TCHAR* Action;
		FText Name;
		FText What;
		EDBDAbility Needs = EDBDAbility::None;
	};
	struct FControlGroup
	{
		FText Title;
		TArray<FControlRow> Rows;
	};

	TArray<FControlGroup> ControlGroups()
	{
		return {
			{LOCTEXT("Moving", "Moving"), {
				{TEXT("IA_Move"), LOCTEXT("Move", "Walk"), FText()},
				{TEXT("IA_Look"), LOCTEXT("Look", "Look Around"), FText()},
				{TEXT("IA_Sprint"), LOCTEXT("Sprint", "Run"), LOCTEXT("SprintWhat", "Hold, while his Light is strong")},
				{TEXT("IA_Jump"), LOCTEXT("Jump", "Jump"), FText()},
			}},
			{LOCTEXT("Light", "Light"), {
				{TEXT("IA_Pulse"), LOCTEXT("Pulse", "Pulse"), LOCTEXT("PulseWhat", "A burst of light around Auren"), EDBDAbility::Pulse},
				{TEXT("IA_Beam"), LOCTEXT("Beam", "Beam"), LOCTEXT("BeamWhat", "Hold. Held on a Corrupt to the end, it purifies"), EDBDAbility::Beam},
				{TEXT("IA_LightStep"), LOCTEXT("LightStep", "Light Step"), LOCTEXT("LightStepWhat", "A dash through harm"), EDBDAbility::LightStep},
				{TEXT("IA_Sanctum"), LOCTEXT("Sanctum", "Sanctum"), LOCTEXT("SanctumWhat", "Holy ground for a while: Light returns"), EDBDAbility::Sanctum},
			}},
			{LOCTEXT("World", "The World"), {
				{TEXT("IA_Interact"), LOCTEXT("Interact", "Interact"), LOCTEXT("InteractWhat", "Take, touch, kneel at a shrine")},
			}},
			{LOCTEXT("Menus", "Menus"), {
				{TEXT("IA_Pause"), LOCTEXT("Pause", "Pause"), LOCTEXT("PauseWhat", "Rest, controls, settings")},
			}},
		};
	}

	/** Short, readable names for the keys this game uses; anything else uses the engine's own name. */
	FString ControlsKeyName(const FKey& Key)
	{
		static const TMap<FName, const TCHAR*> Short = {
			{TEXT("LeftMouseButton"), TEXT("Left Mouse")}, {TEXT("RightMouseButton"), TEXT("Right Mouse")}, {TEXT("Mouse2D"), TEXT("Mouse")},
			{TEXT("SpaceBar"), TEXT("Space")}, {TEXT("LeftShift"), TEXT("Shift")}, {TEXT("Escape"), TEXT("Esc")},
			{TEXT("Gamepad_Left2D"), TEXT("Left Stick")}, {TEXT("Gamepad_Right2D"), TEXT("Right Stick")},
			{TEXT("Gamepad_FaceButton_Bottom"), TEXT("A")}, {TEXT("Gamepad_FaceButton_Right"), TEXT("B")},
			{TEXT("Gamepad_FaceButton_Left"), TEXT("X")}, {TEXT("Gamepad_FaceButton_Top"), TEXT("Y")},
			{TEXT("Gamepad_RightShoulder"), TEXT("RB")}, {TEXT("Gamepad_LeftShoulder"), TEXT("LB")},
			{TEXT("Gamepad_RightTrigger"), TEXT("RT")}, {TEXT("Gamepad_LeftTrigger"), TEXT("LT")},
			{TEXT("Gamepad_LeftThumbstick"), TEXT("Left Stick (Press)")}, {TEXT("Gamepad_RightThumbstick"), TEXT("Right Stick (Press)")},
			{TEXT("Gamepad_Special_Right"), TEXT("Menu")}, {TEXT("Gamepad_Special_Left"), TEXT("View")},
		};
		if (const TCHAR* const* S = Short.Find(Key.GetFName())) return *S;
		return Key.GetDisplayName(false).ToString();
	}
}

FText DBDControls::KeysFor(FName ActionName, bool bGamepad)
{
	const UInputMappingContext* Context = LoadObject<UInputMappingContext>(nullptr, ControlsMappingPath);
	if (!Context) return FText::GetEmpty();

	TArray<FName> Keys;
	for (const FEnhancedActionKeyMapping& M : Context->GetMappings())
	{
		if (M.Action && M.Action->GetFName() == ActionName && M.Key.IsGamepadKey() == bGamepad) Keys.AddUnique(M.Key.GetFName());
	}

	// The movement keys read better as sets than one by one.
	TArray<FString> Parts;
	auto TakeSet = [&Keys, &Parts](std::initializer_list<const TCHAR*> Set, const TCHAR* Name)
	{
		for (const TCHAR* K : Set) if (!Keys.Contains(FName(K))) return;
		for (const TCHAR* K : Set) Keys.Remove(FName(K));
		Parts.Add(Name);
	};
	TakeSet({TEXT("W"), TEXT("A"), TEXT("S"), TEXT("D")}, TEXT("W A S D"));
	TakeSet({TEXT("Up"), TEXT("Down"), TEXT("Left"), TEXT("Right")}, TEXT("Arrow Keys"));
	for (const FName& K : Keys) Parts.Add(ControlsKeyName(FKey(K)));
	return FText::FromString(FString::Join(Parts, TEXT("  /  ")));
}

FName DBDControls::ActionFor(EDBDAbility Ability)
{
	switch (Ability)
	{
	case EDBDAbility::Pulse: return TEXT("IA_Pulse");
	case EDBDAbility::Beam: return TEXT("IA_Beam");
	case EDBDAbility::LightStep: return TEXT("IA_LightStep");
	case EDBDAbility::Sanctum: return TEXT("IA_Sanctum");
	default: return NAME_None;
	}
}

FText DBDControls::WhatFor(EDBDAbility Ability)
{
	for (const FControlGroup& Group : ControlGroups())
	{
		for (const FControlRow& Row : Group.Rows)
		{
			if (Row.Needs == Ability && Ability != EDBDAbility::None) return Row.What;
		}
	}
	// Pulse is had from the start, so its row needs nothing: find it by its action
	const FName Action = ActionFor(Ability);
	for (const FControlGroup& Group : ControlGroups())
	{
		for (const FControlRow& Row : Group.Rows)
		{
			if (!Action.IsNone() && Action == FName(Row.Action)) return Row.What;
		}
	}
	return FText::GetEmpty();
}

void SDBDControlsWidget::Construct(const FArguments& InArgs)
{
	const FDBDControlsBack OnBack = InArgs._OnBack;
	const TWeakObjectPtr<UDBDGameInstance> WeakGI = InArgs._GameInstance;
	const bool bInGame = InArgs._bInGame;

	constexpr float NameWidth = 430.0f, KeyWidth = 300.0f, PadWidth = 230.0f;
	TSharedRef<SVerticalBox> Table = SNew(SVerticalBox);

	// column titles
	Table->AddSlot().AutoHeight().Padding(FMargin(0.0f, 0.0f, 0.0f, 6.0f))
	[
		SNew(SHorizontalBox)
		+ SHorizontalBox::Slot().AutoWidth()[SNew(SBox).WidthOverride(NameWidth)]
		+ SHorizontalBox::Slot().AutoWidth()[SNew(SBox).WidthOverride(KeyWidth)[SNew(STextBlock).Text(LOCTEXT("KeyboardMouse", "KEYBOARD & MOUSE")).Font(DBDUI::Font("Regular", 12, 200)).ColorAndOpacity(DBDUI::InkFaint)]]
		+ SHorizontalBox::Slot().AutoWidth()[SNew(SBox).WidthOverride(PadWidth)[SNew(STextBlock).Text(LOCTEXT("Gamepad", "GAMEPAD")).Font(DBDUI::Font("Regular", 12, 200)).ColorAndOpacity(DBDUI::InkFaint)]]
	];

	for (const FControlGroup& Group : ControlGroups())
	{
		Table->AddSlot().AutoHeight().Padding(FMargin(0.0f, 16.0f, 0.0f, 6.0f))
		[
			SNew(STextBlock).Text(Group.Title.ToUpper()).Font(DBDUI::Font("Bold", 13, 260)).ColorAndOpacity(DBDUI::Gold)
		];
		for (const FControlRow& Row : Group.Rows)
		{
			// In play, what Auren has not been given yet is listed but not explained: "not yet found". Asked each time it is
			// drawn, so the pause menu (built once) stays right as abilities are given.
			const EDBDAbility Needs = Row.Needs;
			auto Locked = [WeakGI, Needs, bInGame]()
			{
				const UDBDGameInstance* GI = WeakGI.Get();
				return bInGame && Needs != EDBDAbility::None && GI && !GI->HasAbility(Needs);
			};
			const FText Keyboard = DBDControls::KeysFor(Row.Action, false);
			const FText Pad = DBDControls::KeysFor(Row.Action, true);
			const FText NotYet = LOCTEXT("NotYet", "Not yet found");

			Table->AddSlot().AutoHeight().Padding(FMargin(0.0f, 4.0f))
			[
				SNew(SHorizontalBox)
				+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)
				[
					SNew(SBox).WidthOverride(NameWidth)
					[
						SNew(SVerticalBox)
						+ SVerticalBox::Slot().AutoHeight()
						[
							SNew(STextBlock).Text(Row.Name).Font(DBDUI::Font("Regular", 19))
							.ColorAndOpacity_Lambda([Locked]() { return FSlateColor(Locked() ? DBDUI::InkFaint : DBDUI::Ink); })
						]
						+ SVerticalBox::Slot().AutoHeight()
						[
							SNew(STextBlock).Text(Row.What).Font(DBDUI::Font("Light", 13)).ColorAndOpacity(DBDUI::InkFaint)
							.Visibility_Lambda([Locked, bHasWhat = !Row.What.IsEmpty()]() { return bHasWhat && !Locked() ? EVisibility::Visible : EVisibility::Collapsed; })
						]
					]
				]
				+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)
				[
					SNew(SBox).WidthOverride(KeyWidth)
					[
						SNew(STextBlock).Font(DBDUI::Font("Regular", 17))
						.Text_Lambda([Locked, Keyboard, NotYet]() { return Locked() ? NotYet : Keyboard; })
						.ColorAndOpacity_Lambda([Locked]() { return FSlateColor(Locked() ? DBDUI::InkFaint : DBDUI::InkDim); })
					]
				]
				+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)
				[
					SNew(SBox).WidthOverride(PadWidth)
					[
						SNew(STextBlock).Font(DBDUI::Font("Regular", 17)).ColorAndOpacity(DBDUI::InkDim)
						.Text_Lambda([Locked, Pad]() { return Locked() ? FText::GetEmpty() : Pad; })
					]
				]
			];
		}
	}

	ChildSlot
	[
		DBDUI::Panel(
			SNew(SVerticalBox)
			+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 0.0f, 0.0f, 10.0f))[DBDUI::Heading(LOCTEXT("Title", "Controls"))]
			+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 0.0f, 0.0f, 8.0f))[DBDUI::Rule()]
			+ SVerticalBox::Slot().AutoHeight()[Table]
			+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 28.0f, 0.0f, 0.0f))
			[
				SNew(SDBDMenuButton).Label(LOCTEXT("Back", "Back")).Size(18)
				.OnClicked(FDBDMenuClicked::CreateLambda([OnBack]() { OnBack.ExecuteIfBound(); }))
			])
	];
}

#undef LOCTEXT_NAMESPACE
