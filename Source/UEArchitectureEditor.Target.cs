using UnrealBuildTool;

public class UEArchitectureEditorTarget : TargetRules
{
	public UEArchitectureEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V7;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_8;
		ExtraModuleNames.Add("UEArchitecture");
	}
}
