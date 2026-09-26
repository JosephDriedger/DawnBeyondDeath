using UnrealBuildTool;
using System.IO;

public class DawnBeyondDeath : ModuleRules
{
	public DawnBeyondDeath(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		// Add subdirectories so #include "Components/Foo.h" etc. resolve correctly
		PublicIncludePaths.AddRange(new string[]
		{
			ModuleDirectory,
			Path.Combine(ModuleDirectory, "Abilities"),
			Path.Combine(ModuleDirectory, "Anim"),
			Path.Combine(ModuleDirectory, "World"),
			Path.Combine(ModuleDirectory, "Actors"),
			Path.Combine(ModuleDirectory, "Components"),
			Path.Combine(ModuleDirectory, "Characters"),
			Path.Combine(ModuleDirectory, "Game"),
		});

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"GameplayTags",
			"GameplayAbilities",
			"GameplayTasks",
			"AIModule",
			"NavigationSystem",
			"Niagara",
			"ProceduralMeshComponent",
		});

		PrivateDependencyModuleNames.AddRange(new string[]
		{
			"Slate",
			"SlateCore",
		});
	}
}
