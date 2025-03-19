#include <gtest/gtest.h>
#include <memory>
#include <cmath>
#include "tween.h"
#include "animation_controller.h"
#include "animation.h"
#include "flutter/lib/base/geometry.h"


namespace keels {

// Test cases
TEST(TweenTest, ColorTweenLerp) {
    ColorTween tween(Color{0x0000}, Color{0xFFFF});
    
    EXPECT_EQ(tween.lerp(0.0), Color{0x0000});
    EXPECT_EQ(tween.lerp(0.5), Color{0x8080});
    EXPECT_EQ(tween.lerp(1.0), Color{0xFFFF});
}

TEST(TweenTest, RectTweenLerp) {
    RectTween tween(Rect{0, 0, 10, 10}, Rect{2, 2, 4, 4});
    
    Rect result = tween.lerp(0.5);
    EXPECT_EQ(result, (Rect{1, 1, 7, 7}));
}

TEST(TweenTest, IntTweenBehavior) {
    IntTween tween(5, 9);
    
    EXPECT_EQ(tween.lerp(0.5), 7);
    EXPECT_EQ(tween.lerp(0.7), 8);
}

TEST(TweenTest, StepTweenBehavior) {
    StepTween tween(5, 9);
    
    EXPECT_EQ(tween.lerp(0.5), 7);
    EXPECT_EQ(tween.lerp(0.7), 7);
}

TEST(TweenTest, ConstantTween) {
    ConstantTween<double> tween(100.0);
    
    EXPECT_DOUBLE_EQ(tween.lerp(0.0), 100.0);
    EXPECT_DOUBLE_EQ(tween.lerp(0.5), 100.0);
    EXPECT_DOUBLE_EQ(tween.lerp(1.0), 100.0);
}

TEST(TweenTest, ReverseTween) {
    IntTween baseTween(5, 9);
    ReverseTween<int64_t> tween(baseTween);
    
    EXPECT_EQ(tween.lerp(0.5), 7);
    EXPECT_EQ(tween.lerp(0.7), 6);
}

TEST(TweenTest, CurveTweenTransform) {
    auto linearCurve = [](double t) { return t; };
    CurveTween tween(linearCurve);
    
    EXPECT_DOUBLE_EQ(tween.transform(0.0), 0.0);
    EXPECT_DOUBLE_EQ(tween.transform(0.5), 0.5);
    EXPECT_DOUBLE_EQ(tween.transform(1.0), 1.0);
}

TEST(TweenTest, SizeTweenLerp) {
    SizeTween tween(Size{0, 0}, Size{20, 30});
    
    Size result = tween.lerp(0.5);
    EXPECT_EQ(result, (Size{10, 15}));
}

TEST(TweenTest, ChainedEvaluation) {
    Tween<double> first(0.3, 0.5);
    Tween<double> second(0.5, 1.0);
    
    ChainedEvaluation<double> chain(first, second);
    
    EXPECT_NEAR(chain.transform(0.5), 0.7, 1e-6);
}

class TestTickerProvider : public TickerProvider {
public:
    std::unique_ptr<class Ticker> createTicker(TickerCallback onTick) {
        printf("TestTickerProvider is called. Do nothing in createRicker.\n");
        std::function<void(const Duration&)> empty_func{};
        return std::make_unique<Ticker>(empty_func);
    }
};

TEST(TweenTest, AnimatedEvaluation) {
    Tween<double> tween(0.3, 0.5);
    TestTickerProvider testTickProvider = TestTickerProvider();
    auto controller = std::make_unique<AnimationController>(
        testTickProvider, 0.5, Duration(std::chrono::milliseconds(100))
    );

    AnimatedEvaluation<double> animatedEvaluation(*controller, tween);

    EXPECT_NEAR(animatedEvaluation.getValue(), 0.4, 1e-6);
}

// // Error handling tests
// TEST(TweenTest, InvalidLerpThrows) {
//     Tween<Object> tween(Object{}, Object{});
    
//     EXPECT_THROW({
//         tween.lerp(0.5);
//     }, std::runtime_error);
// }

// TEST(TweenTest, IntTweenPrecisionError) {
//     IntTween tween(0, 1);
    
//     EXPECT_THROW({
//         tween.transform(0.5); // Should throw because 0.5 * 1.0 is 0.5 (double)
//     }, std::runtime_error);
// }

// int main(int argc, char** argv) {
//     testing::InitGoogleTest(&argc, argv);
//     return RUN_ALL_TESTS();
// }

}   // namespace keels