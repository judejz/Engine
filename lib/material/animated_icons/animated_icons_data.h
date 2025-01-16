#ifndef ANIMATED_ICONS_DATA_H
#define ANIMATED_ICONS_DATA_H

#include "animated_icons.h"

namespace keels {
class AnimatedIconData {
public:
    constexpr AnimatedIconData() = default;
    virtual bool matchTextDirection() const = 0;
    virtual ~AnimatedIconData() = default;
};

class _AnimatedIconData : public AnimatedIconData {
public:
    _AnimatedIconData(flutter::Size size, const std::vector<PathFrames>& paths, bool matchTextDirection = false);

    bool matchTextDirection() const override;

private:
    flutter::Size size;
    std::vector<PathFrames> paths;
    bool matchTextDirection_;
};
} // namespace keels
#endif // ANIMATED_ICONS_DATA_H