# ThermalFluxCoreSample (UE 5.9)

Editable Blueprint + C++ sample project for ThermalFlux Core v2.9.0.

Note: This archive does not bundle the ThermalFlux plugin itself. Copy your licensed `ThermalFlux/` folder into `ThermalFluxCoreSample/Plugins/ThermalFlux/` before opening or compiling the project.

## Included Assets
- `Content/Maps/L_ThermalFluxDemo.umap` - Editable startup level with lighting, textured asphalt/concrete/water ground, 350 K 4-panel Kirchhoff reference rack (`Blackbody`, `Asphalt`, `PaintedMetal`, `Aluminum`), L3 Material Graph panel, heatable cylinder target, long-range 180 / 520 / 1120 m towers, main `ThermalViewCamera`, and offscreen `ThermalCapture_MWIR` capture actor.
- `Content/Materials/M_SampleThermalL3.uasset` - Material Graph example using `UMaterialExpressionThermalOutput` (302 K to 355 K gradient, neutral dark slate BaseColor).
- `Content/Materials/PM_SampleAsphalt.uasset` - `UThermalPhysicalMaterial` example bound to `DA_Mat_Asphalt`.
- `Content/Presets/DA_Sample_LWIR_WhiteHot.uasset` and `DA_Sample_MWIR_WhiteHot.uasset` - Sensor presets locked to `WhiteHot`, `ManualWindow 0-62 degC`.
- `Content/RenderTargets/RT_Sample_MWIR.uasset` - `1280x720` `PF_FloatRGBA` offscreen render target.
- `Content/Blueprints/BP_SampleThermalController.uasset` - Blueprint subclass of `AThermalFluxSampleController`.

## Quick Start
1. Copy `ThermalFlux/` into `ThermalFluxCoreSample/Plugins/ThermalFlux/`.
2. Right-click `ThermalFluxCoreSample.uproject` -> **Generate Visual Studio project files** and build `ThermalFluxCoreSampleEditor (Win64 Development)`.
3. Open the project in UE 5.9 (Win64, DX12 SM6). `L_ThermalFluxDemo.umap` opens automatically.
4. Press **Play (PIE)** and use the hotkeys below.

## PIE Hotkeys
- `1 / 2 / 3 / 4` - Switch VIS / SWIR / MWIR / LWIR
- `P` - Cycle palette (`WhiteHot`, `Ironbow`, `BlackHot`, `Rainbow`, `Arctic`)
- `M` - Toggle fixed `0-62 degC` window vs. `AutoPercentile`
- `G` - Cycle the 5 bundled atmosphere presets
- `T` - Advance solar hour by `+3h`
- `H / J` - Heat / cool `DynamicTarget_Heatable` by `+/-20 K`
- `R` - Request center-pixel `ApparentTempK` readout
