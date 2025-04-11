// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class Quackpocalypse : ModuleRules
{
	public Quackpocalypse(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput", "Paper2D", "UMG", "NavigationSystem", "GameplayTasks", "FMODStudio" });
	}
}
