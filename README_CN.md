[English](README.md) | [简体中文](README_CN.md)

# ThermalFlux Core（Unreal Engine 5）

本仓库为 **ThermalFlux Core v2.9.0** 的官方中英文文档、问题反馈入口及可编辑 Unreal Engine 5.9 示例工程。ThermalFlux Core 是一款面向 Windows 64 位 DirectX 12（SM6，NVIDIA RTX）Unreal Engine 5.6–5.9 的实时多波段红外可视化插件（`VIS` / `SWIR` / `MWIR` / `LWIR`）。

![ThermalFlux Core v2.9.0 封面](images/cover.jpg)

> **说明：** 本公开仓库仅包含文档、预览图、许可声明与可编辑示例工程，**不包含** ThermalFlux Core 插件源码、着色器、预编译动态库（`.dll` / `.lib`）或数值查找表（`.tflut`、`.tfclim`、`.tfmat`）。运行示例工程前，请先将 **ThermalFlux Core** 插件安装至 `Plugins/ThermalFlux/`。

## 核心特性

- **四波段渲染**：支持可见光 `VIS`（0.38–0.78 µm）、短波红外 `SWIR`（1.0–1.7 µm）、中波红外 `MWIR`（3.0–5.0 µm）与长波红外 `LWIR`（8.0–14.0 µm）。
- **L3 > L2 > L1 三级材质工作流**：支持逐像素材质节点（`UMaterialExpressionThermalOutput`）、物理材质映射（`UThermalPhysicalMaterial` 与一键自动映射）以及基于 GBuffer 着色模型的自动兜底分类。
- **18 种内置材质与 5 种大气预设**：内置 3 套预计算 `.tflut` 大气查找表（`US_Standard_1976`、`Tropical_Humid`、`SubArctic_Winter`），覆盖 5 km 二次分布距离。
- **5 种显示色板与传感器链路**：默认 `WhiteHot` 灰度图，可选 `Ironbow`、`BlackHot`、`Rainbow`、`Arctic`；内置 PSF/Airy 模糊、NETD、FPN、显示 AGC、DDE 及单点表观温度读数 `ApparentTempK`。
- **原生编辑器多语言支持**：**ThermalFlux Studio** 内置 UE5 原生国际化资源，支持 **英文 (`en`)** 与 **简体中文 (`zh-Hans`)**，随编辑器语言设置自动切换。
- **16 个蓝图可调用函数**：覆盖波段切换、显示温窗、地理/UTM 气候查询、材质自动映射与运行时温度控制。

## 昼夜同步四波段对照

![昼夜四波段对照](images/day_night_bands.jpg)

## L3 材质节点与 UE 5.9 示例工程

| 材质编辑器（`UMaterialExpressionThermalOutput`） | UE 5.9 编辑器（`L_ThermalFluxDemo.umap`） |
| :---: | :---: |
| ![L3 材质编辑器](images/material_editor_l3.jpg) | ![UE 5.9 编辑器示例](images/editor_demo.jpg) |

## 仓库目录

- [`docs/QUICKSTART_CN.md`](docs/QUICKSTART_CN.md) / [`docs/QUICKSTART_EN.md`](docs/QUICKSTART_EN.md) — 快速上手指南（5 分钟配置）
- [`docs/USER_GUIDE_CN.md`](docs/USER_GUIDE_CN.md) / [`docs/USER_GUIDE_EN.md`](docs/USER_GUIDE_EN.md) — 完整用户手册（相机设置、昼夜 MWIR/LWIR 对比、L1/L2/L3 材质、蓝图与 C++ 示例、API 一览、故障排查）
- [`sample/ThermalFluxCoreSample/`](sample/ThermalFluxCoreSample/) — 可编辑 UE 5.9 示例工程（`L_ThermalFluxDemo.umap`、`M_SampleThermalL3`、`PM_SampleAsphalt`、`DA_Sample_LWIR_WhiteHot`、`DA_Sample_MWIR_WhiteHot`、`RT_Sample_MWIR`、`BP_SampleThermalController`）
- [`NOTICE_AND_COMPLIANCE.txt`](NOTICE_AND_COMPLIANCE.txt) — Epic Fab Standard License 许可说明、原生运行库披露与合规信息
- [`THIRD_PARTY_NOTICES.txt`](THIRD_PARTY_NOTICES.txt) — 原生运行库说明与参考科学数据集来源
- [Releases](https://github.com/ThermalFluxSupport/ThermalFlux-Core/releases) — 下载 `ThermalFlux_Core_v2.9.0_SampleProject.zip`

## 运行环境要求

- **操作系统**：Windows 64-bit（Win64）
- **图形接口**：DirectX 12（SM6），推荐使用 NVIDIA RTX 显卡
- **引擎版本**：Unreal Engine 5.6、5.7、5.8 或 5.9（需启用 `r.CustomDepth=3`）

## 问题反馈

如在使用或配置过程中遇到问题，欢迎前往 [GitHub Issues](https://github.com/ThermalFluxSupport/ThermalFlux-Core/issues) 提交反馈，并附上：
- Unreal Engine 版本与显卡型号
- 插件版本（`v2.9.0`）
- 复现步骤或截图

## 许可说明

ThermalFlux Core 依据 **Epic Fab Standard License** 授权。适用场景说明、原生运行库披露与出口管制提示详见 [`NOTICE_AND_COMPLIANCE.txt`](NOTICE_AND_COMPLIANCE.txt) 与 [`THIRD_PARTY_NOTICES.txt`](THIRD_PARTY_NOTICES.txt)。
