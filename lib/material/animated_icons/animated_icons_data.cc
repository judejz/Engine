#include "animated_icons_data.h"
namespace flutter {
_AnimatedIconData::_AnimatedIconData(Size size, const std::vector<PathFrames>& paths, bool matchTextDirection)
    : size(size), paths(paths), matchTextDirection_(matchTextDirection) {}
bool _AnimatedIconData::matchTextDirection() const {
    return matchTextDirection_;
}
} // namespace flutter