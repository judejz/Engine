# Release & Versioning Rule

## 1. Versioning
- Version source of truth: `build/version.gni`.
- Use semantic versioning: `MAJOR.MINOR.PATCH`.

## 2. Release Candidate Gates
- No open P0 defects.
- Platform smoke tests pass on `ohos_keels`, `android`, `ios`.
- Binary size and performance Benchmark regressions are either < 1% or formally waived with tracking issue.

## 3. Release Notes
- Maintain release changelog in `docs/CHANGELOG.md`.
