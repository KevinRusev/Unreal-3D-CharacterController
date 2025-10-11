// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class U3DCharacterCtrl : ModuleRules
{
	public U3DCharacterCtrl(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput" });
	}
}
