#include "animated_icons_data.h"
namespace flutter {
// _AnimatedIconData 构造函数实现
_AnimatedIconData::_AnimatedIconData(Size size, const std::vector<PathFrames>& paths, bool matchTextDirection)
    : size(size), paths(paths), matchTextDirection_(matchTextDirection) {}

// _AnimatedIconData::matchTextDirection 实现
bool _AnimatedIconData::matchTextDirection() const {
    return matchTextDirection_;
}
} // namespace flutter