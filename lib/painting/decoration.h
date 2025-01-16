#ifndef DECORATION_H
#define DECORATION_H

#include <iostream>
#include <string>
#include <vector>
namespace keels {
class BoxPainter;

class Decoration {
public:
    virtual ~Decoration() = default;

    virtual std::string toStringShort() const {
        return "Decoration";
    }

    virtual bool debugAssertIsValid() const {
        return true;
    }

    virtual std::string getPadding() const {
        return "0";
    }

    virtual bool isComplex() const {
        return false;
    }

    virtual Decoration* lerpFrom(Decoration* a, double t) {
        return nullptr;
    }

    virtual Decoration* lerpTo(Decoration* b, double t) {
        return nullptr;
    }

    static Decoration* lerp(Decoration* a, Decoration* b, double t);

    virtual bool hitTest(const std::string& size, const std::string& position, const std::string& textDirection) const {
        return true;
    }

    virtual BoxPainter* createBoxPainter(void (*onChanged)()) const = 0;

    virtual std::string getClipPath(const std::string& rect, const std::string& textDirection) const {
        std::cerr << "This Decoration subclass does not expect to be used for clipping." << std::endl;
        return "";
    }
};

class BoxPainter {
public:
    BoxPainter(void (*onChanged)()) : onChanged_(onChanged) {}

    virtual ~BoxPainter() = default;

    virtual void paint(const std::string& canvas, const std::string& offset, const std::string& configuration) const = 0;

    void (*onChanged_)();

    virtual void dispose() {}
};
} // namespace keels
#endif // DECORATION_H