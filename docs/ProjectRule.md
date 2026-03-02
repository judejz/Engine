# CJMP Engine — Project Rule

## 1. Project Identity

CJMP Engine is a **cross-platform UI rendering engine** derived from ArkUI-X.
It powers TaroNative (template container) and Cangjie UI (declarative DSL)
frontends, self-rendering via Skia today, with a fusion-rendering path under
development. Target platforms: **HarmonyOS (ohos_keels), Android, iOS, Preview**.

## 2. Five-Layer Architecture

```
Application
Frontend DSL   (Cangjie UI · TaroNative Template · Plugin bridge)
Framework Core (Pipeline NG · Components · Layout · Animation · Event)
Render Service (Rosen · Skia · VSync · Surface)
Platform Adaptation (ohos_keels · android · ios · preview)
```

- **No upward dependency** between layers.
- **No layer skipping** (e.g. Frontend must not call Render Service directly).
- Exceptions require architecture-owner approval + ADR in `docs/ADR/`.

## 3. Hard Constraints

**Platform boundary** — Platform-specific code in `adapter/{android,ios,ohos_keels,preview}`. No platform `#ifdef` in `frameworks/core`.

**Third-party boundary** — `third_party/` is read-only; patches under `build/patch/`. New deps require size-impact review.

**C++** — C++17, no exceptions, no RTTI. `RefPtr<T>` in hot paths; no raw owning pointers across module boundaries. No heap allocation inside `FlushVsync` six phases.

**Performance** — Changes in `pipeline_ng/`, `components_ng/layout/`, `render_service_client/`, `2d_graphics/` require benchmark evidence. Overdraw budget ≤ 2 %. New NG component < 50 KB stripped.

**Security** — All FFI / JNI / NAPI boundaries validate null, size, type. No user PII in release logs.

## 4. Sub-Rules

[`Coding Conventions`](rules/CodingConventionsRule.md)
[`Development Workflow`](rules/DevelopmentWorkflowRule.md)
[`Documentation`](rules/DocumentationRule.md)
[`Security & Compliance`](rules/SecurityComplianceRule.md)
[`Release & Versioning`](rules/ReleaseVersioningRule.md)

## 5. References

[`L0 Logical View`](LogicalView0.md)
[`Development View`](DevelopmentView.md)
[`Use Case View`](UseCaseView.md)
[`Project Brief`](ProjectBrief.md)
[`Known Tech Debt`](TechDebt.md)
[`ADR directory`](ADR/)
