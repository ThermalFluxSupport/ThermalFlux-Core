[English](QUICKSTART_EN.md) | [简体中文](QUICKSTART_CN.md)

# ThermalFlux Core v2.9.0 — 快速上手指南

面向 Unreal Engine 5.6–5.9（Win64、DX12 SM6、NVIDIA RTX）的实时 VIS/SWIR/MWIR/LWIR 多波段红外可视化插件。

完整参数说明、材质图节点、蓝图流程与 C++ 代码示例请参阅 [`USER_GUIDE_CN.md`](USER_GUIDE_CN.md)。

## 安装与配置

1. 将已获取的 `ThermalFlux/` 插件目录复制到 `<你的工程>/Plugins/ThermalFlux/`。
2. 启动工程，在 **编辑 -> 插件（Edit -> Plugins）** 中启用 **ThermalFlux Core** 并重启编辑器。
3. 打开 **工具 -> ThermalFlux Studio（Tools -> ThermalFlux Studio）**，点击 **运行场景检查（Run Scene Audit）**；如提示模板缓冲未启用，点击 **修复 r.CustomDepth=3**。
4. 点击 **生成演示沙盒（Spawn Demo Sandbox）**，自动生成 350 K 四面板基尔霍夫参考架（`Blackbody`、`Asphalt`、`Painted Metal`、`Aluminum`）和锁定 `5–85 °C` 的 `WhiteHot` LWIR 相机。
5. 可从 `/ThermalFlux/Materials/DA_Mat_*`（18 种材质）和 `/ThermalFlux/Atmosphere/DA_Atm_*`（5 种大气预设，基于 3 套 `.tflut` 文件，覆盖最远 5 km）分配预设。

## 编辑器语言（中英文国际化）

- 插件内置 UE5 原生本地化资源（`Content/Localization/ThermalFlux`），支持 **英文（`en`）** 与 **简体中文（`zh-Hans`）**。
- **ThermalFlux Studio** 面板会随 Unreal 编辑器语言设置（**编辑器偏好设置 -> 区域与语言**）自动切换。

## 运行示例工程

将 `ThermalFlux/` 插件复制到 `sample/ThermalFluxCoreSample/Plugins/ThermalFlux/`（或从 [Releases](https://github.com/ThermalFluxSupport/ThermalFlux-Core/releases) 下载 `ThermalFlux_Core_v2.9.0_SampleProject.zip` 解压）后，双击打开 `ThermalFluxCoreSample.uproject`，打开关卡 `/Game/Maps/L_ThermalFluxDemo` 即可查看。

## 模块说明

- `ThermalFluxCore` — 组件、数据资产、全球气候/昼夜温度曲线表及原生物理库桥接。
- `ThermalFluxRendering` — DX12 计算着色器、5 种显示色板（默认 `WhiteHot`，可选 `Ironbow`、`BlackHot`、`Rainbow`、`Arctic`）、PSF/Airy、NETD、FPN、显示 AGC、DDE 及单点 `ApparentTempK` 读数。
- `ThermalFluxEditor` — **ThermalFlux Studio** 面板（场景检查、演示沙盒、自动材质映射、坐标与气候控制）。

## 说明

- 对外公开 16 个蓝图可调用函数。
- 材质解析优先级：`UMaterialExpressionThermalOutput`（逐像素材质节点）> `UThermalPhysicalMaterial` / 自动映射 > GBuffer 自动兜底分类。
- 许可说明与版本边界请参见 [`../NOTICE_AND_COMPLIANCE.txt`](../NOTICE_AND_COMPLIANCE.txt) 与 [`../THIRD_PARTY_NOTICES.txt`](../THIRD_PARTY_NOTICES.txt)。
