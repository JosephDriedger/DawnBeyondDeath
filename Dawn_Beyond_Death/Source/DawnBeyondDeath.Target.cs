using UnrealBuildTool;
using System.Collections.Generic;

public class DawnBeyondDeathTarget : TargetRules
{
	public DawnBeyondDeathTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V7;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;

		ExtraModuleNames.Add("DawnBeyondDeath");
	}
}
