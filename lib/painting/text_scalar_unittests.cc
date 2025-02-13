#include "text_scaler.h"
#include <gtest/gtest.h>
#include <memory>
#include <vector>

namespace keels {

TEST(LinearTextScalerTest, Equality) {
    const auto a = TextScaler::linear(3.0);
    const auto b = TextScaler::noScaling()->clamp(3.0);
    const auto c = TextScaler::linear(3.0); // Non-const instance
    const auto d = TextScaler::noScaling()->clamp(1, 5)->clamp(3, 6);

    std::vector<std::shared_ptr<TextScaler>> list = {a, b, c, d};
    for (const auto& lhs : list) {
        for (const auto& rhs : list) {
            EXPECT_TRUE(*lhs == *rhs);
        }
    }
}

TEST(LinearTextScalerTest, Clamping) {
    EXPECT_TRUE(*TextScaler::noScaling()->clamp(3.0) == *TextScaler::linear(3.0));
    EXPECT_TRUE(*TextScaler::linear(5.0)->clamp(0, 3.0) == *TextScaler::linear(3.0));
    EXPECT_TRUE(*TextScaler::linear(5.0)->clamp(3.0, 3.0) == *TextScaler::linear(3.0));
#ifdef KEELS_DEBUG
    // Asserts when min > max.
    EXPECT_DEATH(TextScaler::noScaling()->clamp(5.0, 4.0), "maxScaleFactor >= minScaleFactor");
#endif
}

} // namespace keels