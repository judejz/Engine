# Development Workflow Rule

## 1. Branching
- Protected branch: `main`.
- Branch naming: `feature/<scope>/<desc>`, `fix/<scope>/<issue>`, `refactor/<scope>/<desc>`, `chore/<scope>/<desc>`.
- Inactive branches older than 30 days should be closed.

## 2. Commits
Format:

```
<type>(<scope>): <summary>
```

Types: `feat`, `fix`, `perf`, `refactor`, `test`, `build`, `docs`, `chore`.

### Commit body template
Include a short, structured body so reviewers can evaluate intent, risk, and required checks.

```
Why: <motivation and expected user-visible effect>

How: <high-level implementation notes and notable side-effects>

Tests: <unit/integration/benchmarks run; CI status>

Size/Perf: <size delta or perf summary, or N/A>

Migration/Rollback: <steps or switch to toggle, or N/A>

Closes: #<id>

Refs: RFC-XXX, ADR-XXXX, #<id>
```

### Scope reference
Scope values used in `(<scope>)` map to the canonical L0 module names declared in `docs/LogicalView0.md`. When unsure, refer to the name listed in `docs/LogicalView0.md` for consistency.


## 3. Review Gates
- At least one reviewer who owns the affected layer.
- Architecture-owner review required when touching 3 or more layers.
- Mandatory checklist:
  - layer boundary valid
  - VSync hot path safe
  - binary size delta acceptable
  - tests updated
  - platform impact assessed

## 4. Testing Gates
- Unit tests for new public APIs.
- Integration tests for new components and bridge APIs.
- Benchmarks for render-critical changes.
- CI must be green before merge.
