[English](USER_GUIDE_EN.md) | [简体中文](USER_GUIDE_CN.md)

# ThermalFlux Core v2.9.0 — User Guide

ThermalFlux Core renders VIS (0.38–0.78 µm), SWIR (1.0–1.7 µm), MWIR (3.0–5.0 µm), and LWIR (8.0–14.0 µm) views in Unreal Engine 5.6–5.9 on Win64 DX12 (SM6) with NVIDIA RTX GPUs.

The Editor UI (**ThermalFlux Studio**) ships with native Unreal Engine localization for English (`en`) and Simplified Chinese (`zh-Hans`) under `Content/Localization/ThermalFlux`, switching automatically with your Editor language setting.

---

## 1. Install and Verify

1. Place the `ThermalFlux/` folder under `<YourProject>/Plugins/ThermalFlux/`.
2. Launch the project, open **Edit -> Plugins**, enable **ThermalFlux Core**, and restart.
3. In `Config/DefaultEngine.ini` under `[/Script/Engine.RendererSettings]`, set `r.CustomDepth=3` (Enabled with Stencil), or use **Fix r.CustomDepth=3** in **Tools -> ThermalFlux Studio**.
4. Open **Tools -> ThermalFlux Studio** and click **Run Scene Audit** to check stencil settings, camera render targets (`PF_FloatRGBA`), and Nanite actors.

---

## 2. Configure a Thermal Camera and Compare MWIR vs. LWIR

`WhiteHot` grayscale is the default palette; `Ironbow`, `BlackHot`, `Rainbow`, and `Arctic` are optional display palettes.

When comparing bands (SWIR / MWIR / LWIR) or atmospheres, disable auto-contrast and lock both cameras to the same temperature window:

- Set `SensorPreset->DisplayAgcMode = EThermalAgcMode::ManualWindow`
- Set `DisplayMinTempC = 0.0f` and `DisplayMaxTempC = 62.0f` (recommended for Day/Night MWIR vs. LWIR comparison)
- Typical physical response in the same sunlit vs. night scene:
  - **SWIR (1.0–1.7 µm)**: driven by solar reflectance during the day (bare aluminum bright, blackbody dark); dark at night with zero sunlight.
  - **MWIR (3.0–5.0 µm)**: combines thermal emission and solar reflection during the day (sunlit bare aluminum reflects mid-gray); at night solar reflection disappears and bare aluminum turns dark while hot targets stay bright.
  - **LWIR (8.0–14.0 µm)**: dominated by thermal emission day and night; bare aluminum stays dark reflecting the cold sky while ambient roads, trees, and structures remain legible at night.

For atmospheric range testing, assign any preset under `/ThermalFlux/Atmosphere/DA_Atm_*` (`Clear`, `RadiationFog`, `Rain`, `Tropical`, `SubArcticWinter`) to `UThermalWorldSubsystem::GlobalAtmosphere` or a camera's `AtmosphereOverride`. The 3 bundled `.tflut` archives (`US_Standard_1976`, `Tropical_Humid`, `SubArctic_Winter`) use a quadratic 5000 m range LUT (`5000 * u^2`).

---

## 3. Assign Thermal Materials (L1 / L2 / L3)

Materials resolve with priority **L3 > L2 > L1**:

1. **L1 — Automatic GBuffer Fallback**
   Unmapped meshes are classified from UE5 `ShadingModelID` (`TwoSidedFoliage`, `SingleLayerWater`, `Skin`, `ClearCoat`, `Subsurface`, `ThinTranslucent`, `Cloth/Hair`, `Unlit`, `DefaultLit`) into the 18 Core spectral emissivity slots, with GGX/Fresnel solar BRDF and penumbra-filtered cast shadows.
2. **L2 — Scene Material Mapping (`UThermalPhysicalMaterial` and `AutoMapSceneMaterials`)**
   Assign a `UThermalPhysicalMaterial` asset (binding a `UThermalMaterialAsset`) to a UE Material's `Phys Material` slot, or run **Auto-Map Scene Materials** from **Tools -> ThermalFlux Studio** to map materials via built-in civilian keyword rules. Shared profiles reuse stencil slots.
3. **L3 — Per-Pixel Material Graph Node (`UMaterialExpressionThermalOutput`)**
   - Open any Material in the Material Editor and add **ThermalFlux -> Thermal Output**.
   - Connect `Visual Emissive` to your normal RGB emissive output.
   - Connect `Temperature or Offset K` to a per-pixel Kelvin value (`bAbsoluteTemperature = true`) or diurnal offset (`false`), and optionally connect `Emissivity` (`0.01–1.0`).
   - Wire the node output into the Material's **Emissive Color** pin. This consumes no CustomStencil slot and leaves RGB rendering unchanged.
   - For `SceneCapture2D` workflows, call `ThermalCam->CaptureMaterialThermalData()` before `CaptureScene()`.

---

## 4. Blueprint and C++ Quick Examples

### Typical Blueprint Flow
1. Fetch **ThermalWorldSubsystem** -> set `GlobalAtmosphere` or `SolarHour`, or call `ApplyClimatologyFromGeoCoords`.
2. On your `UThermalCameraComponent` -> access `SensorPreset` -> set `BandPreset` -> call `ApplyBandPresetDefaults` -> set `PaletteMode` (`WhiteHot`) -> set `DisplayAgcMode` (`ManualWindow`) and `DisplayMinTempC`/`DisplayMaxTempC` -> call `SanitizeParameters`.
3. On an Actor with `UThermalEmitterComponent` -> call `SetCurrentTemperatureK` to heat or cool it at runtime.

