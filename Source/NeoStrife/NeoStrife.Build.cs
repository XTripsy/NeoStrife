// Copyright Epic Games, Inc. All Rights Reserved.

using System.IO;
using UnrealBuildTool;

public class NeoStrife : ModuleRules
{
	public NeoStrife(ReadOnlyTargetRules Target) : base(Target)
	{
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(new string[] {
            "Core",
            "CoreUObject",
            "Engine",
            "InputCore",
            "EnhancedInput", 
            "UMG",
            "Slate", 
            "SlateCore",
            "CableComponent",
            "DBTween",
            "Paper2D",
            "Niagara"
        });

        PublicIncludePaths.AddRange(new string[] { 
            Path.Combine(ModuleDirectory, "../../Plugins/DBTween/Source/DBTween/Public")
        });

        CppStandard = CppStandardVersion.Cpp20;

    }
}
