# Coding Conventions Rule

## 1. C++ Language Constraints
- **C++17** in core and render. **No exceptions, no RTTI.**
- Prefer `RefPtr<T>` in hot paths; **no raw owning pointers** across module boundaries.
- **No heap allocation** inside `FlushVsync` six phases (Build → Layout → Paint → Render → Animate → Compose).
- Replace magic numbers with named `constexpr` where practical.

## 2. Naming
- C++ types: `PascalCase`.
- Methods/functions: `camelCase`.
- Member fields: `snake_case_`.

## 3. File Layout
- C++ files: `snake_case.h` / `snake_case.cpp`.
- Use `#pragma once` for headers.

## 4. Size Limits
- Preferred max file length: 1 000 lines.
- Preferred max function length: 80 lines.

## 5. Maintainability
- TODO format: `TODO(<username>, <YYYY-MM-DD>): <description>`.

## 6. Build System (GN + Ninja)
- Build targets use `subsystem::module` naming aligned with the canonical subsystem list in [`ProjectRule.md`](../ProjectRule.md).
- Feature switches are centralized in `build/components_config.gni`.
- Product definitions live in `build/productdefine/`.
- Build file changes affecting ≥ 3 subsystems require architecture-owner review.
- Build orchestrated by `hb` (Python) invoked via `build.sh`. See [`DevelopmentView.md`](../DevelopmentView.md) for the full build pipeline.

## 7. Dependency Hygiene
- Toolchain versions (LLVM/libc++) pinned in `build/config/deps_revisions.gni`.
- Third-party library versions are managed per-directory in `third_party/` and tracked in each library's `BUILD.gn`.
- No circular dependencies among `foundation/` subsystems.
  - **Known exception**: `appframework ↔ arkui` bidirectional dependency exists today (tracked in [`TechDebt.md`](../TechDebt.md)). New circular dependencies must not be introduced.
