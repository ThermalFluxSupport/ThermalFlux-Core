[English](README.md) | [简体中文](README_CN.md)

# ThermalFlux Core (Unreal Engine 5)

Official documentation, issue tracker, and editable Unreal Engine 5.9 sample project for **ThermalFlux Core v2.9.0** — a real-time multi-band infrared visualization plugin (`VIS` / `SWIR` / `MWIR` / `LWIR`) for Unreal Engine 5.6–5.9 on Windows 64-bit DirectX 12 (SM6, NVIDIA RTX).

![ThermalFlux Core v2.9.0 Cover](images/cover.jpg)

> **Note:** This public repository contains documentation, preview images, legal notices, and the editable sample project only. It does **not** include the ThermalFlux Core plugin binaries, source code, shaders, or precomputed lookup archives (`.tflut`, `.tfclim`, `.tfmat`). To use the sample project, install **ThermalFlux Core** into `Plugins/ThermalFlux/`.

## Highlights

- **4 Spectral Bands**: `VIS` (0.38–0.78 µm), `SWIR` (1.0–1.7 µm), `MWIR` (3.0–5.0 µm), and `LWIR` (8.0–14.0 µm).
- **L3 > L2 > L1 Material Workflow**: Per-pixel Material Graph node (`UMaterialExpressionThermalOutput`), `UThermalPhysicalMaterial` / `Auto-Map Scene Materials`, and automatic GBuffer shading-model fallback.
- **18 Built-In Materials & 5 Atmospheres**: Backed by 3 precomputed `.tflut` archives (`US_Standard_1976`, `Tropical_Humid`, `SubArctic_Winter`) with a 5 km quadratic range LUT.
- **5 Display Palettes**: `WhiteHot` (default grayscale), `Ironbow`, `BlackHot`, `Rainbow`, and `Arctic`, plus PSF/Airy blur, NETD, FPN, Display AGC, DDE, and single-point `ApparentTempK` readout.
- **Native Editor Localization**: **ThermalFlux Studio** ships with built-in UE5 localization for **English (`en`)** and **Simplified Chinese (`zh-Hans`)**.
- **16 Blueprint-Callable Functions**: Full control over band presets, display windows, climatology (WGS-84 / UTM), material mapping, and runtime emitter temperatures.

## Synchronized Day vs. Night Comparison

![Day vs. Night 4-Band Comparison](images/day_night_bands.jpg)

## Material Graph (L3) & UE 5.9 Sample Project

| Material Graph (`UMaterialExpressionThermalOutput`) | UE 5.9 Editor (`L_ThermalFluxDemo.umap`) |
| :---: | :---: |
| ![Material Editor L3](images/material_editor_l3.jpg) | ![UE 5.9 Editor Demo](images/editor_demo.jpg) |

## Repository Structure

- [`docs/QUICKSTART_EN.md`](docs/QUICKSTART_EN.md) / [`docs/QUICKSTART_CN.md`](docs/QUICKSTART_CN.md) — 5-minute installation and setup guide
- [`docs/USER_GUIDE_EN.md`](docs/USER_GUIDE_EN.md) / [`docs/USER_GUIDE_CN.md`](docs/USER_GUIDE_CN.md) — Full user guide (cameras, Day/Night comparison, L1/L2/L3 materials, Blueprint & C++ snippets, API reference, troubleshooting)
- [`sample/ThermalFluxCoreSample/`](sample/ThermalFluxCoreSample/) — Editable UE 5.9 sample project (`L_ThermalFluxDemo.umap`, `M_SampleThermalL3`, `PM_SampleAsphalt`, `DA_Sample_LWIR_WhiteHot`, `DA_Sample_MWIR_WhiteHot`, `RT_Sample_MWIR`, `BP_SampleThermalController`)
- [`NOTICE_AND_COMPLIANCE.txt`](NOTICE_AND_COMPLIANCE.txt) — Epic Fab Standard License notice, native runtime disclosure, and export compliance information
- [`THIRD_PARTY_NOTICES.txt`](THIRD_PARTY_NOTICES.txt) — Native runtime disclosure & open reference dataset citations
- [Releases](https://github.com/ThermalFluxSupport/ThermalFlux-Core/releases) — Downloadable `ThermalFlux_Core_v2.9.0_SampleProject.zip`

## System Requirements

- **OS**: Windows 64-bit (Win64)
- **Graphics**: DirectX 12 (SM6), NVIDIA RTX GPU recommended
- **Engine**: Unreal Engine 5.6, 5.7, 5.8, or 5.9 (`r.CustomDepth=3` enabled)

## Support & Issues

Found a bug or have a question about setup or material calibration? Please open an issue in [GitHub Issues](https://github.com/ThermalFluxSupport/ThermalFlux-Core/issues) with:
- Unreal Engine version & GPU model
- Plugin version (`v2.9.0`)
- Steps to reproduce or screenshots

## License

ThermalFlux Core is licensed under the **Epic Fab Standard License**. Intended use notes, native runtime disclosures, and export-control information are in [`NOTICE_AND_COMPLIANCE.txt`](NOTICE_AND_COMPLIANCE.txt) and [`THIRD_PARTY_NOTICES.txt`](THIRD_PARTY_NOTICES.txt).
