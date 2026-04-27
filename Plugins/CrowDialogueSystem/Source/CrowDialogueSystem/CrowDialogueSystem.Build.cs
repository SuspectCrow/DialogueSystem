// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class CrowDialogueSystem : ModuleRules
{
	public CrowDialogueSystem(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = ModuleRules.PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(
			new string[]
			{
				"Core",
				"UMG",
				"GameplayTags", 
			}
		);

		PrivateDependencyModuleNames.AddRange(
			new string[]
			{
				"CoreUObject",
				"Engine",
				"Slate",
				"SlateCore",
			}
		);
        
		if (Target.bBuildEditor)
		{
			PublicDependencyModuleNames.AddRange(new string[] { "UMGEditor" });
		}
	}
}
