using UnrealBuildTool;

public class UEArchitecture : ModuleRules
{
	public UEArchitecture(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput",
			"Niagara", "UMG", "Slate", "SlateCore"
		});
	}
}
