# Architecture Review – Size vs Performance

## Architecture Overview
- Layers: multi-frontend adapters (CJ/Taro/RN) → UI component layer → rendering pipeline (ArkUI `pipeline_ng`) → graphic stack (`graphic_2d`: RenderService/Drawing/Animation/Effect/Vsync) → execution/runtime → platform adapters (Ability/Window/Resource).
  - Frontend adapters: `foundation/arkui/ace_engine/adapter` (common/ohos) + CJ bridges in `foundation/appframework/ability/ability_runtime/cross_platform/frameworks/cj/ffi`; Taro/RN bridges co-built.
  - UI core: `foundation/arkui/ace_engine/frameworks/core/pipeline_ng` (measure/layout/draw), `frameworks/core/components_ng` (components), `frameworks/base` (runtime utils).
  - Bridge: `foundation/arkui/ace_engine/frameworks/bridge` for front/back sync, props, events.
  - Platform runtime: `foundation/appframework/ability`, `window_manager`, `resource_management`, `graphic_2d` adapt OHOS semantics to Android/iOS.
  - Graphic stack: `foundation/graphic/graphic_2d/rosen/modules` (RenderService/Drawing/Animation/Effect/Vsync); APIs in `interfaces/inner_api`; Skia/OpenGL under `third_party_*`.
  - Build/packaging: GN targets in `.../pipeline_ng/BUILD.gn`, `foundation/graphic/graphic_2d` build files; product presets via `build/ohos/packages`.

## Why Runtime Performance Is Strong (with supporting mechanisms)
- Retained FrameNode tree + Vsync-driven scheduling in `pipeline_ng` minimize redundant work; measure/layout/draw paths are tight C++.
- RenderService/Drawing (Skia/OpenGL) provide hardware acceleration; animation/effect scheduling unified in graphic_2d.
- CJ compile-time expansion (@Entry/@Component → CustomView) reduces runtime parsing; callbacks registered once via FFI.
- Platform abstractions keep hot paths branch-light by hiding OS differences in adapters.

## Why Code Size Is Heavy (evidence and locations)
- Full ArkUI feature set (declarative + web-like) included; no minimal component set enforced.
- Broad deps in `foundation/arkui/ace_engine/bundle.json` pull accessibility/resource_management/graphic_3d/player_framework/audio_framework/webview/imf even for minimal apps.
- Graphic stack default builds many modules (`graphic_2d/rosen/modules/*`, WMServer/SurfaceImage/3D hooks) though Lite only needs 2D + Vsync.
- Frontend coexistence: CJ/Taro/RN bridges compiled together; FFI glue in `foundation/appframework/ability/ability_runtime/cross_platform/frameworks/cj/ffi` plus other bridges duplicates stubs.
- Ability/Window simulation: full Stage + multi-window + form/data-share from `foundation/appframework/ability` and `window_manager` enlarge binary for single-window apps.
- Resource/ICU data (`foundation/appframework/icu_data`) always bundled; fonts/resources unsplit; multi-language runtime/FFI stubs (CJ/JS/ArkTS/C++) inflate symbols.

## Refactor Blueprint (“Ultra-Lightweight with Competitive Performance”)
1) Product Profiles & Build Switches
   - Add Lite/UltraLite GN configs: drop web-like paradigm/JS NAPI; keep declarative pipeline only; enforce component whitelist.
   - Enable LTO + ICF + symbol strip; add size gating in CI.
2) Frontend Adapter Modularization
   - Split CJ/Taro/RN targets: Lite ships CJ-only; Taro/RN as optional GN groups.
   - Centralize FFI stub generator (e.g., new `foundation/appframework/ability/ability_runtime/cross_platform/frameworks/common/ffi`) to avoid duplicated glue.
3) Rendering Pipeline Slimming
   - Keep `pipeline_ng` core; gate high-end effects/complex animations behind feature flags; default off rare components.
4) Graphic Stack Reduction
   - Build only Drawing + Vsync + basic text; exclude Animation/Effect/WMServer/SurfaceImage/3D for Lite via `graphic_2d/rosen/modules` GN.
   - Consider Skia minimal or platform GPU subset for smallest targets.
5) Platform/Ability Simplification
   - Single-page/single-window preset: trim multi-window/services in `window_manager`; remove form/data-share/kv-store paths in `ability`.
   - Resource-lite: optional ICU/lang packs; move large assets to downloadable packs; gate in `resource_management`.
6) Components & Styles
   - “Core 20%” component pack from `components_ng`; others as optional dynamic modules.
   - Compress style/property tables; avoid wide setter duplication.
7) FFI/Bridge Optimization
   - API whitelist + dead-code elimination of unused entries; merge type adapters; stable ABI to allow partial updates.
8) Measurement & Guardrails
   - CI metrics: binary size (.so/.jar), cold start, time-to-first-frame, memory, overdraw; every feature needs a size budget and default-off flag for Lite.

## Immediate Actions (prioritized)
- Add GN preset for Lite: disable web-like/JS, 3D modules, SurfaceImage, WMServer; component whitelist; rebuild and record size/perf.
- Move Taro/RN adapters to optional targets; CJ-only baseline build.
- Implement FFI stub dedup + symbol map; rebuild with LTO/ICF to size-check.
- Add CI size dashboard with hard fails; track cold-start and first-frame.

## Examples of Feature Switches (proposed)
- `arkui_enable_web_like=false` to drop JS/web-like pipeline and NAPI in `frameworks/bridge`.
- `arkui_enable_effect=false` to exclude `graphic_2d/rosen/modules/effect` and dependent code paths in `pipeline_ng`.
- `arkui_component_whitelist=["text","image","row","column","stack","list","scroll"]` consumed by a whitelist filter script for `components_ng`.
- `appfw_single_window=true` to remove multi-window services in `window_manager` and simplify Ability startup.

## Measurement Plan (per preset: Full, Lite, UltraLite)
- Binary sizes: `libkeels_android.so`, `keels_android_adapter.jar`, resource pack size.
- Symbols: top 200 by size, FFI stub counts per frontend.
- Startup: cold-start → first-frame; steady-frame CPU/GPU on a reference device.
- Memory: PSS at idle and under scroll stress.
- Overdraw: GPU overdraw tools on sample pages.
