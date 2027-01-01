[English](USER_GUIDE_EN.md) | [简体中文](USER_GUIDE_CN.md)

# ThermalFlux Core v2.9.0 — 用户手册

ThermalFlux Core 可在 Windows 64 位 DirectX 12（SM6，NVIDIA RTX）Unreal Engine 5.6–5.9 中实时渲染 `VIS`（0.38–0.78 µm）、`SWIR`（1.0–1.7 µm）、`MWIR`（3.0–5.0 µm）与 `LWIR`（8.0–14.0 µm）多波段图像。

编辑器面板（**ThermalFlux Studio**）内置 UE5 原生国际化资源（`Content/Localization/ThermalFlux`），支持 **英文（`en`）** 与 **简体中文（`zh-Hans`）**，随编辑器语言设置自动切换。

---

## 1. 安装与检查

1. 将 `ThermalFlux/` 文件夹放置于 `<你的工程>/Plugins/ThermalFlux/`。
2. 启动工程，在 **Edit -> Plugins** 中启用 **ThermalFlux Core** 并重启编辑器。
3. 在 `Config/DefaultEngine.ini` 的 `[/Script/Engine.RendererSettings]` 下设置 `r.CustomDepth=3`（启用模板缓冲），或直接点击 **ThermalFlux Studio** 中的 **修复 r.CustomDepth=3**。
4. 打开 **工具 -> ThermalFlux Studio** 并点击 **运行场景检查（Run Scene Audit）**，检查模板缓冲设置、相机渲染目标格式（`PF_FloatRGBA`）与 Nanite 模型状态。

---

## 2. 配置红外相机与昼夜 MWIR/LWIR 对比

默认显示色板为 `WhiteHot`（白热灰度图）；`Ironbow`、`BlackHot`、`Rainbow` 与 `Arctic` 为可选伪彩/黑热色板。

对比不同波段（SWIR / MWIR / LWIR）或不同大气条件时，建议关闭自动对比度并将两台相机锁定到同一显示温窗：

- 设置 `SensorPreset->DisplayAgcMode = EThermalAgcMode::ManualWindow`
- 设置 `DisplayMinTempC = 0.0f` 与 `DisplayMaxTempC = 62.0f`（昼夜 MWIR 与 LWIR 对比推荐值）
- 同场景昼夜典型物理表现：
  - **SWIR（1.0–1.7 µm）**：日间主要由太阳反射主导（裸铝高亮、黑体较暗）；夜间无太阳光时整体变暗。
  - **MWIR（3.0–5.0 µm）**：日间同时包含热辐射与太阳反射（日照下的裸铝呈中灰）；夜间太阳反射消失，裸铝转为黑色，而高温目标保持明亮。
  - **LWIR（8.0–14.0 µm）**：昼夜均以热辐射为主；裸铝反射冷天空保持黑色，而环境道路、树木与建筑在夜间仍保持清晰层次。

大气透射测试可将 `/ThermalFlux/Atmosphere/DA_Atm_*` 下的预设（`Clear`、`RadiationFog`、`Rain`、`Tropical`、`SubArcticWinter`）赋值给 `UThermalWorldSubsystem::GlobalAtmosphere` 或相机的 `AtmosphereOverride`。内置 3 套 `.tflut`（`US_Standard_1976`、`Tropical_Humid`、`SubArctic_Winter`）采用 5000 m 二次分布距离表（`5000 * u^2`）。

---

## 3. 分配热学材质（L1 / L2 / L3）

材质解析遵循优先级 **L3 > L2 > L1**：

1. **L1 — 自动 GBuffer 兜底**
   未显式映射的网格将根据 UE5 `ShadingModelID`（`TwoSidedFoliage`、`SingleLayerWater`、`Skin`、`ClearCoat`、`Subsurface`、`ThinTranslucent`、`Cloth/Hair`、`Unlit`、`DefaultLit`）自动归入 18 个核心光谱发射率槽位，并结合 GGX/Fresnel 太阳 BRDF 与半影滤波阴影计算。
2. **L2 — 场景材质映射（`UThermalPhysicalMaterial` 与自动映射）**
   将 `UThermalPhysicalMaterial`（绑定 `UThermalMaterialAsset`）赋予 UE 材质的 `Phys Material` 槽，或在 **ThermalFlux Studio** 中点击 **自动映射场景材质** 按内置民用关键词规则批量映射。相同预设复用模板槽位。
