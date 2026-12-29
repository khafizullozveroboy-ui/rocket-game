using UnrealBuildTool;

public class UEArchitectureTarget : TargetRules
{
	public UEArchitectureTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V7;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_8;
		ExtraModuleNames.Add("UEArchitecture");
	}
}
