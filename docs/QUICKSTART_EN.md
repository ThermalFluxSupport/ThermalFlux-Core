[English](QUICKSTART_EN.md) | [简体中文](QUICKSTART_CN.md)

# ThermalFlux Core v2.9.0 — Quick Start

Real-time VIS/SWIR/MWIR/LWIR infrared visualization for Unreal Engine 5.6–5.9 (Win64, DX12 SM6, NVIDIA RTX).

For detailed configuration, Material Graph setup, Blueprint nodes, and C++ examples, see [`USER_GUIDE_EN.md`](USER_GUIDE_EN.md).

## Setup

1. Copy the purchased `ThermalFlux/` plugin folder into `<YourProject>/Plugins/ThermalFlux/`.
2. Launch your project, enable **ThermalFlux Core** under **Edit -> Plugins**, and restart the editor.
3. Open **Tools -> ThermalFlux Studio**, click **Run Scene Audit**, and click **Fix r.CustomDepth=3** if prompted.
4. Click **Spawn Demo Sandbox** to place a 350 K 4-panel reference rack (`Blackbody`, `Asphalt`, `Painted Metal`, `Aluminum`) and a `WhiteHot` LWIR camera locked to `5–85 °C`.
5. Assign presets from `/ThermalFlux/Materials/DA_Mat_*` (18 materials) and `/ThermalFlux/Atmosphere/DA_Atm_*` (5 atmospheres backed by 3 `.tflut` archives covering up to 5 km).

## Editor Localization

- Native UE5 localization (`Content/Localization/ThermalFlux`) is bundled for **English (`en`)** and **Simplified Chinese (`zh-Hans`)**.
- **ThermalFlux Studio** automatically follows your Unreal Editor language setting (**Editor Preferences -> Region & Language**).

## Sample Project

Open `sample/ThermalFluxCoreSample/ThermalFluxCoreSample.uproject` (or download `ThermalFlux_Core_v2.9.0_SampleProject.zip` from [Releases](https://github.com/ThermalFluxSupport/ThermalFlux-Core/releases)) after placing `ThermalFlux/` into its `Plugins/ThermalFlux/` folder, then open `/Game/Maps/L_ThermalFluxDemo`.

## Modules

- `ThermalFluxCore` — components, data assets, climatology/diurnal tables, and native physics bridge.
- `ThermalFluxRendering` — DX12 compute shaders, 5 display palettes (`WhiteHot` default, `Ironbow`, `BlackHot`, `Rainbow`, `Arctic`), PSF/Airy, NETD, FPN, Display AGC, DDE, and single-point `ApparentTempK` readout.
- `ThermalFluxEditor` — **Tools -> ThermalFlux Studio** (diagnostics, sandbox spawner, material auto-mapping, climate controls).

## Notes

- Public Blueprint surface: 16 Blueprint-callable functions.
- Material priority: `UMaterialExpressionThermalOutput` (per-pixel Material Graph) > `UThermalPhysicalMaterial` / `AutoMapSceneMaterials` > automatic GBuffer classification.
- Edition scope and licensing terms are detailed in [`../NOTICE_AND_COMPLIANCE.txt`](../NOTICE_AND_COMPLIANCE.txt) and [`../THIRD_PARTY_NOTICES.txt`](../THIRD_PARTY_NOTICES.txt).
