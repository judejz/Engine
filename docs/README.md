# CJMP Engine — Architecture Documentation

This directory is the single home for **architecture and key design documents**.
It serves both human developer teams and AI software engineering agents.

## Guiding Principles

- **Layered, not flat.** Root-level docs describe the system as a whole.
  Subdirectories hold progressively detailed views. Load only the specific
  file you need — never an entire directory — to keep context tight.
- **Single source of truth.** Each piece of information lives in exactly one
  place. Other docs link to it rather than repeating it.
- **Governed by design records.** Any change that impacts architecture must be
  proposed (RFC) or recorded (ADR) before merging.

## Reading the Architecture

The root-level documents form the [4+1 Architectural Views][4p1] of the engine.
They are a coherent whole — read together, they cover the complete system;
read individually, each is self-contained for its concern.

| View | Document | Answers |
|------|----------|---------|
| Logical | [LogicalView0.md](LogicalView0.md) | What are the layers, subsystems, and dependency rules? |
| Process | [ProcessView.md](ProcessView.md) | How do threads, VSync, and concurrency work at runtime? |
| Physical | [PhysicalView.md](PhysicalView.md) | How is the codebase laid out, built, and deployed? |
| Development | [DevelopmentView.md](DevelopmentView.md) | How do I set up, build, and test? |
| Use-Case | [UseCaseView.md](UseCaseView.md) | What end-to-end scenarios does the engine support? |

Start with [ProjectBrief.md](ProjectBrief.md) for project identity and goals,
and [ProjectRule.md](ProjectRule.md) for the canonical rules that govern all
contributions.

[4p1]: https://en.wikipedia.org/wiki/4%2B1_architectural_model

### Layered Drill-Down (Logical View)

Architecture detail is organized in layers. Drill down only as far as your
task requires:

```
LogicalView0.md          L0  System-wide layers & subsystem boundaries
  └─ LogicalView1/*.md   L1  Per-subsystem internal structure
       └─ LogicalView2/*.md  L2  Key algorithm deep-dives
LogicalViewAppendix/     Shared reference tables (module names, deps, patterns)
```

Each subdirectory has its own `README.md` index with scope boundaries and
reading order. Load the specific file relevant to your task, not the whole
layer.

### Scope-Based Reading Paths

| I'm working on… | Start here | Then drill into |
|------------------|-----------|-----------------|
| Cross-cutting / structural change | [ProjectRule.md](ProjectRule.md) → [LogicalView0.md](LogicalView0.md) | Affected subsystem in `LogicalView1/` |
| Performance / rendering | [ProcessView.md](ProcessView.md) | `LogicalView2/rendering-optimization.md` or `layout-algorithms.md` |
| Build / toolchain | [DevelopmentView.md](DevelopmentView.md) | `DevelopmentView/BuildSystem.md` |
| New platform | [PhysicalView.md](PhysicalView.md) | `DevelopmentView/EnvironmentSetup.md` |
| Adding a component | `LogicalView1/arkui.md` | `LogicalViewAppendix/C-ng-pattern-inventory.md` |
| Understanding a decision | `ADR/` | `RFC/` for the original proposal |

## Governance: RFC & ADR

**Hard rule.** Any change that impacts architecture — layer boundaries, new
subsystem, new platform, new third-party dependency, public API surface — must
have a corresponding record:

- **RFC** (`RFC/`) for proposals *before* implementation begins.
  Template: [RFC/0000-rfc-template.md](RFC/0000-rfc-template.md).
- **ADR** (`ADR/`) for ratified decisions.
  Template: [ADR/0000-adr-template.md](ADR/0000-adr-template.md).

The PR that implements an architectural change **must also update** the
affected architecture docs in the same PR. Docs and code stay in sync — always.

See [rules/DocumentationRule.md](rules/DocumentationRule.md) for the full
documentation policy.

## Contributing to Docs

- **Put information at the right level.** System-wide facts go in root docs;
  subsystem internals go in `LogicalView1/`; algorithms go in `LogicalView2/`;
  proposals go in `RFC/`; decisions go in `ADR/`.
- **Link, don't duplicate.** If the info already exists elsewhere, link to it.
- **Use relative Markdown links only.** No absolute paths or URLs to repo files.
- **Diagrams as code.** Use Mermaid for all diagrams so they are diffable and
  reviewable in PRs.
- **Language convention.** Architecture view docs (LogicalView, ProcessView,
  etc.) use Chinese primary text with English section titles. Rules and
  meta-docs (like this file) are in English.
- **Archive, don't delete.** Superseded content moves to `LegacyDocs/` with a
  deprecation header and pointers to the replacement.
