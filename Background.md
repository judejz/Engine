# Project Context & Evolution
This project, the **CJ Multiplatform UI Framework (CJMP)**, originated from **ArkUI-X** (the cross-platform UI engine for OpenHarmony), originated from **ArkUI** (the UI engine for HarmonyOS), originated from flutter.

*   **Origin**: It inherits the high-performance C++ core (`AceEngine`) and the cross-platform adapter layer from ArkUI-X.
*   **Evolution**: The project is pivoting from a JavaScript/ArkTS-centric runtime to **CangJie (CJ)** runtime.
*   **Architectural Goal**:
    *   **Remove Legacy JS/ArkTS related design**: The existing JS runtimes, JS bridges, and NAPI layers are considered technical debt and will be deprecated or removed.
    *   **Lightweight**: Strip down the heavy JS-related machinery to produce a leaner engine for native applications.
    *   **CJ/C++ Design Review**: Since JS is mostly single threaded, CJ is multi-threaded, and this framework use CJ as the UI programming language, and C++ as the engine, the original design of JS/C++ is highly probably not suitable. Make sure to **point out the design issues that require refactoring and suggest solution**