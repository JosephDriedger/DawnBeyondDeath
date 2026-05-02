using UnrealBuildTool;
using System.Collections.Generic;

public class DawnBeyondDeathEditorTarget : TargetRules
{
	public DawnBeyondDeathEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V6;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;

		ExtraModuleNames.Add("DawnBeyondDeath");
	}
}
