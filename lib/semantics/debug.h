namespace keels {
/// Overrides the setting of [SemanticsBinding.disableAnimations] for debugging
/// and testing.
///
/// This value is ignored in non-debug builds.
static std::optional<bool> debugSemanticsDisableAnimations;
}