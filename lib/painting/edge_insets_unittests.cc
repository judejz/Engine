#include <gtest/gtest.h>
#include "edge_insets.h"

namespace keels {

TEST(EdgeInsetsTest, Constructors) {
    // fromLTRB
    std::shared_ptr<EdgeInsets> ltrbLtr = std::make_shared<EdgeInsets>(10, 20, 30, 40);
    EXPECT_EQ(ltrbLtr->left(), 10);
    EXPECT_EQ(ltrbLtr->top(), 20);
    EXPECT_EQ(ltrbLtr->right(), 30);
    EXPECT_EQ(ltrbLtr->bottom(), 40);

    std::shared_ptr<EdgeInsets> ltrbRtl = std::make_shared<EdgeInsets>(10, 20, 30, 40);
    EXPECT_EQ(ltrbRtl->left(), 10);
    EXPECT_EQ(ltrbRtl->top(), 20);
    EXPECT_EQ(ltrbRtl->right(), 30);
    EXPECT_EQ(ltrbRtl->bottom(), 40);

    // all
    std::shared_ptr<EdgeInsets> all = std::make_shared<EdgeInsets>(10);
    EXPECT_EQ(all->left(), 10);
    EXPECT_EQ(all->top(), 10);
    EXPECT_EQ(all->right(), 10);
    EXPECT_EQ(all->bottom(), 10);

    // only
    std::shared_ptr<EdgeInsets> only = std::make_shared<EdgeInsets>(10, 20, 30, 40);
    EXPECT_EQ(only->left(), 10);
    EXPECT_EQ(only->top(), 20);
    EXPECT_EQ(only->right(), 30);
    EXPECT_EQ(only->bottom(), 40);

    // symmetric
    std::shared_ptr<EdgeInsets> symmetric = std::make_shared<EdgeInsets>(10, 20, 10, 20);
    EXPECT_EQ(symmetric->left(), 10);
    EXPECT_EQ(symmetric->top(), 20);
    EXPECT_EQ(symmetric->right(), 10);
    EXPECT_EQ(symmetric->bottom(), 20);
}

TEST(EdgeInsetsDirectionalTest, Constructors) {
    // fromSTEB
    std::shared_ptr<EdgeInsetsDirectional> stebLtr = std::make_shared<EdgeInsetsDirectional>(10, 20, 30, 40);
    EXPECT_EQ(stebLtr->start(), 10);
    EXPECT_EQ(stebLtr->top(), 20);
    EXPECT_EQ(stebLtr->end(), 30);
    EXPECT_EQ(stebLtr->bottom(), 40);

    std::shared_ptr<EdgeInsetsDirectional> stebRtl = std::make_shared<EdgeInsetsDirectional>(10, 20, 30, 40);
    EXPECT_EQ(stebRtl->start(), 10);
    EXPECT_EQ(stebRtl->top(), 20);
    EXPECT_EQ(stebRtl->end(), 30);
    EXPECT_EQ(stebRtl->bottom(), 40);

    // all
    std::shared_ptr<EdgeInsetsDirectional> all = std::make_shared<EdgeInsetsDirectional>(10);
    EXPECT_EQ(all->start(), 10);
    EXPECT_EQ(all->top(), 10);
    EXPECT_EQ(all->end(), 10);
    EXPECT_EQ(all->bottom(), 10);

    // only
    std::shared_ptr<EdgeInsetsDirectional> directional = std::make_shared<EdgeInsetsDirectional>(10, 20, 30, 40);
    EXPECT_EQ(directional->start(), 10);
    EXPECT_EQ(directional->top(), 20);
    EXPECT_EQ(directional->end(), 30);
    EXPECT_EQ(directional->bottom(), 40);

    // symmetric
        std::shared_ptr<EdgeInsetsDirectional> symmetric = std::make_shared<EdgeInsetsDirectional>(10, 20, 10, 20);
    EXPECT_EQ(symmetric->start(), 10);
    EXPECT_EQ(symmetric->top(), 20);
    EXPECT_EQ(symmetric->end(), 10);
    EXPECT_EQ(symmetric->bottom(), 20);
}

TEST(EdgeInsetsTest, ControlTest) {
    std::shared_ptr<EdgeInsets> insets = std::make_shared<EdgeInsets>(5.0, 7.0, 11.0, 13.0);

    EXPECT_EQ(insets->left(), 5.0);
    EXPECT_EQ(insets->top(), 7.0);
    EXPECT_EQ(insets->right(), 11.0);
    EXPECT_EQ(insets->bottom(), 13.0);

    EXPECT_EQ(insets->topLeft(), Offset(5.0, 7.0));
    EXPECT_EQ(insets->topRight(), Offset(-11.0, 7.0));
    EXPECT_EQ(insets->bottomLeft(), Offset(5.0, -13.0));
    EXPECT_EQ(insets->bottomRight(), Offset(-11.0, -13.0));

    EXPECT_EQ(insets->collapsedSize(), SkSize::Make(16.0, 20.0));
    EXPECT_EQ(insets->flipped()->left(), 11.0);
    EXPECT_EQ(insets->flipped()->top(), 13.0);
    EXPECT_EQ(insets->flipped()->right(), 5.0);
    EXPECT_EQ(insets->flipped()->bottom(), 7.0);

    EXPECT_EQ(insets->along(Axis::HORIZONTAL), 16.0);
    EXPECT_EQ(insets->along(Axis::VERTICAL), 20.0);

    EXPECT_EQ(insets->inflateRect(Rect::fromLTRB(23.0, 32.0, 124.0, 143.0)), Rect::fromLTRB(18.0, 25.0, 135.0, 156.0));
    EXPECT_EQ(insets->deflateRect(Rect::fromLTRB(23.0, 32.0, 124.0, 143.0)), Rect::fromLTRB(28.0, 39.0, 113.0, 130.0));

    EXPECT_EQ(insets->inflateSize(SkSize::Make(100.0, 125.0)), SkSize::Make(116.0, 145.0));
    EXPECT_EQ(insets->deflateSize(SkSize::Make(100.0, 125.0)), SkSize::Make(84.0, 105.0));

    EXPECT_EQ(*insets->operator/(2.0), EdgeInsets(2.5, 3.5, 5.5, 6.5));
    EXPECT_EQ(*insets->operator/(2), EdgeInsets(2.0, 3.0, 5.0, 6.0));
    EXPECT_EQ(*insets->operator%(5.0), EdgeInsets(0.0, 2.0, 1.0, 3.0));
}

TEST(EdgeInsetsTest, Lerp) {
    std::shared_ptr<EdgeInsets> a = std::make_shared<EdgeInsets>(10.0);
    std::shared_ptr<EdgeInsets> b = std::make_shared<EdgeInsets>(20.0);
    EXPECT_EQ(*EdgeInsetsGeometry::lerp(a, b, 0.25), *(*a * 1.25));
    EXPECT_EQ(*EdgeInsetsGeometry::lerp(a, b, 0.25), *(*b * 0.625));
    EXPECT_EQ(*EdgeInsetsGeometry::lerp(a, b, 0.25), *(a->add(EdgeInsets(2.5))));
    EXPECT_EQ(*EdgeInsetsGeometry::lerp(a, b, 0.25), *(b->subtract(EdgeInsets(7.5))));

    EXPECT_EQ(EdgeInsetsGeometry::lerp(nullptr, nullptr, 0.25), nullptr);
    EXPECT_EQ(*EdgeInsetsGeometry::lerp(nullptr, b, 0.25), *(*b * 0.25));
    EXPECT_EQ(*EdgeInsetsGeometry::lerp(a, nullptr, 0.25), *(*a * 0.75));
}

TEST(EdgeInsetsTest, LerpIdentical) {
    EXPECT_EQ(EdgeInsetsGeometry::lerp(nullptr, nullptr, 0), nullptr);
    std::shared_ptr<EdgeInsets> insets = std::make_shared<EdgeInsets>(0.0);
    EXPECT_EQ(*EdgeInsetsGeometry::lerp(insets, insets, 0.5), *insets);
}

TEST(EdgeInsetsTest, Resolve) {
    EXPECT_EQ(EdgeInsetsDirectional(10.0, 20.0, 30.0, 40.0).resolve(TextDirection::LTR), EdgeInsets(10.0, 20.0, 30.0, 40.0));
    EXPECT_EQ(EdgeInsetsDirectional(99.0, 98.0, 97.0, 96.0).resolve(TextDirection::RTL), EdgeInsets(97.0, 98.0, 99.0, 96.0));
    EXPECT_EQ(EdgeInsetsDirectional(50.0).resolve(TextDirection::LTR), EdgeInsets(50.0));
    EXPECT_EQ(EdgeInsetsDirectional(50.0).resolve(TextDirection::RTL), EdgeInsets(50.0));
    EXPECT_EQ(EdgeInsetsDirectional(963.25, 0.0, 0.0, 0.0).resolve(TextDirection::LTR), EdgeInsets(963.25, 0.0, 0.0, 0.0));
    EXPECT_EQ(EdgeInsetsDirectional(0.0, 963.25, 0.0, 0.0).resolve(TextDirection::LTR), EdgeInsets(0.0, 963.25, 0.0, 0.0));
    EXPECT_EQ(EdgeInsetsDirectional(0.0, 0.0, 963.25, 0.0).resolve(TextDirection::LTR), EdgeInsets(0.0, 0.0, 963.25, 0.0));
    EXPECT_EQ(EdgeInsetsDirectional(0.0, 0.0, 0.0, 963.25).resolve(TextDirection::LTR), EdgeInsets(0.0, 0.0, 0.0, 963.25));
    EXPECT_EQ(EdgeInsetsDirectional(963.25, 0.0, 0.0, 0.0).resolve(TextDirection::RTL), EdgeInsets(0.0, 0.0, 963.25, 0.0));
    EXPECT_EQ(EdgeInsetsDirectional(0.0, 963.25, 0.0, 0.0).resolve(TextDirection::RTL), EdgeInsets(0.0, 963.25, 0.0, 0.0));
    EXPECT_EQ(EdgeInsetsDirectional(0.0, 0.0, 963.25, 0.0).resolve(TextDirection::RTL), EdgeInsets(963.25, 0.0, 0.0, 0.0));
    EXPECT_EQ(EdgeInsetsDirectional(0.0, 0.0, 0.0, 963.25).resolve(TextDirection::RTL), EdgeInsets(0.0, 0.0, 0.0, 963.25));
    EXPECT_EQ(EdgeInsetsDirectional(0.0, 0.0, 0.0, 0.0), EdgeInsetsDirectional(0.0, 0.0, 0.0, 0.0));
    EXPECT_NE(true, (EdgeInsetsDirectional(1.0, 0.0, 0.0, 0.0) == EdgeInsetsDirectional(0.0, 0.0, 0.0, 1.0)));
    EXPECT_EQ(EdgeInsetsDirectional(10.0, 20.0, 30.0, 40.0).resolve(TextDirection::LTR), EdgeInsetsDirectional(30.0, 20.0, 10.0, 40.0).resolve(TextDirection::RTL));
    EXPECT_NE(true, (EdgeInsetsDirectional(10.0, 20.0, 30.0, 40.0).resolve(TextDirection::LTR) == EdgeInsetsDirectional(30.0, 20.0, 10.0, 40.0).resolve(TextDirection::LTR)));
    EXPECT_NE(true, (EdgeInsetsDirectional(10.0, 20.0, 30.0, 40.0).resolve(TextDirection::LTR) == EdgeInsetsDirectional(10.0, 20.0, 30.0, 40.0).resolve(TextDirection::RTL)));
}

TEST(EdgeInsetsTest, Equality) {
    double val5 = 5.0;
    EXPECT_EQ(EdgeInsetsDirectional(val5, 0.0, 0.0, 7.0), EdgeInsetsDirectional(val5, 0.0, 0.0, 7.0));
    EXPECT_EQ(EdgeInsets(0.0, val5, 0.0, 7.0), EdgeInsetsDirectional(0.0, val5, 0.0, 7.0));
    EXPECT_EQ(EdgeInsetsDirectional(0.0, val5, 0.0, 7.0), EdgeInsets(0.0, val5, 0.0, 7.0));
    EXPECT_EQ(EdgeInsets(0.0, val5, 0.0, 7.0), EdgeInsets(0.0, val5, 0.0, 7.0));
    EXPECT_EQ(EdgeInsetsDirectional(val5, 0.0, 0.0, 0.0), EdgeInsetsDirectional(val5, 0.0, 0.0, 0.0));
    EXPECT_NE(true, EdgeInsets(5.0, 0.0, 0.0, 0.0) == EdgeInsetsDirectional(5.0, 0.0, 0.0, 0.0));
    EXPECT_NE(true, EdgeInsetsDirectional(5.0, 0.0, 0.0, 0.0) == EdgeInsets(5.0, 0.0, 0.0, 0.0));
    EXPECT_EQ(EdgeInsets(val5, 0.0, 0.0, 0.0), EdgeInsets(val5, 0.0, 0.0, 0.0));
    EXPECT_EQ(EdgeInsetsDirectional(0.0, 0.0, val5, 0.0), EdgeInsetsDirectional(0.0, 0.0, val5, 0.0));
    EXPECT_NE(true, EdgeInsets(0.0, 0.0, 5.0, 0.0) == EdgeInsetsDirectional(0.0, 0.0, 5.0, 0.0));
    EXPECT_NE(true, EdgeInsetsDirectional(0.0, 0.0, 5.0, 0.0) == EdgeInsets(0.0, 0.0, 5.0, 0.0));
    EXPECT_EQ(EdgeInsets(0.0, 0.0, val5, 0.0), EdgeInsets(0.0, 0.0, val5, 0.0));
    EXPECT_EQ(*EdgeInsetsDirectional(0.0, 0.0, 5.0, 0.0).add(EdgeInsets(0.0, 0.0, 5.0, 0.0)), *EdgeInsetsDirectional(0.0, 0.0, 5.0, 0.0).add(EdgeInsets(0.0, 0.0, 5.0, 0.0)));
    EXPECT_NE(*EdgeInsetsDirectional(0.0, 0.0, 5.0, 0.0).add(EdgeInsets(0.0, 0.0, 5.0, 0.0)), *EdgeInsetsDirectional(0.0, 0.0, 5.0, 0.0).add(EdgeInsets(5.0, 0.0, 0.0, 0.0)));
    EXPECT_EQ(*EdgeInsetsDirectional(0.0, 1.0, 0.0, 0.0).add(EdgeInsets(0.0, 2.0, 0.0, 0.0)), EdgeInsetsDirectional(0.0, 3.0, 0.0, 0.0));
    EXPECT_EQ(*EdgeInsetsDirectional(0.0, 1.0, 0.0, 0.0).add(EdgeInsets(0.0, 2.0, 0.0, 0.0)), EdgeInsets(0.0, 3.0, 0.0, 0.0));
}

TEST(EdgeInsetsTest, CopyWith) {
    std::shared_ptr<EdgeInsets> sourceEdgeInsets = std::make_shared<EdgeInsets>(1.0, 2.0, 3.0, 4.0);
    EdgeInsets copy = sourceEdgeInsets->copyWith(5.0, 6.0, 3.0, 4.0);
    EXPECT_EQ(copy, EdgeInsets(5.0, 6.0, 3.0, 4.0));
}

TEST(EdgeInsetsGeometryTest, Lerp) {
    EXPECT_EQ(*EdgeInsetsGeometry::lerp(std::make_shared<EdgeInsetsDirectional>(10.0, 0.0, 0.0, 0.0), nullptr, 0.5), EdgeInsetsDirectional(5.0, 0.0, 0.0, 0.0));
    EXPECT_EQ(*EdgeInsetsGeometry::lerp(std::make_shared<EdgeInsetsDirectional>(0.0, 10.0, 0.0, 0.0), nullptr, 0.5), EdgeInsetsDirectional(0.0, 5.0, 0.0, 0.0));
    EXPECT_EQ(*EdgeInsetsGeometry::lerp(std::make_shared<EdgeInsetsDirectional>(0.0, 0.0, 10.0, 0.0), nullptr, 0.5), EdgeInsetsDirectional(0.0, 0.0, 5.0, 0.0));
    EXPECT_EQ(*EdgeInsetsGeometry::lerp(std::make_shared<EdgeInsetsDirectional>(0.0, 0.0, 0.0, 10.0), nullptr, 0.5), EdgeInsetsDirectional(0.0, 0.0, 0.0, 5.0));
    EXPECT_EQ(*EdgeInsetsGeometry::lerp(std::make_shared<EdgeInsetsDirectional>(0.0, 0.0, 0.0, 10.0), std::make_shared<EdgeInsetsDirectional>(0.0, 0.0, 0.0, 0.0), 0.5), EdgeInsetsDirectional(0.0, 0.0, 0.0, 5.0));
    EXPECT_EQ(*EdgeInsetsGeometry::lerp(std::make_shared<EdgeInsetsDirectional>(0.0, 0.0, 0.0, 10.0), std::make_shared<EdgeInsets>(0.0, 0.0, 0.0, 0.0), 0.5), EdgeInsetsDirectional(0.0, 0.0, 0.0, 5.0));
    EXPECT_EQ(*EdgeInsetsGeometry::lerp(std::make_shared<EdgeInsetsDirectional>(0.0, 0.0, 10.0, 0.0), std::make_shared<EdgeInsets>(20.0, 0.0, 0.0, 0.0), 0.5), *EdgeInsetsDirectional(0.0, 0.0, 5.0, 0.0).add(EdgeInsets(10.0, 0.0, 0.0, 0.0)));
    EXPECT_EQ(*EdgeInsetsGeometry::lerp(std::make_shared<EdgeInsetsDirectional>(0.0, 0.0, 0.0, 1.0), EdgeInsetsDirectional(1.0, 0.0, 0.0, 1.0).add(EdgeInsets(0.0, 0.0, 2.0, 0.0)), 0.5), *EdgeInsetsDirectional(0.5, 0.0, 0.0, 1.0).add(EdgeInsets(0.0, 0.0, 1.0, 0.0)));
        EXPECT_EQ(*EdgeInsetsGeometry::lerp(std::make_shared<EdgeInsets>(0.0, 0.0, 0.0, 1.0), EdgeInsetsDirectional(1.0, 0.0, 0.0, 1.0).add(EdgeInsets(0.0, 0.0, 2.0, 0.0)), 0.5), *EdgeInsetsDirectional(0.5, 0.0, 0.0, 1.0).add(EdgeInsets(0.0, 0.0, 1.0, 0.0)));
}

TEST(EdgeInsetsGeometryTest, LerpIdentical) {
    EXPECT_EQ(EdgeInsetsGeometry::lerp(nullptr, nullptr, 0), nullptr);
    std::shared_ptr<EdgeInsetsGeometry> insets = std::make_shared<EdgeInsets>(0.0);
    EXPECT_EQ(*EdgeInsetsGeometry::lerp(insets, insets, 0.5), *insets);
}

TEST(EdgeInsetsDirectionalTest, LerpIdentical) {
    EXPECT_EQ(EdgeInsetsDirectional::lerp(nullptr, nullptr, 0), nullptr);
    std::shared_ptr<EdgeInsetsDirectional> insets = std::make_shared<EdgeInsetsDirectional>(0.0);
    EXPECT_EQ(*EdgeInsetsDirectional::lerp(insets, insets, 0.5), *insets);
}

TEST(EdgeInsetsGeometryTest, LerpNormal) {
    std::shared_ptr<EdgeInsets> a = std::make_shared<EdgeInsets>(10.0);
    std::shared_ptr<EdgeInsets> b = std::make_shared<EdgeInsets>(20.0);
    EXPECT_EQ(*EdgeInsetsGeometry::lerp(a, b, 0.25), *(*a * 1.25));
    EXPECT_EQ(*EdgeInsetsGeometry::lerp(a, b, 0.25), *(*b * 0.625));
    EXPECT_EQ(*EdgeInsetsGeometry::lerp(a, b, 0.25), *(a->add(EdgeInsets(2.5))));
    EXPECT_EQ(*EdgeInsetsGeometry::lerp(a, b, 0.25), *(b->subtract(EdgeInsets(7.5))));

    EXPECT_EQ(EdgeInsetsGeometry::lerp(nullptr, nullptr, 0.25), nullptr);
    EXPECT_EQ(*EdgeInsetsGeometry::lerp(nullptr, b, 0.25), EdgeInsets(5.0));
    EXPECT_EQ(*EdgeInsetsGeometry::lerp(a, nullptr, 0.25), EdgeInsets(7.5));
}

TEST(EdgeInsetsGeometryTest, LerpDirectional) {
    std::shared_ptr<EdgeInsetsDirectional> a = std::make_shared<EdgeInsetsDirectional>(10.0, 0.0, 10.0, 0.0);
    std::shared_ptr<EdgeInsetsDirectional> b = std::make_shared<EdgeInsetsDirectional>(20.0, 0.0, 20.0, 0.0);
    EXPECT_EQ(*EdgeInsetsGeometry::lerp(a, b, 0.25), *(*a * 1.25));
    EXPECT_EQ(*EdgeInsetsGeometry::lerp(a, b, 0.25), *(*b * 0.625));
    EXPECT_EQ(*EdgeInsetsGeometry::lerp(a, b, 0.25), *a->add(EdgeInsetsDirectional(2.5, 0.0, 2.5, 0.0)));
    EXPECT_EQ(*EdgeInsetsGeometry::lerp(a, b, 0.25), *b->subtract(EdgeInsetsDirectional(7.5, 0.0, 7.5, 0.0)));

    EXPECT_EQ(EdgeInsetsGeometry::lerp(nullptr, nullptr, 0.25), nullptr);
    EXPECT_EQ(*EdgeInsetsGeometry::lerp(nullptr, b, 0.25), *(*b * 0.25));
    EXPECT_EQ(*EdgeInsetsGeometry::lerp(a, nullptr, 0.25), *(*a * 0.75));
}

TEST(EdgeInsetsGeometryTest, LerpMixed) {
    std::shared_ptr<EdgeInsetsGeometry> a = EdgeInsetsDirectional(10.0, 0.0, 10.0, 0.0).add(EdgeInsets(1.0));
    std::shared_ptr<EdgeInsetsGeometry> b = EdgeInsetsDirectional(20.0, 0.0, 20.0, 0.0).add(EdgeInsets(2.0));
    EXPECT_EQ(*EdgeInsetsGeometry::lerp(a, b, 0.25), *(*a * 1.25));
    EXPECT_EQ(*EdgeInsetsGeometry::lerp(a, b, 0.25), *(*b * 0.625));

    EXPECT_EQ(EdgeInsetsGeometry::lerp(nullptr, nullptr, 0.25), nullptr);
    EXPECT_EQ(*EdgeInsetsGeometry::lerp(nullptr, b, 0.25), *(*b * 0.25));
    EXPECT_EQ(*EdgeInsetsGeometry::lerp(a, nullptr, 0.25), *(*a * 0.75));
}

TEST(EdgeInsetsTest, Operators) {
    std::shared_ptr<EdgeInsets> a = std::make_shared<EdgeInsets>(1.0, 2.0, 3.0, 5.0);
    EXPECT_EQ(*a->operator*(2.0), EdgeInsets(2.0, 4.0, 6.0, 10.0));
    EXPECT_EQ(*a->operator/(2.0), EdgeInsets(0.5, 1.0, 1.5, 2.5));
    EXPECT_EQ(*a->operator%(2.0), EdgeInsets(1.0, 0.0, 1.0, 1.0));
    EXPECT_EQ(*a->operator/(2), EdgeInsets(0.0, 1.0, 1.0, 2.0));
    EXPECT_EQ(*a->add(*a), *(*a * 2.0));
    EXPECT_EQ(*a->operator-(*a), EdgeInsets(0.0));
    EXPECT_EQ(*a->add(*a), *(*a * 2.0));
    EXPECT_EQ(*a->subtract(*a), EdgeInsets(0.0));
}

TEST(EdgeInsetsDirectionalTest, Operators) {
    std::shared_ptr<EdgeInsetsDirectional> a = std::make_shared<EdgeInsetsDirectional>(1.0, 2.0, 3.0, 5.0);
    EXPECT_EQ(*a->operator*(2.0), EdgeInsetsDirectional(2.0, 4.0, 6.0, 10.0));
    EXPECT_EQ(*a->operator/(2.0), EdgeInsetsDirectional(0.5, 1.0, 1.5, 2.5));
    EXPECT_EQ(*a->operator%(2.0), EdgeInsetsDirectional(1.0, 0.0, 1.0, 1.0));
    EXPECT_EQ(*a->operator/(2), EdgeInsetsDirectional(0.0, 1.0, 1.0, 2.0));
    EXPECT_EQ(*a->operator+(*a), *(*a * 2.0));
    EXPECT_EQ(*a->operator-(*a), EdgeInsetsDirectional(0.0));
    EXPECT_EQ(*a->add(*a), *(*a * 2.0));
    EXPECT_EQ(*a->subtract(*a), EdgeInsetsDirectional(0.0));
}

TEST(EdgeInsetsGeometryTest, Operators) {
    std::shared_ptr<EdgeInsetsGeometry> a = EdgeInsetsDirectional(1.0, 2.0, 3.0, 5.0).add(EdgeInsets(0.0));
    EXPECT_NE(a, nullptr);
    EXPECT_EQ(*a->operator*(2.0), EdgeInsetsDirectional(2.0, 4.0, 6.0, 10.0));
    EXPECT_EQ(*a->operator/(2.0), EdgeInsetsDirectional(0.5, 1.0, 1.5, 2.5));
    EXPECT_EQ(*a->operator%(2.0), EdgeInsetsDirectional(1.0, 0.0, 1.0, 1.0));
    EXPECT_EQ(*a->operator/(2), EdgeInsetsDirectional(0.0, 1.0, 1.0, 2.0));
    EXPECT_EQ(*a->add(*a), *(*a * 2.0));
    EXPECT_EQ(*a->subtract(*a), EdgeInsetsDirectional(0.0));
    EXPECT_EQ(*a->subtract(*a), EdgeInsetsDirectional(0.0));
}

TEST(EdgeInsetsGeometryTest, ToString) {
    EXPECT_EQ(EdgeInsets(0.0).toString(), "EdgeInsets.zero");
    EXPECT_EQ(EdgeInsets(1.01, 1.01, 1.01, 1.01).toString(), "EdgeInsets.all(1.0)");
    EXPECT_EQ(EdgeInsetsDirectional(1.01, 1.01, 1.01, 1.01).toString(), "EdgeInsetsDirectional(1.0, 1.0, 1.0, 1.0)");
    EXPECT_EQ(EdgeInsetsDirectional(4.0, 0.0, 0.0, 0.0).add(EdgeInsets(0.0, 3.0, 0.0, 0.0))->toString(), "EdgeInsetsDirectional(4.0, 3.0, 0.0, 0.0)");
    EXPECT_EQ(EdgeInsetsDirectional(0.0, 4.0, 0.0, 0.0).add(EdgeInsets(0.0, 0.0, 3.0, 0.0))->toString(), "EdgeInsets(0.0, 4.0, 3.0, 0.0)");
    EXPECT_EQ(EdgeInsetsDirectional(4.0, 0.0, 0.0, 0.0).add(EdgeInsets(3.0, 0.0, 0.0, 0.0))->toString(), "EdgeInsets(3.0, 0.0, 0.0, 0.0) + EdgeInsetsDirectional(4.0, 0.0, 0.0, 0.0)");
}

TEST(EdgeInsetsDirectionalTest, CopyWith) {
    std::shared_ptr<EdgeInsetsDirectional> sourceEdgeInsets = std::make_shared<EdgeInsetsDirectional>(1.0, 2.0, 3.0, 4.0);
    EdgeInsetsDirectional copy = sourceEdgeInsets->copyWith(5.0, 6.0, 3.0, 4.0);
    EXPECT_EQ(copy, EdgeInsetsDirectional(5.0, 6.0, 3.0, 4.0));
}

} // namespace keels