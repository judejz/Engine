#include "animated_icons_data.h"
namespace keels {
_AnimatedIconData::_AnimatedIconData(flutter::Size size, const std::vector<PathFrames>& paths, bool matchTextDirection)
    : size(size), paths(paths), matchTextDirection_(matchTextDirection) {}
bool _AnimatedIconData::matchTextDirection() const {
    return matchTextDirection_;
}
} // namespace keels