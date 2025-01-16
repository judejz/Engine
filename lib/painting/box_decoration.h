#include "decoration.h"
namespace keels {
class BoxDecoration : public Decoration {
public:
    BoxDecoration(const std::string& color, const std::string& image, const std::string& border,
                  const std::string& borderRadius, const std::vector<std::string>& boxShadow,
                  const std::string& gradient, const std::string& backgroundBlendMode,
                  const std::string& shape);

    std::string toStringShort() const override;

    bool debugAssertIsValid() const override;

    std::string getPadding() const override;

    bool isComplex() const override;

    Decoration* lerpFrom(Decoration* a, double t) override;

    Decoration* lerpTo(Decoration* b, double t) override;

    bool hitTest(const std::string& size, const std::string& position, const std::string& textDirection) const override;

    BoxPainter* createBoxPainter(void (*onChanged)()) const override;

    std::string getClipPath(const std::string& rect, const std::string& textDirection) const override;

private:
    std::string color_;
    std::string image_;
    std::string border_;
    std::string borderRadius_;
    std::vector<std::string> boxShadow_;
    std::string gradient_;
    std::string backgroundBlendMode_;
    std::string shape_;
};


class BoxDecorationPainter : public BoxPainter {
public:
    BoxDecorationPainter(const BoxDecoration* decoration, void (*onChanged)());

    void paint(const std::string& canvas, const std::string& offset, const std::string& configuration) const override;

private:
    const BoxDecoration* decoration_;
};
} // namespace keels