using UnrealBuildTool;

public class Unburied : ModuleRules
{
	public Unburied(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine" });
		PrivateDependencyModuleNames.AddRange(new string[] { "EnhancedInput", "InputCore", "Json", "JsonUtilities" });
	}
}
