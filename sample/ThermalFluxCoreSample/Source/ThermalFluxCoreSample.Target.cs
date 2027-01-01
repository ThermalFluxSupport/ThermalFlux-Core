using UnrealBuildTool;
using System.Collections.Generic;

public class ThermalFluxCoreSampleTarget : TargetRules
{
	public ThermalFluxCoreSampleTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("ThermalFluxCoreSample");
	}
}
