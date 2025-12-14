# Use Case View

## 1. Primary Actors
*   **App Developer**: Builds the end-user application.
*   **Platform App Integration**: Integrates the CJMP UI or logic modules into a host application (Android/iOS/OHOS). Interaction with the native application need to be handled properly and easily.

## 2. Key Use Cases

### UC-01: Standalone Application (Legacy ArkUI-X Mode)
*   **Description**: The engine assumes control of the entire OS process and Window.
*   **Flow**:
    1.  OS launches `StageActivity` (Android) or `StageViewController` (iOS).
    2.  `StageActivity` creates a `WindowView` covering the full screen.
    3.  Engine initializes a single `AceContainer` and `UIContent`.
    4.  All UI navigation happens within the engine's router.
*   **Status**: Supported but becoming secondary.

### UC-02: Embedded UI Module (Target CJMP Mode)
*   **Description**: The engine renders into a specific View/Surface within a larger Native App. It co-exists with Native Views (Android Views / UIKit) or other Frameworks (Jetpack Compose / SwiftUI).
*   **Flow**:
    1.  Native App (`Activity`/`ViewController`) is running.
    2.  Native App creates a `CJUI Surface` (or `StageFragment`).
    3.  Engine spins up a dedicated `AceContainer` for this surface.
    4.  Native App passes data/events to this module via FFI.
*   **Gap Analysis**:
    *   Current `StageActivity` design is tightly coupled to the Activity Lifecycle.
    *   Need to decouple `UIContent` initialization from the `Activity` `onCreate` event to allow on-demand instantiation.
    *   Need better "Hot Swap" support for attaching/detaching the engine from a View without destroying the context.

### UC-03: Multi-Instance / Multi-Window
*   **Description**: Running multiple independent UI instances in the same process (e.g., Taro Native(TN) uses multiple CJMP views in different TN cards).
*   **Flow**:
    1.  Host App requests a new CJMP UI Instance.
    2.  Engine creates a new `AceContainer` with a unique `InstanceId`.
    3.  `ContainerScope` ensures tasks for this instance (on shared threads) are isolated.

## 3. Design Implications for Refactoring
*   **Inversion of Control**: The Engine should not *be* the App; it should be *used by* the App.
*   **View-Based Entry Point**: The primary API surface should shift from `Ability` (Application) to `UIContent` (View/Widget).
*   **Lightweight Context**: Reducing the startup cost of `AceContainer` is critical if multiple instances are used for small widgets.
*   **Multiple instance cost**: Each instance creates its own `Surface` and `PipelineContext`. High memory/GPU overhead if every card (e.g., 50 cards in a list) is a separate Instance.

