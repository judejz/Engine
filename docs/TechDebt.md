# Known Tech Debt

Acknowledged gaps between rules and reality. Each should be resolved via an
ADR in `docs/ADR/`.

| # | Item | Current state | Rule violated | Status |
|---|------|---------------|---------------|--------|
| 1 | `appframework ↔ arkui` circular dependency | Bidirectional dep exists in inter-subsystem graph | [CodingConventionsRule §7](rules/CodingConventionsRule.md) | Open |
| 2 | Changelog missing | `docs/CHANGELOG.md` does not exist | [ReleaseVersioningRule §3](rules/ReleaseVersioningRule.md) | Open |
| 3 | Third-party version pinning incomplete | `build/config/deps_revisions.gni` only pins LLVM/libc++ toolchain versions, not the 31 third-party libraries | [CodingConventionsRule §7](rules/CodingConventionsRule.md) | Open |
