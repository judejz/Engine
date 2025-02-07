#include "borders.h"
#include "box_border.h"
#include <gtest/gtest.h>

namespace keels {

// class ShapeWithInterior : public ShapeBorder {
// public:
//     bool preferPaintInterior() const override {
//         return true;
//     }

//     ShapeBorder* scale(double t) override {
//         return this;
//     }

//     EdgeInsetsGeometry getDimensions() const override {
//         return EdgeInsetsGeometry();
//     }

//     std::string getInnerPath(const std::string& rect, const std::string& textDirection) const override {
//         return "";
//     }

//     std::string getOuterPath(const std::string& rect, const std::string& textDirection) const override {
//         return "";
//     }

//     void paintInterior(const std::string& canvas, const std::string& rect, const std::string& paint, const std::string& textDirection) const override {
//     }

//     void paint(const std::string& canvas, const std::string& rect, const std::string& textDirection) const override {
//     }
// };

// class ShapeWithoutInterior : public ShapeBorder {
// public:
//     bool preferPaintInterior() const override {
//         return false;
//     }

//     ShapeBorder* scale(double t) override {
//         return this;
//     }

//     EdgeInsetsGeometry getDimensions() const override {
//         return EdgeInsetsGeometry();
//     }

//     std::string getInnerPath(const std::string& rect, const std::string& textDirection) const override {
//         return "";
//     }

//     std::string getOuterPath(const std::string& rect, const std::string& textDirection) const override {
//         return "";
//     }

//     void paintInterior(const std::string& canvas, const std::string& rect, const std::string& paint, const std::string& textDirection) const override {
//     }

//     void paint(const std::string& canvas, const std::string& rect, const std::string& textDirection) const override {
//     }
// };

TEST(BorderSideTest, MergeTest) {
    BorderSide magenta3(Color(0xFFFF00FF), 3.0);
    BorderSide magenta6(Color(0xFFFF00FF), 6.0);
    BorderSide yellow2(Color(0xFFFFFF00), 2.0);
    BorderSide yellowNone0(Color(0xFFFFFF00), 0.0, BorderStyle::none);

    EXPECT_EQ(BorderSide::merge(magenta3, magenta3), magenta6);
    EXPECT_EQ(BorderSide::merge(yellowNone0, yellowNone0), BorderSide::none);
    EXPECT_EQ(BorderSide::merge(yellowNone0, BorderSide::none), BorderSide::none);
    EXPECT_EQ(BorderSide::merge(BorderSide::none, yellowNone0), BorderSide::none);
    EXPECT_EQ(BorderSide::merge(BorderSide::none, BorderSide::none), BorderSide::none);
}

TEST(BorderSideTest, LerpTest) {
    BorderSide magenta3(Color(0xFFFF00FF), 3.0);
    BorderSide magenta6(Color(0xFFFF00FF), 6.0);
    BorderSide yellow2(Color(0xFFFFFF00), 2.0);
    BorderSide yellowNone0(Color(0xFFFFFF00), 0.0, BorderStyle::none);

    EXPECT_EQ(BorderSide::lerp(magenta3, magenta6, 0.5), BorderSide(Color(0xFFFF00FF), 4.5));
    EXPECT_EQ(BorderSide::lerp(yellow2, yellowNone0, 0.5), BorderSide(Color(0x807FFF00), 1.0));
    EXPECT_EQ(BorderSide::lerp(yellowNone0, yellow2, 0.5), BorderSide(Color(0x807FFF00), 1.0));
}

TEST(BorderSideTest, StrokeInsetTest) {
    BorderSide magenta3(Color(0xFFFF00FF), 3.0);
    EXPECT_EQ(magenta3.getStrokeInset(), 3);
}

TEST(BorderSideTest, StrokeOutsetTest) {
    BorderSide magenta3(Color(0xFFFF00FF), 3.0);
    EXPECT_EQ(magenta3.getStrokeOutset(), 0);
}

TEST(BorderSideTest, StrokeOffsetTest) {
    BorderSide magenta3(Color(0xFFFF00FF), 3.0);
    EXPECT_EQ(magenta3.getStrokeOffset(), -3.0);
}

TEST(BorderTest, FromBorderSideConstructor) {
    const BorderSide side;
    const Border border = Border::fromBorderSide(side);
    EXPECT_EQ(border.getLeft(), side);
    EXPECT_EQ(border.getTop(), side);
    EXPECT_EQ(border.getRight(), side);
    EXPECT_EQ(border.getBottom(), side);
}

TEST(BorderTest, SymmetricConstructor) {
    const BorderSide side1(Color(0xFFFFFFFF));
    const BorderSide side2;
    const Border border = Border::symmetric(side1, side2);
    EXPECT_EQ(border.getLeft(), side1);
    EXPECT_EQ(border.getTop(), side2);
    EXPECT_EQ(border.getRight(), side1);
    EXPECT_EQ(border.getBottom(), side2);
}

TEST(BorderTest, Merge) {
    BorderSide initBS(Color(), 0);
    const BorderSide magenta3(Color(0xFFFF00FF), 3.0);
    const BorderSide magenta6(Color(0xFFFF00FF), 6.0);
    const BorderSide yellow2(Color(0xFFFFFF00), 2.0);
    const BorderSide yellowNone0(Color(0xFFFFFF00), 0.0, BorderStyle::none);
    auto a = Border::merge(
            Border(yellow2, BorderSide(Color(0xFFFF00FF), 0.0)),
            Border(BorderSide(Color(0xFF000000), 0.0), magenta3)
        );
    auto b = Border(yellow2, magenta3);
    EXPECT_EQ(a, b);
    EXPECT_EQ(
        Border::merge(
            Border(BorderSide::none, BorderSide::none, BorderSide::none, magenta3),
            Border(BorderSide(Color(), 0), BorderSide(Color(), 0), BorderSide(Color(), 0), magenta3)
        ),
        Border(BorderSide(Color(), 0), BorderSide(Color(), 0), BorderSide(Color(), 0), magenta6)
    );
    EXPECT_EQ(
        Border::merge(
            Border(magenta3, yellowNone0, initBS, initBS),
            Border(initBS, yellow2, initBS, initBS)
        ),
        Border(magenta3, yellow2, initBS, initBS)
    );
    EXPECT_EQ(
        Border::merge(Border(), Border()),
        Border()
    );
    // EXPECT_THROW(
    //     Border::merge(
    //         Border(magenta3, BorderSide(), BorderSide(), BorderSide()),
    //         Border(yellow2, BorderSide(), BorderSide(), BorderSide())
    //     ),
    //     std::logic_error
    // );
}

TEST(BorderTest, Add) {
    const BorderSide magenta3(Color(0xFFFF00FF), 3.0);
    const BorderSide magenta6(Color(0xFFFF00FF), 6.0);
    const BorderSide yellow2(Color(0xFFFFFF00), 2.0);
    const BorderSide yellowNone0(Color(0xFFFFFF00), 0.0, BorderStyle::none);
    auto a  = Border(BorderSide::none, BorderSide::none, BorderSide::none, yellow2) + Border(BorderSide::none, magenta3, BorderSide::none, BorderSide::none);
    auto b = Border(BorderSide::none, magenta3, BorderSide::none, yellow2);
    EXPECT_EQ(
        Border(BorderSide::none, BorderSide::none, BorderSide::none, yellow2) + Border(BorderSide::none, magenta3, BorderSide::none, BorderSide::none),
        Border(BorderSide::none, magenta3, BorderSide::none, yellow2)
    );
    EXPECT_EQ(
        Border(BorderSide::none, BorderSide::none, BorderSide::none, magenta3) + Border(BorderSide::none, BorderSide::none, BorderSide::none, magenta3),
        Border(BorderSide::none, BorderSide::none, BorderSide::none, magenta6)
    );
    EXPECT_EQ(
        Border(magenta3, yellowNone0, BorderSide::none, BorderSide::none) + Border(BorderSide::none, yellow2, BorderSide::none, BorderSide::none),
        Border(magenta3, yellow2, BorderSide::none, BorderSide::none)
    );
    EXPECT_EQ(
        Border() + Border(),
        Border()
    );
    // EXPECT_THROW(
    //     Border(magenta3, BorderSide(), BorderSide(), BorderSide()) + Border(yellow2, BorderSide(), BorderSide(), BorderSide()),
    //     std::logic_error
    // );
    const Border b3 = Border(BorderSide::none, BorderSide::none, BorderSide::none, magenta3);
    const Border b6 = Border(BorderSide::none, BorderSide::none, BorderSide::none, magenta6);
    EXPECT_EQ(b3 + b3, b6);
    const Border b0 = Border(BorderSide::none, BorderSide::none, BorderSide::none, yellowNone0);
    const Border bZ = Border();
    EXPECT_EQ(b0 + b0, bZ);
    EXPECT_EQ(bZ + bZ, bZ);
    EXPECT_EQ(b0 + bZ, bZ);
    EXPECT_EQ(bZ + b0, bZ);
}

TEST(BorderTest, Scale) {
    BorderSide magenta3(Color(0xFFFF00FF), 3.0);
    BorderSide magenta6(Color(0xFFFF00FF), 6.0);
    BorderSide yellow2(Color(0xFFFFFF00), 2.0);
    BorderSide yellowNone0(Color(0xFFFFFF00), 0.0, BorderStyle::none);
    Border b3 = Border(magenta3, BorderSide::none, BorderSide::none, BorderSide::none);
    Border b6 = Border(magenta6, BorderSide::none, BorderSide::none, BorderSide::none);
    EXPECT_EQ(*(static_cast<Border*>(b3.scale(2.0).get())), b6);
    Border bY0 = Border(BorderSide::none,BorderSide::none, BorderSide::none, yellowNone0);
    EXPECT_EQ(*(static_cast<Border*>(bY0.scale(3.0).get())), bY0);
    Border bY2 = Border(BorderSide::none, BorderSide::none, BorderSide::none, yellow2);
    EXPECT_EQ(*(static_cast<Border*>(bY2.scale(0.0).get())), bY0);
}

TEST(BorderTest, Dimensions) {
    EXPECT_EQ(
        Border(
            BorderSide(Color(), 2.0),
            BorderSide(Color(), 3.0),
            BorderSide(Color(), 5.0),
            BorderSide(Color(), 7.0)
        ).dimensions(),
        EdgeInsets(7.0, 2.0, 3.0, 5.0)
    );
}

TEST(BorderTest, IsUniform) {
    EXPECT_FALSE(
        Border(
            BorderSide(Color(), 3.0),
            BorderSide(Color(), 3.0),
            BorderSide(Color(), 3.0),
            BorderSide(Color(), 3.1)
        ).isUniform()
    );
    EXPECT_TRUE(
        Border(
            BorderSide(Color(), 3.0),
            BorderSide(Color(), 3.0),
            BorderSide(Color(), 3.0),
            BorderSide(Color(), 3.0)
        ).isUniform()
    );
    EXPECT_FALSE(
        Border(
            BorderSide(Color(0xFFFFFFFE)),
            BorderSide(Color(0xFFFFFFFF)),
            BorderSide(Color(0xFFFFFFFF)),
            BorderSide(Color(0xFFFFFFFF))
        ).isUniform()
    );
    EXPECT_TRUE(
        Border(
            BorderSide(Color(0xFFFFFFFF)),
            BorderSide(Color(0xFFFFFFFF)),
            BorderSide(Color(0xFFFFFFFF)),
            BorderSide(Color(0xFFFFFFFF))
        ).isUniform()
    );
    EXPECT_FALSE(
        Border(
            BorderSide(Color(), 0.0, BorderStyle::none),
            BorderSide(Color(), 0.0, BorderStyle::none),
            BorderSide(Color(), 0.0, BorderStyle::none),
            BorderSide(Color(), 0.0)
        ).isUniform()
    );
    EXPECT_FALSE(
        Border(
            BorderSide(Color(), 0.0, BorderStyle::none),
            BorderSide(Color(), 0.0, BorderStyle::none),
            BorderSide(Color(), 0.0, BorderStyle::none),
            BorderSide()
        ).isUniform()
    );
    EXPECT_FALSE(
        Border(
            BorderSide(Color(), 1.0, BorderStyle::solid, BorderSide::strokeAlignCenter),
            BorderSide(Color(), 1.0, BorderStyle::solid, BorderSide::strokeAlignOutside),
            BorderSide(Color(), 1.0, BorderStyle::solid)
        ).isUniform()
    );
    EXPECT_TRUE(
        Border().isUniform()
    );
}

TEST(BorderTest, Lerp) {
    std::shared_ptr<Border> visualWithTop10 = std::make_shared<Border>(BorderSide(Color(), 10.0));
    std::shared_ptr<Border> atMinus100 = std::make_shared<Border>(BorderSide(Color(), 0.0), BorderSide(Color(), 300.0), BorderSide(), BorderSide());
    std::shared_ptr<Border> at0 = std::make_shared<Border>(BorderSide(Color(), 100.0), BorderSide(Color(), 200.0), BorderSide(), BorderSide());
    std::shared_ptr<Border> at25 = std::make_shared<Border>(BorderSide(Color(), 125.0), BorderSide(Color(), 175.0), BorderSide(), BorderSide());
    std::shared_ptr<Border> at75 = std::make_shared<Border>(BorderSide(Color(), 175.0), BorderSide(Color(), 125.0), BorderSide(), BorderSide());
    std::shared_ptr<Border> at100 = std::make_shared<Border>(BorderSide(Color(), 200.0), BorderSide(Color(), 100.0), BorderSide(), BorderSide());
    std::shared_ptr<Border> at200 = std::make_shared<Border>(BorderSide(Color(), 300.0), BorderSide(Color(), 0.0), BorderSide(), BorderSide());

    EXPECT_EQ(Border::lerp(nullptr, nullptr, -1.0), nullptr);
    EXPECT_EQ(*std::static_pointer_cast<Border>(Border::lerp(visualWithTop10, nullptr, -1.0)), Border(BorderSide(Color(), 20.0)));
    EXPECT_EQ(*std::static_pointer_cast<Border>(Border::lerp(nullptr, visualWithTop10, -1.0)), Border());
    EXPECT_EQ(*std::static_pointer_cast<Border>(Border::lerp(at0, at100, -1.0)), *atMinus100);

    EXPECT_EQ(Border::lerp(nullptr, nullptr, 0.0), nullptr);
    EXPECT_EQ(*std::static_pointer_cast<Border>(Border::lerp(visualWithTop10, nullptr, 0.0)), Border(BorderSide(Color(), 10.0)));
    EXPECT_EQ(*std::static_pointer_cast<Border>(Border::lerp(nullptr, visualWithTop10, 0.0)), Border());
    EXPECT_EQ(*std::static_pointer_cast<Border>(Border::lerp(at0, at100, 0.0)), *at0);

    EXPECT_EQ(Border::lerp(nullptr, nullptr, 0.25), nullptr);
    EXPECT_EQ(*std::static_pointer_cast<Border>(Border::lerp(visualWithTop10, nullptr, 0.25)), Border(BorderSide(Color(), 7.5)));
    EXPECT_EQ(*std::static_pointer_cast<Border>(Border::lerp(nullptr, visualWithTop10, 0.25)), Border(BorderSide(Color(), 2.5)));
    EXPECT_EQ(*std::static_pointer_cast<Border>(Border::lerp(at0, at100, 0.25)), *at25);

    EXPECT_EQ(Border::lerp(nullptr, nullptr, 0.75), nullptr);
    EXPECT_EQ(*std::static_pointer_cast<Border>(Border::lerp(visualWithTop10, nullptr, 0.75)), Border(BorderSide(Color(), 2.5)));
    EXPECT_EQ(*std::static_pointer_cast<Border>(Border::lerp(nullptr, visualWithTop10, 0.75)), Border(BorderSide(Color(), 7.5)));
    EXPECT_EQ(*std::static_pointer_cast<Border>(Border::lerp(at0, at100, 0.75)), *at75);

    EXPECT_EQ(Border::lerp(nullptr, nullptr, 1.0), nullptr);
    EXPECT_EQ(*std::static_pointer_cast<Border>(Border::lerp(visualWithTop10, nullptr, 1.0)), Border());
    EXPECT_EQ(*std::static_pointer_cast<Border>(Border::lerp(nullptr, visualWithTop10, 1.0)), Border(BorderSide(Color(), 10.0)));
    EXPECT_EQ(*std::static_pointer_cast<Border>(Border::lerp(at0, at100, 1.0)), *at100);

    EXPECT_EQ(Border::lerp(nullptr, nullptr, 2.0), nullptr);
    EXPECT_EQ(*std::static_pointer_cast<Border>(Border::lerp(visualWithTop10, nullptr, 2.0)), Border());
    EXPECT_EQ(*std::static_pointer_cast<Border>(Border::lerp(nullptr, visualWithTop10, 2.0)), Border(BorderSide(Color(), 20.0)));
    EXPECT_EQ(*std::static_pointer_cast<Border>(Border::lerp(at0, at100, 2.0)), *at200);
}

TEST(BorderTest, ThrowsCorrectExceptionWithStrokeAlign) {
    // try {
    //     const Border(
    //         BorderSide(Color(0xFF000001), 1.0, BorderStyle::solid, BorderSide::strokeAlignCenter),
    //         BorderSide(Color(0xFF000002), 1.0, BorderStyle::solid, BorderSide::strokeAlignOutside)
    //     ).paint(nullptr, Rect(10.0, 20.0, 30.0, 40.0));
    // } catch (const std::exception& e) {
    //     EXPECT_STREQ(e.what(), "A Border can only draw strokeAlign different than BorderSide::strokeAlignInside on borders with uniform colors.");
    // }
}

TEST(BorderTest, Dimension) {
    const Border insideBorder = Border::all(10);
    EXPECT_EQ(insideBorder.dimensions(), EdgeInsets(10));

    const Border centerBorder = Border::all(10, BorderStyle::solid, BorderSide::strokeAlignCenter);
    EXPECT_EQ(centerBorder.dimensions(), EdgeInsets(5));

    const Border outsideBorder = Border::all(10, BorderStyle::solid, BorderSide::strokeAlignOutside);
    EXPECT_EQ(outsideBorder.dimensions(), EdgeInsets(0));

    const BorderSide insideSide = BorderSide(Color(), 10);
    const BorderDirectional insideBorderDirectional = BorderDirectional(insideSide, insideSide, insideSide, insideSide);
    EXPECT_EQ(insideBorderDirectional.dimensions(), EdgeInsetsDirectional(10));

    const BorderSide centerSide = BorderSide(Color(), 10, BorderStyle::solid, BorderSide::strokeAlignCenter);
    const BorderDirectional centerBorderDirectional = BorderDirectional(centerSide, centerSide, centerSide, centerSide);
    EXPECT_EQ(centerBorderDirectional.dimensions(), EdgeInsetsDirectional(5));

    const BorderSide outsideSide = BorderSide(Color(), 10, BorderStyle::solid, BorderSide::strokeAlignOutside);
    const BorderDirectional outsideBorderDirectional = BorderDirectional(outsideSide, outsideSide, outsideSide, outsideSide);
    EXPECT_EQ(outsideBorderDirectional.dimensions(), EdgeInsetsDirectional(0));

    const Border nonUniformBorder = Border(
        BorderSide(Color(), 5),
        BorderSide(Color(), 10, BorderStyle::solid, BorderSide::strokeAlignCenter),
        BorderSide(Color(), 15, BorderStyle::solid, BorderSide::strokeAlignOutside),
        BorderSide(Color(), 20)
    );
    
    EXPECT_EQ(nonUniformBorder.dimensions(), EdgeInsets(20, 5, 5, 0));

    const BorderDirectional nonUniformBorderDirectional = BorderDirectional(
        BorderSide(Color(), 5),
        BorderSide(Color(), 10, BorderStyle::solid, BorderSide::strokeAlignCenter),
        BorderSide(Color(), 15, BorderStyle::solid, BorderSide::strokeAlignOutside),
        BorderSide(Color(), 20)
    );
    EXPECT_EQ(nonUniformBorderDirectional.dimensions(), EdgeInsetsDirectional(5, 5, 0, 20));
}

TEST(BorderTest, NonUniformBorderVariations) {
    // This is used to test every allowed non-uniform border combination.
    const Border allowedBorderVariations = Border(
        BorderSide(Color(), 5),
        BorderSide(Color(), 10, BorderStyle::solid, BorderSide::strokeAlignCenter),
        BorderSide(Color(), 15, BorderStyle::solid, BorderSide::strokeAlignOutside),
        BorderSide(Color(), 20)
    );

    // This falls into non-uniform border because of strokeAlign.
    // EXPECT_THROW(allowedBorderVariations.paint(nullptr, Rect()), std::logic_error);

    // EXPECT_NO_THROW(allowedBorderVariations.paint(nullptr, Rect(), BorderRadius(25)));

    // EXPECT_NO_THROW(allowedBorderVariations.paint(nullptr, Rect(), BoxShape::circle));

    const Border nonUniformStyleBorder = Border(
        BorderSide(Color(), 5, BorderStyle::none),
        BorderSide(Color(), 10),
        BorderSide(Color(), 15),
        BorderSide(Color(), 20)
    );
    // EXPECT_NO_THROW(nonUniformStyleBorder.paint(nullptr, Rect(), BorderRadius(25)));

    const Border nonUniformColorBorder = Border(
        BorderSide(Color(0xff123456), 5),
        BorderSide(Color(), 10),
        BorderSide(Color(), 15),
        BorderSide(Color(), 20)
    );
    // EXPECT_THROW(nonUniformColorBorder.paint(nullptr, Rect(), BorderRadius(20)), std::logic_error);

    const Border hairlineBorder = Border(BorderSide(Color(), 0));
    // EXPECT_NO_THROW(hairlineBorder.paint(nullptr, Rect(), BorderRadius(0)));

    // EXPECT_THROW(hairlineBorder.paint(nullptr, Rect(), BorderRadius(40)), std::logic_error);

    // Tests for BorderDirectional.
    const BorderDirectional allowedBorderDirectionalVariations = BorderDirectional(
        BorderSide(Color(), 5),
        BorderSide(Color(), 10, BorderStyle::solid, BorderSide::strokeAlignCenter),
        BorderSide(Color(), 15, BorderStyle::solid, BorderSide::strokeAlignOutside),
        BorderSide(Color(), 20)
    );

    // EXPECT_THROW(allowedBorderDirectionalVariations.paint(nullptr, Rect()), std::logic_error);

    // EXPECT_NO_THROW(allowedBorderDirectionalVariations.paint(nullptr, Rect(), BorderRadius(25)));

    // EXPECT_NO_THROW(allowedBorderDirectionalVariations.paint(nullptr, Rect(), BoxShape::circle));
}

// TEST(BorderTest, CompoundBordersWithDifferingPreferPaintInteriors) {
//     EXPECT_TRUE(ShapeWithInterior().preferPaintInterior());
//     EXPECT_FALSE(ShapeWithoutInterior().preferPaintInterior());
//     EXPECT_TRUE((ShapeWithInterior() + ShapeWithInterior()).preferPaintInterior());
//     EXPECT_FALSE((ShapeWithInterior() + ShapeWithoutInterior()).preferPaintInterior());
//     EXPECT_FALSE((ShapeWithoutInterior() + ShapeWithInterior()).preferPaintInterior());
//     EXPECT_FALSE((ShapeWithoutInterior() + ShapeWithoutInterior()).preferPaintInterior());
// }

} // namespace keels