### C++ Snippet
Add `"ThermalFluxCore"` and `"ThermalFluxRendering"` to `PublicDependencyModuleNames` in `YourProject.Build.cs`.

```cpp
#include "ThermalAssets.h"
#include "ThermalCameraComponent.h"
#include "ThermalEmitterComponent.h"
#include "ThermalWorldSubsystem.h"
#include "ThermalFluxRenderingModule.h"
#include "ThermalPixelProbe.h"

auto* Preset = NewObject<UThermalSensorPresetAsset>(this);
Preset->BandPreset = EThermalBandPreset::LWIR;
Preset->ApplyBandPresetDefaults();
Preset->PaletteMode = EThermalPaletteMode::WhiteHot;
Preset->DisplayAgcMode = EThermalAgcMode::ManualWindow;
Preset->DisplayMinTempC = 0.0f;
Preset->DisplayMaxTempC = 62.0f;
Preset->SanitizeParameters();

ThermalCam->SensorPreset = Preset;
ThermalCam->TargetSceneCapture = SceneCapComp;
ThermalCam->bThermalActive = true;

Emitter->MaterialAsset = LoadObject<UThermalMaterialAsset>(
    nullptr, TEXT("/ThermalFlux/Materials/DA_Mat_Blackbody.DA_Mat_Blackbody"));
Emitter->SetCurrentTemperatureK(350.0f);

if (auto* Sub = GetWorld()->GetSubsystem<UThermalWorldSubsystem>())
{
    Sub->GlobalAtmosphere = LoadObject<UThermalAtmosphereAsset>(
        nullptr, TEXT("/ThermalFlux/Atmosphere/DA_Atm_Clear.DA_Atm_Clear"));
    Sub->SiteLatitudeDeg = 39.9042;
    Sub->SiteLongitudeDeg = 116.4074;
    Sub->SolarHour = 13.5f;
    Sub->ApplyClimatologyFromGeoCoords();
}

if (auto* RenMod = FModuleManager::GetModulePtr<FThermalFluxRenderingModule>(TEXT("ThermalFluxRendering")))
{
    if (auto Probe = RenMod->GetPixelProbeManager())
    {
        Probe->RequestProbe(FVector2f(0.5f, 0.5f), false);
        const FThermalProbeResult Res = Probe->GetLatestResult();
        if (Res.bValid) { float ApparentK = Res.ApparentTempK; }
    }
}
```

---

## 5. Blueprint API Reference (16 Functions)

| Class | Function | Summary |
| --- | --- | --- |
| `UThermalMaterialAsset` | `ApplyBakedMaterialSlot(int32 SlotId)` | Load one of the 18 Core material slots |
| `UThermalMaterialAsset` | `SanitizeParameters()` | Clamp material properties to valid bounds |
| `UThermalAtmosphereAsset` | `SanitizeParameters()` | Clamp atmosphere/weather parameters |
| `UThermalSensorPresetAsset` | `ApplyBandPresetDefaults()` | Set wavelength window for `VIS/SWIR/MWIR/LWIR` |
| `UThermalSensorPresetAsset` | `ApplyGainModeDefaults()` | Set temperature range for `High/Mid/Low` gain |
| `UThermalSensorPresetAsset` | `SetFpnCalibrationGrid(W, H, Offsets)` | Load optional 2D FPN grid (up to 128x128) |
| `UThermalSensorPresetAsset` | `ClearFpnCalibrationGrid()` | Clear custom 2D FPN texture |
| `UThermalSensorPresetAsset` | `SanitizeParameters()` | Clamp optics, noise, and display AGC parameters |
| `UThermalZoneConfig` | `SanitizeParameters()` | Clamp thermal zone parameters |
| `UThermalCameraComponent` | `CaptureMaterialThermalData()` | Refresh the L3 per-pixel `MaterialDataRT` pass |
| `UThermalEmitterComponent` | `SetCurrentTemperatureK(float NewTempK)` | Update emitter temperature at runtime |
| `UThermalSurfaceMappingAsset` | `PopulateDefaultCivilianRules()` | Load built-in keyword mapping rules |
| `UThermalWorldSubsystem` | `ApplyClimatologyFromGeoCoords()` | Evaluate `GlobalClimatology.tfclim` from WGS-84 coords |
| `UThermalWorldSubsystem` | `ApplyClimatologyFromUtm(...)` | Evaluate climatology from UTM (80 S to 84 N) |
| `UThermalWorldSubsystem` | `ApplyMappingRulesToWorld()` | Apply `UThermalMaterialMappingRule` assets |
| `UThermalWorldSubsystem` | `AutoMapSceneMaterials(FString& OutSummary)` | Run L2 scene material auto-mapping |

---

## 6. Troubleshooting

- **Black image or unstyled emitters**: Check `r.CustomDepth=3`, DX12 SM6, `PF_FloatRGBA` on the capture target, and enabled `PostProcessing` / `Tonemapper` ShowFlags.
- **350 K bare aluminum appears dark in LWIR**: Expected under Kirchhoff's law (`eps + R = 1`). Bare aluminum has `eps ~ 0.012` in LWIR and reflects the cold sky, while reflecting sunlight in SWIR and MWIR.
- **MWIR and LWIR look too similar**: Switch both cameras off `AutoPercentile` to `ManualWindow` (`0–62 °C`) with `WhiteHot`.
- **Switch back to grayscale**: Choose `WhiteHot` or `BlackHot` in **Tools -> ThermalFlux Studio -> Quick Palette** or via `SensorPreset->PaletteMode`.
