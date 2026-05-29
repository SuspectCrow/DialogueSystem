using UnrealBuildTool;

public class CrowDialogueSystemEditor : ModuleRules
{
    public CrowDialogueSystemEditor(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = ModuleRules.PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(
            new string[]
            {
                "Core",
                "CoreUObject",
                "Engine"
            }
        );

        PrivateDependencyModuleNames.AddRange(
            new string[]
            {
                "BlueprintGraph",
                "UnrealEd",
                "KismetCompiler",
                "Slate",
                "SlateCore", 
                "Projects",
                "CrowDialogueSystem"
            }
        );
    }
}