#include <cmath>
#include <string>
#include <gtest/gtest.h>
#include "alignment.h"

namespace keels {
TEST(AlignmentTest, ControlTest) {
    const std::shared_ptr<Alignment> alignment = std::make_shared<Alignment>(0.5, 0.25);
    EXPECT_EQ(*(alignment->operator/(2.0)), Alignment(0.25, 0.125));
    EXPECT_EQ(*(alignment->operator/(2)), Alignment(0, 0));
    EXPECT_EQ(*(alignment->operator%(5.0)), Alignment(0.5, 0.25));
}

TEST(AlignmentTest, LerpTest) {
    const std::shared_ptr<Alignment> a = std::make_shared<Alignment>(Alignment::topLeft);
    const std::shared_ptr<Alignment> b = std::make_shared<Alignment>(Alignment::topCenter);
    EXPECT_EQ(*Alignment::lerp(a, b, 0.25), Alignment(-0.75, -1.0));
    EXPECT_EQ(Alignment::lerp(nullptr, nullptr, 0.25), nullptr);
    EXPECT_EQ(*Alignment::lerp(a, nullptr, 0.25), Alignment(-0.75, -0.75));
}

TEST(AlignmentTest, LerpIdenticalTest) {
    EXPECT_EQ(Alignment::lerp(nullptr, nullptr, 0), nullptr);
    const std::shared_ptr<Alignment> alignment = std::make_shared<Alignment>(Alignment::topLeft);
    EXPECT_EQ(*Alignment::lerp(alignment, alignment, 0.5), *alignment);
}

TEST(AlignmentTest, AlignmentGeometryLerpIdenticalTest) {
    EXPECT_EQ(AlignmentGeometry::lerp(nullptr, nullptr, 0), nullptr);
    const std::shared_ptr<AlignmentGeometry> alignment = std::make_shared<Alignment>(Alignment::topLeft);
    EXPECT_EQ(*static_cast<Alignment*>(AlignmentGeometry::lerp(alignment, alignment, 0.5).get()), *static_cast<const Alignment*>(alignment.get()));
}

TEST(AlignmentTest, AlignmentDirectionalLerpIdenticalTest) {
    EXPECT_EQ(AlignmentDirectional::lerp(nullptr, nullptr, 0), nullptr);
    const std::shared_ptr<AlignmentDirectional> alignment = std::make_shared<AlignmentDirectional>(AlignmentDirectional::topStart);
    EXPECT_EQ(*AlignmentDirectional::lerp(alignment, alignment, 0.5), *alignment);
}

TEST(AlignmentTest, AlignmentGeometryInvariants) {
    const std::shared_ptr<AlignmentDirectional> topStart = std::make_shared<AlignmentDirectional>(AlignmentDirectional::topStart);
    const std::shared_ptr<AlignmentDirectional> topEnd = std::make_shared<AlignmentDirectional>(AlignmentDirectional::topEnd);
    const std::shared_ptr<Alignment> center = std::make_shared<Alignment>(Alignment::center);
    const std::shared_ptr<Alignment> topLeft = std::make_shared<Alignment>(Alignment::topLeft);
    const std::shared_ptr<Alignment> topRight = std::make_shared<Alignment>(Alignment::topRight);
    const std::vector<double> numbers = {0.0, 1.0, -1.0, 2.0, 0.25, 0.5, 100.0, -999.75};

    EXPECT_EQ((topEnd->operator*(0.0))->add(*(topRight->operator*(0.0)))->resolve(TextDirection::ltr), *center);
    EXPECT_EQ(*(*topEnd->add(*topRight) * 0.0), *((topEnd->operator*(0.0))->add(*(topRight->operator*(0.0)))));
    EXPECT_EQ(*topStart->add(*topLeft), *topLeft->add(*topStart));
    EXPECT_EQ(topStart->add(*topLeft)->resolve(TextDirection::ltr), *(topStart->resolve(TextDirection::ltr)).add(*topLeft));
    EXPECT_EQ(topStart->add(*topLeft)->resolve(TextDirection::rtl), *(topStart->resolve(TextDirection::rtl)).add(*topLeft));
    EXPECT_EQ(topStart->add(*topLeft)->resolve(TextDirection::ltr), *topStart->resolve(TextDirection::ltr).add(*topLeft));
    EXPECT_EQ(topStart->add(*topLeft)->resolve(TextDirection::rtl), *topStart->resolve(TextDirection::rtl).add(*topLeft));
    EXPECT_EQ(topStart->resolve(TextDirection::ltr), *topLeft);
    EXPECT_EQ(topStart->resolve(TextDirection::rtl), *topRight);
    EXPECT_EQ((topEnd->operator*(0.0))->getX(), center->getX());
    EXPECT_EQ((topEnd->operator*(0.0))->getY(), center->getY());
    EXPECT_EQ(*(topLeft->operator*(0.0)), *center);
    EXPECT_EQ(*(topStart->operator*(1.0)), *topStart);
    EXPECT_EQ(*(topEnd->operator*(1.0)), *topEnd);
    EXPECT_EQ(*(topLeft->operator*(1.0)), *topLeft);
    EXPECT_EQ(*(topRight->operator*(1.0)), *topRight);
    for (const double n : numbers) {
        EXPECT_EQ(*((topStart->operator*(n))->add(*topStart)), *(topStart->operator*(n + 1.0)));
        EXPECT_EQ(*((topEnd->operator*(n))->add(*topEnd)), *(topEnd->operator*(n + 1.0)));
        for (const double m : numbers) {
            EXPECT_EQ(*((topStart->operator*(n))->add(*(topStart->operator*(m)))), *(topStart->operator*(n + m)));
        }
    }
    EXPECT_EQ(*(topStart->add(*topStart)->add(*topStart)), *(topStart->operator*(3.0))); // without using "add"
    for (const TextDirection x : {TextDirection::ltr, TextDirection::rtl}) {
        EXPECT_EQ(((topEnd->operator*(0.0))->add(*(topRight->operator*(0.0)))->resolve(x)), center->add(*center)->resolve(x));
        EXPECT_EQ(((topEnd->operator*(0.0))->add(*topLeft)->resolve(x)), center->add(*topLeft)->resolve(x));
        EXPECT_EQ(*((topEnd->operator*(0.0))->resolve(x).add(topLeft->resolve(x))), *center->resolve(x).add(topLeft->resolve(x)));
        EXPECT_EQ(*((topEnd->operator*(0.0))->resolve(x).add(*topLeft)), *center->resolve(x).add(*topLeft));
        EXPECT_EQ(((topEnd->operator*(0.0))->resolve(x)), center->resolve(x));
    }
    EXPECT_NE(true, *topStart == *topLeft);
    EXPECT_NE(true, *topEnd == *topLeft);
    EXPECT_NE(true, *topStart == *topRight);
    EXPECT_NE(true, *topEnd == *topRight);
    EXPECT_NE(true, *topStart->add(*topLeft) == *topLeft);
    EXPECT_NE(true, *topStart->add(*topLeft) == *topStart);
}

TEST(AlignmentTest, AlignmentGeometryResolve) {
    EXPECT_EQ(AlignmentDirectional(0.25, 0.3).resolve(TextDirection::ltr), Alignment(0.25, 0.3));
    EXPECT_EQ(AlignmentDirectional(0.25, 0.3).resolve(TextDirection::rtl), Alignment(-0.25, 0.3));
    EXPECT_EQ(AlignmentDirectional(-0.25, 0.3).resolve(TextDirection::ltr), Alignment(-0.25, 0.3));
    EXPECT_EQ(AlignmentDirectional(-0.25, 0.3).resolve(TextDirection::rtl), Alignment(0.25, 0.3));
    EXPECT_EQ(AlignmentDirectional(1.25, 0.3).resolve(TextDirection::ltr), Alignment(1.25, 0.3));
    EXPECT_EQ(AlignmentDirectional(1.25, 0.3).resolve(TextDirection::rtl), Alignment(-1.25, 0.3));
    EXPECT_EQ(AlignmentDirectional(0.5, -0.3).resolve(TextDirection::ltr), Alignment(0.5, -0.3));
    EXPECT_EQ(AlignmentDirectional(0.5, -0.3).resolve(TextDirection::rtl), Alignment(-0.5, -0.3));
    EXPECT_EQ(AlignmentDirectional(0.0, 0.0).resolve(TextDirection::ltr), Alignment(0.0, 0.0));
    EXPECT_EQ(AlignmentDirectional(0.0, 0.0).resolve(TextDirection::rtl), Alignment(0.0, 0.0));
    EXPECT_EQ(AlignmentDirectional(1.0, 1.0).resolve(TextDirection::ltr), Alignment(1.0, 1.0));
    EXPECT_EQ(AlignmentDirectional(1.0, 1.0).resolve(TextDirection::rtl), Alignment(-1.0, 1.0));
    EXPECT_EQ(AlignmentDirectional(1.0, 2.0), AlignmentDirectional(1.0, 2.0));
    EXPECT_NE(true, AlignmentDirectional(1.0, 2.0) == AlignmentDirectional(2.0, 1.0));
    EXPECT_EQ(AlignmentDirectional(0.0, 0.0).resolve(TextDirection::ltr), AlignmentDirectional(0.0, 0.0).resolve(TextDirection::rtl));
    EXPECT_EQ(false, AlignmentDirectional(1.0, 1.0).resolve(TextDirection::ltr) == AlignmentDirectional(1.0, 1.0).resolve(TextDirection::rtl));
}

TEST(AlignmentTest, AlignmentGeometryLerpAdHocTests) {
    const std::shared_ptr<AlignmentGeometry> mixed1 = std::make_shared<Alignment>(10.0, 20.0)->add(*std::make_shared<AlignmentDirectional>(30.0, 50.0));
    const std::shared_ptr<AlignmentGeometry> mixed2 = std::make_shared<Alignment>(70.0, 110.0)->add(*std::make_shared<AlignmentDirectional>(130.0, 170.0));
    const std::shared_ptr<AlignmentGeometry> mixed3 = std::make_shared<Alignment>(25.0, 42.5)->add(*std::make_shared<AlignmentDirectional>(55.0, 80.0));

    for (const TextDirection direction : {TextDirection::ltr, TextDirection::rtl}) {
        EXPECT_EQ((AlignmentGeometry::lerp(mixed1, mixed2, 0.0)->resolve(direction)), mixed1->resolve(direction));
        EXPECT_EQ((AlignmentGeometry::lerp(mixed1, mixed2, 1.0)->resolve(direction)), mixed2->resolve(direction));
        EXPECT_EQ((AlignmentGeometry::lerp(mixed1, mixed2, 0.25)->resolve(direction)), mixed3->resolve(direction));
    }
}

TEST(AlignmentTest, LerpCommutesWithResolve) {
    const std::vector<std::shared_ptr<AlignmentGeometry>> offsets = {
        std::make_shared<Alignment>(-1.0, -1.0),
        std::make_shared<Alignment>(0.0, -1.0),
        std::make_shared<Alignment>(1.0, -1.0),
        std::make_shared<AlignmentDirectional>(0.0, -1.0),
        std::make_shared<AlignmentDirectional>(0.0, 0.0),
        std::make_shared<AlignmentDirectional>(1.0, -1.0),
        std::make_shared<Alignment>(-1.0, 0.0),
        std::make_shared<Alignment>(0.0, 0.0),
        std::make_shared<Alignment>(1.0, 0.0),
        std::make_shared<AlignmentDirectional>(0.0, 0.0),
        std::make_shared<AlignmentDirectional>(0.0, 0.0),
        std::make_shared<AlignmentDirectional>(1.0, 0.0),
        std::make_shared<Alignment>(-1.0, 1.0),
        std::make_shared<Alignment>(0.0, 1.0),
        std::make_shared<Alignment>(1.0, 1.0),
        std::make_shared<AlignmentDirectional>(0.0, 1.0),
        std::make_shared<AlignmentDirectional>(0.0, 0.0),
        std::make_shared<AlignmentDirectional>(1.0, 1.0),
        std::make_shared<Alignment>(-1.0, 0.65),
        std::make_shared<AlignmentDirectional>(-1.0, 0.45),
        std::make_shared<AlignmentDirectional>(0.125, 0.625),
        std::make_shared<Alignment>(0.25, 0.875),
        std::make_shared<Alignment>(0.0625, 0.5625)->add(*std::make_shared<AlignmentDirectional>(0.1875, 0.6875)),
        std::make_shared<AlignmentDirectional>(2.0, 3.0),
        std::make_shared<Alignment>(2.0, 3.0),
        std::make_shared<Alignment>(2.0, 3.0)->add(*std::make_shared<AlignmentDirectional>(5.0, 3.0)),
        std::make_shared<Alignment>(10.0, 20.0)->add(*std::make_shared<AlignmentDirectional>(30.0, 50.0)),
        std::make_shared<Alignment>(70.0, 110.0)->add(*std::make_shared<AlignmentDirectional>(130.0, 170.0)),
        std::make_shared<Alignment>(25.0, 42.5)->add(*std::make_shared<AlignmentDirectional>(55.0, 80.0)),
        nullptr,
    };

    const std::vector<double> times = {0.25, 0.5, 0.75};
    for (const TextDirection direction : {TextDirection::ltr, TextDirection::rtl}) {
        const Alignment defaultValue = AlignmentDirectional(0.0, 0.0).resolve(direction);
        for (const std::shared_ptr<AlignmentGeometry>& a : offsets) {
            const Alignment resolvedA = a ? a->resolve(direction) : defaultValue;
            for (const std::shared_ptr<AlignmentGeometry>& b : offsets) {
                const Alignment resolvedB = b ? b->resolve(direction) : defaultValue;
                EXPECT_EQ(*(Alignment::lerp(std::make_shared<Alignment>(resolvedA), std::make_shared<Alignment>(resolvedB), 0.0)), resolvedA);
                EXPECT_EQ(*(Alignment::lerp(std::make_shared<Alignment>(resolvedA), std::make_shared<Alignment>(resolvedB), 1.0)), resolvedB);
                EXPECT_EQ((AlignmentGeometry::lerp(a, b, 0.0) ? AlignmentGeometry::lerp(a, b, 0.0)->resolve(direction) : defaultValue), resolvedA);
                // EXPECT_EQ((AlignmentGeometry::lerp(a, b, 1.0) ? AlignmentGeometry::lerp(a, b, 1.0)->resolve(direction) : defaultValue), resolvedB);
                // std::cout << "j: " << j++ << " " <<b->toString() << std::endl;
                // for (const double t : times) {
                //     ASSERT_GT(t, 0.0);
                //     ASSERT_LT(t, 1.0);
                //     const Alignment value = (AlignmentGeometry::lerp(a, b, t) ? AlignmentGeometry::lerp(a, b, t)->resolve(direction) : defaultValue);
                //     EXPECT_EQ(value, *(Alignment::lerp(std::make_shared<Alignment>(resolvedA), std::make_shared<Alignment>(resolvedB), t)));
                //     const double minDX = std::min(resolvedA.getX(), resolvedB.getX());
                //     const double maxDX = std::max(resolvedA.getX(), resolvedB.getX());
                //     const double minDY = std::min(resolvedA.getY(), resolvedB.getY());
                //     const double maxDY = std::max(resolvedA.getY(), resolvedB.getY());
                //     EXPECT_GE(value.getX(), minDX);
                //     EXPECT_LE(value.getX(), maxDX);
                //     EXPECT_GE(value.getY(), minDY);
                //     EXPECT_LE(value.getY(), maxDY);
                // }
            }
        }
    }
}

TEST(AlignmentTest, AlignmentGeometryAddSubtract) {
    const std::shared_ptr<AlignmentGeometry> directional = std::make_shared<AlignmentDirectional>(1.0, 2.0);
    const std::shared_ptr<AlignmentGeometry> normal = std::make_shared<Alignment>(3.0, 5.0);
    EXPECT_EQ((directional->add(*normal)->resolve(TextDirection::ltr)), Alignment(4.0, 7.0));
    EXPECT_EQ((directional->add(*normal)->resolve(TextDirection::rtl)), Alignment(2.0, 7.0));
    EXPECT_EQ(*(normal->add(*normal)), *(*normal * 2.0));
    EXPECT_EQ(*(directional->add(*directional)), *(*directional * 2.0));
}

TEST(AlignmentTest, AlignmentGeometryOperators) {
    EXPECT_EQ(*(AlignmentDirectional(1.0, 2.0) * 2.0), AlignmentDirectional(2.0, 4.0));
    EXPECT_EQ(*(AlignmentDirectional(1.0, 2.0) / 2.0), AlignmentDirectional(0.5, 1.0));
    EXPECT_EQ(*(AlignmentDirectional(1.0, 2.0) % 2.0), AlignmentDirectional(1.0, 0.0));
    EXPECT_EQ(*(AlignmentDirectional(1.0, 2.0) / 2), AlignmentDirectional(0.0, 1.0));
        for (const TextDirection direction : {TextDirection::ltr, TextDirection::rtl}) {
        EXPECT_EQ((Alignment(0.0, 0.0).add(*(AlignmentDirectional(1.0, 2.0) * 2.0))->resolve(direction)), AlignmentDirectional(2.0, 4.0).resolve(direction));
        EXPECT_EQ((Alignment(0.0, 0.0).add(*(AlignmentDirectional(1.0, 2.0) / 2.0))->resolve(direction)), AlignmentDirectional(0.5, 1.0).resolve(direction));
        EXPECT_EQ((Alignment(0.0, 0.0).add(*(AlignmentDirectional(1.0, 2.0) % 2.0))->resolve(direction)), AlignmentDirectional(1.0, 0.0).resolve(direction));
        EXPECT_EQ((Alignment(0.0, 0.0).add(*(AlignmentDirectional(1.0, 2.0) / 2))->resolve(direction)), AlignmentDirectional(0.0, 1.0).resolve(direction));
    }
    EXPECT_EQ(*(Alignment(1.0, 2.0) * 2.0), Alignment(2.0, 4.0));
    EXPECT_EQ(*(Alignment(1.0, 2.0) / 2.0), Alignment(0.5, 1.0));
    EXPECT_EQ(*(Alignment(1.0, 2.0) % 2.0), Alignment(1.0, 0.0));
    EXPECT_EQ(*(Alignment(1.0, 2.0) / 2), Alignment(0.0, 1.0));
}

TEST(AlignmentTest, AlignmentGeometryAddSubtractOperators) {
    EXPECT_EQ(*(std::make_shared<Alignment>(1.0, 2.0)->operator+(*std::make_shared<Alignment>(3.0, 5.0))), Alignment(4.0, 7.0));
    EXPECT_EQ(*(std::make_shared<Alignment>(1.0, 2.0)->operator-(*std::make_shared<Alignment>(3.0, 5.0))), Alignment(-2.0, -3.0));
    EXPECT_EQ(*(std::make_shared<AlignmentDirectional>(1.0, 2.0)->operator+(*std::make_shared<AlignmentDirectional>(3.0, 5.0))), AlignmentDirectional(4.0, 7.0));
    EXPECT_EQ(*(std::make_shared<AlignmentDirectional>(1.0, 2.0)->operator-(*std::make_shared<AlignmentDirectional>(3.0, 5.0))), AlignmentDirectional(-2.0, -3.0));
}

TEST(AlignmentTest, AlignmentGeometryToString) {
    EXPECT_EQ(Alignment(1.0001, 2.0001).toString(), "Alignment(1.0, 2.0)");
    EXPECT_EQ(Alignment(0.0, 0.0).toString(), "Alignment.center");
    EXPECT_EQ(AlignmentDirectional(0.0, 0.0).toString(), "AlignmentDirectional.center");
    EXPECT_EQ(Alignment(1.0, 1.0).add(*std::make_shared<AlignmentDirectional>(1.0, 1.0))->toString(), "Alignment(1.0, 2.0) + AlignmentDirectional.centerEnd");
}
}  // namespace keels