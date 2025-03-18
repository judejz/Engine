#ifndef DECORATION_H
#define DECORATION_H

// #include "basic_types.h"
#include "edge_insets.h"
#include "flutter/lib/ui/painting/path.h"
#include "flutter/lib/ui/painting/canvas.h"
#include "flutter/lib/painting/imageProvider.h"
#include <memory>
#include <string>
#include <functional>

namespace keels {
class BoxPainter;

enum class DecorationType {
    DEFAULT,
    BOX_DECORATION,
    SHAPE_DECORATION,
    FLUTTER_LOGO_DECORATION,
};

class Decoration : public std::enable_shared_from_this<Decoration>{
public:
    Decoration() = default;
    virtual ~Decoration() = default;

    std::string toStringShort() const;
    bool debugAssertIsValid() const;
    virtual std::shared_ptr<EdgeInsetsGeometry> padding() const;
    virtual bool isComplex() const;

    static std::shared_ptr<Decoration> lerp(const std::shared_ptr<Decoration>& a, const std::shared_ptr<Decoration>& b, double t);

    virtual bool hitTest(const Size& size, const Offset& position, TextDirection textDirection = TextDirection::UNSET) const;
    virtual std::shared_ptr<BoxPainter> createBoxPainter(std::function<void()> onChanged = nullptr) = 0;
    virtual fml::RefPtr<Path> getClipPath(const Rect& rect, TextDirection textDirection) const;
    virtual DecorationType getType() const = 0;

protected:
    virtual std::shared_ptr<Decoration> lerpFrom(const std::shared_ptr<Decoration>& a, double t);
    virtual std::shared_ptr<Decoration> lerpTo(const std::shared_ptr<Decoration>& b, double t);

// private:
//     Decoration(const Decoration&) = delete; // Enforce immutability
//     Decoration& operator=(const Decoration&) = delete;
};

class BoxPainter {
public:
    explicit BoxPainter(std::function<void()> onChanged = nullptr);
    virtual ~BoxPainter() = default;

    virtual void paint(flutter::Canvas& canvas, const Offset& offset, const ImageConfiguration& configuration) = 0;
    std::function<void()> onChanged() const { return onChanged_; }

    virtual void dispose();

protected:
    std::function<void()> onChanged_;
};

} // namespace keels

#endif // DECORATION_H
