#include "border_radius.h"
#include <gtest/gtest.h>

namespace keels {
TEST(BorderRadiusTest, ControlTest) {
    std::shared_ptr<BorderRadius> borderRadius;

    borderRadius = std::make_shared<BorderRadius>(Radius(5.0, 7.0));
    EXPECT_EQ(borderRadius->topLeft(), Radius(5.0, 7.0));
    EXPECT_EQ(borderRadius->topRight(), Radius(5.0, 7.0));
    EXPECT_EQ(borderRadius->bottomLeft(), Radius(5.0, 7.0));
    EXPECT_EQ(borderRadius->bottomRight(), Radius(5.0, 7.0));

    borderRadius = std::make_shared<BorderRadius>(Radius(3.0, 3.0));
    EXPECT_EQ(borderRadius->topLeft(), Radius(3.0, 3.0));
    EXPECT_EQ(borderRadius->topRight(), Radius(3.0, 3.0));
    EXPECT_EQ(borderRadius->bottomLeft(), Radius(3.0, 3.0));
    EXPECT_EQ(borderRadius->bottomRight(), Radius(3.0, 3.0));

    const Radius radius1(89.0, 87.0);
    const Radius radius2(103.0, 107.0);

    borderRadius = std::make_shared<BorderRadius>(radius1, radius1, radius2, radius2);
    EXPECT_EQ(borderRadius->topLeft(), radius1);
    EXPECT_EQ(borderRadius->topRight(), radius1);
    EXPECT_EQ(borderRadius->bottomLeft(), radius2);
    EXPECT_EQ(borderRadius->bottomRight(), radius2);

    borderRadius = std::make_shared<BorderRadius>(radius1, radius2, radius1, radius2);
    EXPECT_EQ(borderRadius->topLeft(), radius1);
    EXPECT_EQ(borderRadius->topRight(), radius2);
    EXPECT_EQ(borderRadius->bottomLeft(), radius1);
    EXPECT_EQ(borderRadius->bottomRight(), radius2);

    borderRadius = std::make_shared<BorderRadius>(Radius());
    EXPECT_EQ(borderRadius->topLeft(), Radius());
    EXPECT_EQ(borderRadius->topRight(), Radius());
    EXPECT_EQ(borderRadius->bottomLeft(), Radius());
    EXPECT_EQ(borderRadius->bottomRight(), Radius());

    borderRadius = std::make_shared<BorderRadius>(Radius(), radius1, Radius(), radius2);
    EXPECT_EQ(borderRadius->topLeft(), Radius());
    EXPECT_EQ(borderRadius->topRight(), radius1);
    EXPECT_EQ(borderRadius->bottomLeft(), Radius());
    EXPECT_EQ(borderRadius->bottomRight(), radius2);

    BorderRadius a(Radius(1.0, 2.0));
    BorderRadius b(Radius(3.0, 5.0));
    auto c = std::static_pointer_cast<BorderRadius>(a.subtract(b));
    EXPECT_EQ(c->topLeft(), Radius(-2.0, -3.0));
    EXPECT_EQ(c->topRight(), Radius(-2.0, -3.0));
    EXPECT_EQ(c->bottomLeft(), Radius(-2.0, -3.0));
    EXPECT_EQ(c->bottomRight(), Radius(-2.0, -3.0));

    auto d = std::static_pointer_cast<BorderRadius>(a.add(b));
    EXPECT_EQ(d->topLeft(), Radius(4.0, 7.0));
    EXPECT_EQ(d->topRight(), Radius(4.0, 7.0));
    EXPECT_EQ(d->bottomLeft(), Radius(4.0, 7.0));
    EXPECT_EQ(d->bottomRight(), Radius(4.0, 7.0));

    auto e = std::static_pointer_cast<BorderRadius>(a.operator-());
    EXPECT_EQ(e->topLeft(), Radius(-1.0, -2.0));
    EXPECT_EQ(e->topRight(), Radius(-1.0, -2.0));
    EXPECT_EQ(e->bottomLeft(), Radius(-1.0, -2.0));
    EXPECT_EQ(e->bottomRight(), Radius(-1.0, -2.0));

    auto f = std::static_pointer_cast<BorderRadius>(a.operator*(2.0));
    EXPECT_EQ(f->topLeft(), Radius(2.0, 4.0));
    EXPECT_EQ(f->topRight(), Radius(2.0, 4.0));
    EXPECT_EQ(f->bottomLeft(), Radius(2.0, 4.0));
    EXPECT_EQ(f->bottomRight(), Radius(2.0, 4.0));

    auto g = std::static_pointer_cast<BorderRadius>(a.operator/(2.0));
    EXPECT_EQ(g->topLeft(), Radius(0.5, 1.0));
    EXPECT_EQ(g->topRight(), Radius(0.5, 1.0));
    EXPECT_EQ(g->bottomLeft(), Radius(0.5, 1.0));
    EXPECT_EQ(g->bottomRight(), Radius(0.5, 1.0));

    auto h = std::static_pointer_cast<BorderRadius>(a.floorDiv(2.0));
    EXPECT_EQ(h->topLeft(), Radius(0.0, 1.0));
    EXPECT_EQ(h->topRight(), Radius(0.0, 1.0));
    EXPECT_EQ(h->bottomLeft(), Radius(0.0, 1.0));
    EXPECT_EQ(h->bottomRight(), Radius(0.0, 1.0));

    auto i = std::static_pointer_cast<BorderRadius>(a.operator%(2.0));
    EXPECT_EQ(i->topLeft(), Radius(1.0, 0.0));
    EXPECT_EQ(i->topRight(), Radius(1.0, 0.0));
    EXPECT_EQ(i->bottomLeft(), Radius(1.0, 0.0));
    EXPECT_EQ(i->bottomRight(), Radius(1.0, 0.0));
}

TEST(BorderRadiusDirectionalTest, ControlTest) {
    std::shared_ptr<BorderRadiusDirectional> borderRadius;

    borderRadius = std::make_shared<BorderRadiusDirectional>(Radius(5.0, 7.0));
    EXPECT_EQ(borderRadius->topStart(), Radius(5.0, 7.0));
    EXPECT_EQ(borderRadius->topEnd(), Radius(5.0, 7.0));
    EXPECT_EQ(borderRadius->bottomStart(), Radius(5.0, 7.0));
    EXPECT_EQ(borderRadius->bottomEnd(), Radius(5.0, 7.0));

    borderRadius = std::make_shared<BorderRadiusDirectional>(Radius(3.0, 3.0));
    EXPECT_EQ(borderRadius->topStart(), Radius(3.0, 3.0));
    EXPECT_EQ(borderRadius->topEnd(), Radius(3.0, 3.0));
    EXPECT_EQ(borderRadius->bottomStart(), Radius(3.0, 3.0));
    EXPECT_EQ(borderRadius->bottomEnd(), Radius(3.0, 3.0));

    const Radius radius1(89.0, 87.0);
    const Radius radius2(103.0, 107.0);

    borderRadius = std::make_shared<BorderRadiusDirectional>(radius1, radius1, radius2, radius2);
    EXPECT_EQ(borderRadius->topStart(), radius1);
    EXPECT_EQ(borderRadius->topEnd(), radius1);
    EXPECT_EQ(borderRadius->bottomStart(), radius2);
    EXPECT_EQ(borderRadius->bottomEnd(), radius2);

    borderRadius = std::make_shared<BorderRadiusDirectional>(radius1, radius2, radius1, radius2);
    EXPECT_EQ(borderRadius->topStart(), radius1);
    EXPECT_EQ(borderRadius->topEnd(), radius2);
    EXPECT_EQ(borderRadius->bottomStart(), radius1);
    EXPECT_EQ(borderRadius->bottomEnd(), radius2);

    borderRadius = std::make_shared<BorderRadiusDirectional>(Radius());
    EXPECT_EQ(borderRadius->topStart(), Radius());
    EXPECT_EQ(borderRadius->topEnd(), Radius());
    EXPECT_EQ(borderRadius->bottomStart(), Radius());
    EXPECT_EQ(borderRadius->bottomEnd(), Radius());

    borderRadius = std::make_shared<BorderRadiusDirectional>(Radius(), radius1, Radius(), radius2);
    EXPECT_EQ(borderRadius->topStart(), Radius());
    EXPECT_EQ(borderRadius->topEnd(), radius1);
    EXPECT_EQ(borderRadius->bottomStart(), Radius());
    EXPECT_EQ(borderRadius->bottomEnd(), radius2);

    BorderRadiusDirectional a(Radius(1.0, 2.0));
    BorderRadiusDirectional b(Radius(3.0, 5.0));
    auto c = std::static_pointer_cast<BorderRadiusDirectional>(a.subtract(b));
    EXPECT_EQ(c->topStart(), Radius(-2.0, -3.0));
    EXPECT_EQ(c->topEnd(), Radius(-2.0, -3.0));
    EXPECT_EQ(c->bottomStart(), Radius(-2.0, -3.0));
    EXPECT_EQ(c->bottomEnd(), Radius(-2.0, -3.0));

    auto d = std::static_pointer_cast<BorderRadiusDirectional>(a.add(b));
    EXPECT_EQ(d->topStart(), Radius(4.0, 7.0));
    EXPECT_EQ(d->topEnd(), Radius(4.0, 7.0));
    EXPECT_EQ(d->bottomStart(), Radius(4.0, 7.0));
    EXPECT_EQ(d->bottomEnd(), Radius(4.0, 7.0));

    auto e = std::static_pointer_cast<BorderRadiusDirectional>(a.operator-());
    EXPECT_EQ(e->topStart(), Radius(-1.0, -2.0));
    EXPECT_EQ(e->topEnd(), Radius(-1.0, -2.0));
    EXPECT_EQ(e->bottomStart(), Radius(-1.0, -2.0));
    EXPECT_EQ(e->bottomEnd(), Radius(-1.0, -2.0));

    auto f = std::static_pointer_cast<BorderRadiusDirectional>(a.operator*(2.0));
    EXPECT_EQ(f->topStart(), Radius(2.0, 4.0));
    EXPECT_EQ(f->topEnd(), Radius(2.0, 4.0));
    EXPECT_EQ(f->bottomStart(), Radius(2.0, 4.0));
    EXPECT_EQ(f->bottomEnd(), Radius(2.0, 4.0));

    auto g = std::static_pointer_cast<BorderRadiusDirectional>(a.operator/(2.0));
    EXPECT_EQ(g->topStart(), Radius(0.5, 1.0));
    EXPECT_EQ(g->topEnd(), Radius(0.5, 1.0));
    EXPECT_EQ(g->bottomStart(), Radius(0.5, 1.0));
    EXPECT_EQ(g->bottomEnd(), Radius(0.5, 1.0));

    auto h = std::static_pointer_cast<BorderRadiusDirectional>(a.floorDiv(2.0));
    EXPECT_EQ(h->topStart(), Radius(0.0, 1.0));
    EXPECT_EQ(h->topEnd(), Radius(0.0, 1.0));
    EXPECT_EQ(h->bottomStart(), Radius(0.0, 1.0));
    EXPECT_EQ(h->bottomEnd(), Radius(0.0, 1.0));

    auto i = std::static_pointer_cast<BorderRadiusDirectional>(a.operator%(2.0));
    EXPECT_EQ(i->topStart(), Radius(1.0, 0.0));
    EXPECT_EQ(i->topEnd(), Radius(1.0, 0.0));
    EXPECT_EQ(i->bottomStart(), Radius(1.0, 0.0));
    EXPECT_EQ(i->bottomEnd(), Radius(1.0, 0.0));
}

TEST(BorderRadiusTest, Lerp) {
    BorderRadius a(Radius(10.0, 20.0), Radius(30.0, 40.0), Radius(50.0, 60.0), Radius());
    BorderRadius b(Radius(), Radius(100.0, 110.0), Radius(120.0, 130.0), Radius(140.0, 150.0));
    BorderRadius ltr(Radius(5.0, 10.0), Radius(65.0, 75.0), Radius(85.0, 95.0), Radius(70.0, 75.0));
    BorderRadius rtl(Radius(5.0, 10.0), Radius(65.0, 75.0), Radius(85.0, 95.0), Radius(70.0, 75.0));
    EXPECT_EQ(*std::static_pointer_cast<BorderRadius>(BorderRadiusGeometry::lerp(std::make_shared<BorderRadius>(a), std::make_shared<BorderRadius>(b), 0.5)->resolve(TextDirection::LTR)), ltr);
    EXPECT_EQ(*std::static_pointer_cast<BorderRadius>(BorderRadiusGeometry::lerp(std::make_shared<BorderRadius>(a), std::make_shared<BorderRadius>(b), 0.5)->resolve(TextDirection::RTL)), rtl);
    EXPECT_EQ(*std::static_pointer_cast<BorderRadius>(BorderRadiusGeometry::lerp(std::make_shared<BorderRadius>(a), std::make_shared<BorderRadius>(b), 0.0)->resolve(TextDirection::LTR)), a);
    EXPECT_EQ(*std::static_pointer_cast<BorderRadius>(BorderRadiusGeometry::lerp(std::make_shared<BorderRadius>(a), std::make_shared<BorderRadius>(b), 1.0)->resolve(TextDirection::RTL)), *std::static_pointer_cast<BorderRadius>(b.resolve(TextDirection::RTL)));
}

TEST(BorderRadiusTest, LerpIdentical) {
    EXPECT_EQ(BorderRadiusGeometry::lerp(nullptr, nullptr, 0), nullptr);
    BorderRadius border((Radius()));
    EXPECT_TRUE(*BorderRadiusGeometry::lerp(std::make_shared<BorderRadius>(border), std::make_shared<BorderRadius>(border), 0.5) == border);
}

TEST(BorderRadiusTest, LerpCrazy) {
    BorderRadius a(Radius(10.0, 20.0), Radius(30.0, 40.0), Radius(50.0, 60.0), Radius());
    BorderRadius b(Radius(), Radius(100.0, 110.0), Radius(120.0, 130.0), Radius(140.0, 150.0));
    BorderRadius c(Radius(5.0, 10.0), Radius(65.0, 75.0), Radius(85.0, 95.0), Radius(70.0, 75.0));
    EXPECT_EQ(*std::static_pointer_cast<BorderRadius>(BorderRadiusGeometry::lerp(std::make_shared<BorderRadius>(a), std::make_shared<BorderRadius>(b), 0.5)), c);
}

TEST(BorderRadiusDirectionalTest, Lerp) {
    BorderRadiusDirectional a(Radius(10.0, 20.0), Radius(30.0, 40.0), Radius(50.0, 60.0), Radius());
    BorderRadiusDirectional b(Radius(), Radius(100.0, 110.0), Radius(120.0, 130.0), Radius(140.0, 150.0));
    BorderRadiusDirectional c(Radius(5.0, 10.0), Radius(65.0, 75.0), Radius(85.0, 95.0), Radius(70.0, 75.0));
    EXPECT_EQ(*std::static_pointer_cast<BorderRadiusDirectional>(BorderRadiusGeometry::lerp(std::make_shared<BorderRadiusDirectional>(a), std::make_shared<BorderRadiusDirectional>(b), 0.5)), c);
}

TEST(BorderRadiusDirectionalTest, LerpIdentical) {
    EXPECT_EQ(BorderRadiusGeometry::lerp(nullptr, nullptr, 0), nullptr);
    BorderRadiusDirectional border((Radius()));
    EXPECT_TRUE(*BorderRadiusGeometry::lerp(std::make_shared<BorderRadiusDirectional>(border), std::make_shared<BorderRadiusDirectional>(border), 0.5) == border);
}

TEST(BorderRadiusDirectionalTest, LerpCrazy) {
    BorderRadiusDirectional a(Radius(10.0, 20.0), Radius(30.0, 40.0), Radius(50.0, 60.0), Radius());
    BorderRadiusDirectional b(Radius(), Radius(100.0, 110.0), Radius(120.0, 130.0), Radius(140.0, 150.0));
    BorderRadiusDirectional c(Radius(5.0, 10.0), Radius(65.0, 75.0), Radius(85.0, 95.0), Radius(70.0, 75.0));
    EXPECT_EQ(*std::static_pointer_cast<BorderRadiusDirectional>(BorderRadiusGeometry::lerp(std::make_shared<BorderRadiusDirectional>(a), std::make_shared<BorderRadiusDirectional>(b), 0.5)), c);
}

TEST(BorderRadiusGeometryTest, Subtract) {
    BorderRadius a(Radius(10.0, 20.0), Radius(30.0, 40.0), Radius(50.0, 60.0), Radius());
    BorderRadiusDirectional b(Radius(), Radius(100.0, 110.0), Radius(120.0, 130.0), Radius(140.0, 150.0));
    BorderRadius ltr(Radius(10.0, 20.0) - Radius(), Radius(30.0, 40.0) - Radius(100.0, 110.0), Radius(50.0, 60.0) - Radius(120.0, 130.0), Radius() - Radius(140.0, 150.0));
    BorderRadius rtl(Radius(10.0, 20.0) - Radius(100.0, 110.0), Radius(30.0, 40.0) - Radius(), Radius(50.0, 60.0) - Radius(140.0, 150.0), Radius() - Radius(120.0, 130.0));
    auto res = std::static_pointer_cast<BorderRadius>(a.subtract(b)->resolve(TextDirection::LTR));
    EXPECT_EQ(*res, ltr);
    EXPECT_EQ(*std::static_pointer_cast<BorderRadius>(a.subtract(b)->resolve(TextDirection::RTL)), rtl);
}

TEST(BorderRadiusGeometryTest, Add) {
    BorderRadius a(Radius(10.0, 20.0), Radius(30.0, 40.0), Radius(50.0, 60.0), Radius());
    BorderRadiusDirectional b(Radius(), Radius(100.0, 110.0), Radius(120.0, 130.0), Radius(140.0, 150.0));
    BorderRadius ltr(Radius(10.0, 20.0) + Radius(), Radius(30.0, 40.0) + Radius(100.0, 110.0), Radius(50.0, 60.0) + Radius(120.0, 130.0), Radius() + Radius(140.0, 150.0));
    BorderRadius rtl(Radius(10.0, 20.0) + Radius(100.0, 110.0), Radius(30.0, 40.0) + Radius(), Radius(50.0, 60.0) + Radius(140.0, 150.0), Radius() + Radius(120.0, 130.0));
    EXPECT_EQ(*std::static_pointer_cast<BorderRadius>(a.add(b)->resolve(TextDirection::LTR)), ltr);
    EXPECT_EQ(*std::static_pointer_cast<BorderRadius>(a.add(b)->resolve(TextDirection::RTL)), rtl);
}

TEST(BorderRadiusGeometryTest, AddAndMultiply) {
    BorderRadius a(Radius(10.0, 20.0), Radius(30.0, 40.0), Radius(50.0, 60.0), Radius());
    BorderRadiusDirectional b(Radius(), Radius(100.0, 110.0), Radius(120.0, 130.0), Radius(140.0, 150.0));
    BorderRadius ltr((Radius(10.0, 20.0) + Radius()) / 2.0, (Radius(30.0, 40.0) + Radius(100.0, 110.0)) / 2.0, (Radius(50.0, 60.0) + Radius(120.0, 130.0)) / 2.0, (Radius() + Radius(140.0, 150.0)) / 2.0);
    BorderRadius rtl((Radius(10.0, 20.0) + Radius(100.0, 110.0)) / 2.0, (Radius(30.0, 40.0) + Radius()) / 2.0, (Radius(50.0, 60.0) + Radius(140.0, 150.0)) / 2.0, (Radius() + Radius(120.0, 130.0)) / 2.0);
    EXPECT_EQ(*std::static_pointer_cast<BorderRadius>((a.add(b)->operator*(0.5))->resolve(TextDirection::LTR)), ltr);
    EXPECT_EQ(*std::static_pointer_cast<BorderRadius>((a.add(b)->operator*(0.5))->resolve(TextDirection::RTL)), rtl);
}

TEST(BorderRadiusGeometryTest, AddAndSubtract) {
    BorderRadius a(Radius(300.0, 500.0), Radius(), Radius(), Radius());
    BorderRadiusDirectional b(Radius(), Radius(30.0, 50.0), Radius(), Radius());
    BorderRadius c(Radius(), Radius(), Radius(3.0, 5.0), Radius());

    BorderRadius ltr(Radius(300.0, 500.0), Radius(30.0, 50.0), Radius(-3.0, -5.0), Radius());
    BorderRadius rtl(Radius(330.0, 550.0), Radius(), Radius(-3.0, -5.0), Radius());
    EXPECT_EQ(*std::static_pointer_cast<BorderRadius>(a.add(*b.subtract(c))->resolve(TextDirection::LTR)), ltr);
    EXPECT_EQ(*std::static_pointer_cast<BorderRadius>(a.add(*b.subtract(c))->resolve(TextDirection::RTL)), rtl);
}

TEST(BorderRadiusGeometryTest, AddAndSubtractMore) {
    BorderRadius a(Radius(300.0, 300.0), Radius(500.0, 500.0), Radius(700.0, 700.0), Radius(900.0, 900.0));
    BorderRadiusDirectional b(Radius(30.0, 30.0), Radius(50.0, 50.0), Radius(70.0, 70.0), Radius(90.0, 90.0));
    BorderRadius c(Radius(3.0, 3.0), Radius(5.0, 5.0), Radius(7.0, 7.0), Radius(9.0, 9.0));

    BorderRadius ltr(Radius(327.0, 327.0), Radius(545.0, 545.0), Radius(763.0, 763.0), Radius(981.0, 981.0));
    BorderRadius rtl(Radius(347.0, 347.0), Radius(525.0, 525.0), Radius(783.0, 783.0), Radius(961.0, 961.0));
    EXPECT_EQ(*std::static_pointer_cast<BorderRadius>(a.add(*b.subtract(c))->resolve(TextDirection::LTR)), ltr);
    EXPECT_EQ(*std::static_pointer_cast<BorderRadius>(a.add(*b.subtract(c))->resolve(TextDirection::RTL)), rtl);
}

TEST(BorderRadiusGeometryTest, Operators) {
    BorderRadius a(Radius(10.0, 20.0), Radius(30.0, 40.0), Radius(50.0, 60.0), Radius());
    BorderRadiusDirectional b(Radius(), Radius(100.0, 110.0), Radius(120.0, 130.0), Radius(140.0, 150.0));

    BorderRadius ltr(Radius(5.0, 10.0), Radius(65.0, 75.0), Radius(85.0, 95.0), Radius(70.0, 75.0));
    BorderRadius rtl(Radius(55.0, 65.0), Radius(15.0, 20.0), Radius(95.0, 105.0), Radius(60.0, 65.0));
    EXPECT_EQ(*std::static_pointer_cast<BorderRadius>((a.add(*b.subtract(a)->operator*(0.5)))->resolve(TextDirection::LTR)), ltr);
    EXPECT_EQ(*std::static_pointer_cast<BorderRadius>((a.add(*b.subtract(a)->operator*(0.5)))->resolve(TextDirection::RTL)), rtl);
    EXPECT_EQ(*std::static_pointer_cast<BorderRadius>((a.add(*b.subtract(a)->operator*(0.0)))->resolve(TextDirection::LTR)), a);
    EXPECT_EQ(*std::static_pointer_cast<BorderRadius>((a.add(*b.subtract(a)->operator*(1.0)))->resolve(TextDirection::RTL)), *std::static_pointer_cast<BorderRadius>(b.resolve(TextDirection::RTL)));
}

TEST(BorderRadiusTest, CopyWithMergeBasics) {
    BorderRadius firstRadius(Radius(5.0, 5.0));
    BorderRadius secondRadius = firstRadius;
    EXPECT_EQ(firstRadius, secondRadius);
    EXPECT_EQ(firstRadius.hashCode(), secondRadius.hashCode());
}

TEST(BorderRadiusTest, CopyWithParameters) {
    Radius radius(10.0, 10.0);
    BorderRadius borderRadius(radius);
    EXPECT_EQ(borderRadius.copyWith(Radius(), Radius(), Radius(), Radius()).topLeft(), Radius());
    EXPECT_EQ(borderRadius.copyWith(Radius(), Radius(), Radius(), Radius()).copyWith(radius, radius, radius, radius), borderRadius);
    EXPECT_EQ(borderRadius.copyWith(Radius(), radius, Radius(), Radius()).topRight(), radius);
    EXPECT_EQ(borderRadius.copyWith(Radius(), radius, Radius(), Radius()).copyWith(radius, radius, radius, radius), borderRadius);
    EXPECT_EQ(borderRadius.copyWith(Radius(), Radius(), radius, Radius()).bottomLeft(), radius);
    EXPECT_EQ(borderRadius.copyWith(Radius(), Radius(), radius, Radius()).copyWith(radius, radius, radius, radius), borderRadius);
    EXPECT_EQ(borderRadius.copyWith(Radius(), Radius(), Radius(), radius).bottomRight(), radius);
    EXPECT_EQ(borderRadius.copyWith(Radius(), Radius(), Radius(), radius).copyWith(radius, radius, radius, radius), borderRadius);
}
}  // namespace keels