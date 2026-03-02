# Documentation Rule

## 1. Module Documentation
- New top-level modules under `foundation/` or `utils/` must include a `README.md`.
- README must state purpose, layer position, interfaces, and limitations.

## 2. Decision Records
- Architecture-impacting decisions must be tracked as ADRs under `docs/ADR/`.
- ADRs are required for layer-boundary changes, third-party adoption, or memory strategy changes.
- Architectural proposals must be filed as RFCs under `docs/RFC/` before implementation begins.
- See `docs/ADR/README.md` and `docs/RFC/README.md` for detailed threshold criteria on when these documents are required.

## 3. API Documentation
- Public cross-module C++ interfaces require Doxygen-style comments.

## 4. Change Synchronization
- Behavior changes and documentation updates must be merged in the same PR.

## 5. Conciseness & Single Source of Truth
- Keep documents concise and focused for fast reading AI agents.
- Maintain one source of truth for each piece of information; update the canonical location and link other docs to it.
- Use short summaries and explicit links to detailed references; indicate ownership and where to update.
