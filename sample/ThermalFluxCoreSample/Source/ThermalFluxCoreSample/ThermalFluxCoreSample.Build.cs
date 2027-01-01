using UnrealBuildTool;

public class ThermalFluxCoreSample : ModuleRules
{
	public ThermalFluxCoreSample(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"ThermalFluxCore",
			"ThermalFluxRendering"
		});
	}
}