3. **L3 — 逐像素材质图节点（`UMaterialExpressionThermalOutput`）**
   - 在材质编辑器中添加 **ThermalFlux -> Thermal Output** 节点。
   - 将原可见光自发光连接至 `Visual Emissive`。
   - 将逐像素开尔文温度（`bAbsoluteTemperature = true`）或昼夜温差偏移（`false`）接入 `Temperature or Offset K`，可选接入 `Emissivity`（`0.01–1.0`）。
   - 将节点输出连至材质的 **Emissive Color** 引脚。该方式不占用 CustomStencil 槽位且不影响可见光 RGB 渲染。
   - 使用 `SceneCapture2D` 时，请在 `CaptureScene()` 之前调用 `ThermalCam->CaptureMaterialThermalData()`。

---

## 4. 蓝图与 C++ 示例

### 常用蓝图流程
1. 获取 **ThermalWorldSubsystem** -> 设置 `GlobalAtmosphere` 或 `SolarHour`，或调用 `ApplyClimatologyFromGeoCoords`。
2. 在 `UThermalCameraComponent` 上读取 `SensorPreset` -> 设置 `BandPreset` -> 调用 `ApplyBandPresetDefaults` -> 设置 `PaletteMode`（`WhiteHot`）-> 设置 `DisplayAgcMode`（`ManualWindow`）及 `DisplayMinTempC`/`DisplayMaxTempC` -> 调用 `SanitizeParameters`。
3. 在挂载 `UThermalEmitterComponent` 的 Actor 上调用 `SetCurrentTemperatureK` 动态更新温度。

### C++ 代码片段
在 `YourProject.Build.cs` 的 `PublicDependencyModuleNames` 中添加 `"ThermalFluxCore"` 与 `"ThermalFluxRendering"`：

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

## 5. 蓝图 API 一览（16 个函数）

| 类名 | 函数 | 说明 |
| --- | --- | --- |
| `UThermalMaterialAsset` | `ApplyBakedMaterialSlot(int32 SlotId)` | 加载 18 个 Core 材质槽之一 |
| `UThermalMaterialAsset` | `SanitizeParameters()` | 将材质参数裁剪至合法区间 |
| `UThermalAtmosphereAsset` | `SanitizeParameters()` | 将大气/气象参数裁剪至合法区间 |
| `UThermalSensorPresetAsset` | `ApplyBandPresetDefaults()` | 设置 `VIS/SWIR/MWIR/LWIR` 默认波段范围 |
| `UThermalSensorPresetAsset` | `ApplyGainModeDefaults()` | 设置 `High/Mid/Low` 增益温度范围 |
| `UThermalSensorPresetAsset` | `SetFpnCalibrationGrid(W, H, Offsets)` | 加载可选 2D FPN 网格（最大 128×128） |
| `UThermalSensorPresetAsset` | `ClearFpnCalibrationGrid()` | 清除自定义 2D FPN 纹理 |
| `UThermalSensorPresetAsset` | `SanitizeParameters()` | 裁剪光学、噪声与显示 AGC 参数 |
| `UThermalZoneConfig` | `SanitizeParameters()` | 裁剪热区配置参数 |
| `UThermalCameraComponent` | `CaptureMaterialThermalData()` | 刷新 L3 逐像素 `MaterialDataRT` 通道 |
| `UThermalEmitterComponent` | `SetCurrentTemperatureK(float NewTempK)` | 运行时更新辐射源温度 |
| `UThermalSurfaceMappingAsset` | `PopulateDefaultCivilianRules()` | 加载内置民用材质关键词映射规则 |
| `UThermalWorldSubsystem` | `ApplyClimatologyFromGeoCoords()` | 通过 WGS-84 经纬度计算 `GlobalClimatology.tfclim` |
| `UThermalWorldSubsystem` | `ApplyClimatologyFromUtm(...)` | 通过 UTM 坐标（80S–84N）计算气候数据 |
| `UThermalWorldSubsystem` | `ApplyMappingRulesToWorld()` | 应用 `UThermalMaterialMappingRule` 映射规则 |
| `UThermalWorldSubsystem` | `AutoMapSceneMaterials(FString& OutSummary)` | 执行 L2 场景材质自动映射 |

---

## 6. 常见问题排查

- **画面全黑或发射体未生效**：检查 `r.CustomDepth=3`、DX12 SM6、相机目标格式 `PF_FloatRGBA`，以及是否启用了 `PostProcessing` / `Tonemapper` ShowFlags。
- **350 K 裸铝在 LWIR 下呈黑色**：符合基尔霍夫定律（`eps + R = 1`）。裸铝在 LWIR 波段发射率约 `0.012`，主要反射冷天空辐射；但在 SWIR 和日间 MWIR 下会明显反射阳光。
- **MWIR 与 LWIR 视觉差异不明显**：将两台相机从 `AutoPercentile` 切换为 `ManualWindow`（`0–62 °C`）并使用 `WhiteHot`。
- **切回灰度图**：在 **ThermalFlux Studio -> 快速色板** 中选择 `白热（White-Hot）` 或 `黑热（Black-Hot）`，或修改 `SensorPreset->PaletteMode`。
