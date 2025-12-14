# Deployment View

## 1. Overview
The engine is distributed as a shared library (`.so` or `.dylib`) that is embedded within the native application package (APK, IPA, or Desktop App).

## 2. Deployment Models

### Model A: Standalone App (Legacy)
*   **Artifacts**: The engine is the main executable payload.
*   **Structure**: 
    *   `libace.so` + `libarkui.so`: The core engine.
    *   `assets/`: The JS bundle.
    *   **Host**: `StageActivity` acts as the thin shell.

### Model B: Embedded Module (Target - Taro Native / KMP)
*   **Artifacts**: The engine is a dependency library.
*   **Structure**:
    *   **Host App**: The Native Android/iOS application (e.g., written in Kotlin/Swift).
    *   **CJMP SDK**: A lightweight native wrapper (`.aar` / `.framework`) exposing `UIContent`.
    *   **Multiple Instances**:
        *   `Instance 1 (Card)`: Runs in a `View` (Android) or `UIView` (iOS).
        *   `Instance 2 (Page)`: Runs in a full-screen Activity/ViewController.
*   **Integration Point**: The host app links against the SDK and instantiates `CJUISurface` or `AceContainer` via FFI.

## 3. Library Dependencies
*   **Core**: `libc++`, `libace`, `libgraphic`.
*   **Platform**: `libandroid.so` / `UIKit.framework`.
*   **Third-party**: `skia`, `icu` (Often statically linked to avoid conflicts).

## 4. Multi-Instance Resource Sharing
When multiple instances (e.g., Taro Native Cards) are deployed:
*   **Code Segment**: Shared (Single `.so` loaded in memory).
*   **Task Threads**:
    *   **UI Thread**: Dedicated per instance (or shared if designed carefully).
    *   **GPU/IO Thread**: Shared pool to reduce overhead.
*   **Assets**: Common assets (fonts, system resources) are loaded once and shared via `ResourceManager`.

## 5. Runtime Logic Entry (Entry Point)
*   **Legacy (JS/ArkTS)**: The entry point is the `main.js` or `app.ets` file loaded by the `ArkCompiler`. The Ability Lifecycle triggers the JS runtime initialization.
*   **Target (Native/CJ)**: The entry point is **Native Code** (Kotlin/Swift/C++).
    *   **Android**: `Activity.onCreate` calls `CJUISurface.create()`.
    *   **iOS**: `ViewController.viewDidLoad` calls `CJUISurface.create()`.
    *   **Logic**: The business logic runs in the native host or a shared native library, not inside an "Engine Script".
