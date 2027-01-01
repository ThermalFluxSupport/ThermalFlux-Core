using UnrealBuildTool;
using System.Collections.Generic;

public class ThermalFluxCoreSampleEditorTarget : TargetRules
{
	public ThermalFluxCoreSampleEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("ThermalFluxCoreSample");
	}
}
