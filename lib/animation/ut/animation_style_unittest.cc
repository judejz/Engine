#include "gtest/gtest.h"
#include <memory>
#include "animation_style.h"
#include "curves.h"

namespace keels {

Duration seconds(int s) { return Duration(s * 1000000); }

const Cubic easeCubic = Cubic(0.25, 0.1, 0.25, 1.0);

TEST(AnimationStyleTest, CopyWithAndEquality) {
  // default constuction
  AnimationStyle style1;
  AnimationStyle style2 = style1.copyWith();
  EXPECT_EQ(style1, style2);
  EXPECT_EQ(style1.hashCode(), style2.hashCode());

  // copywith
  auto curve = std::make_shared<Cubic>(easeCubic);
  AnimationStyle original(
    curve,
    seconds(1),
    curve,
    seconds(1)
  );
  
  AnimationStyle copy = original.copyWith();
  EXPECT_EQ(original, copy);
}

TEST(AnimationStyleTest, CopyWithOverrideProperties) {
  std::shared_ptr<Curve> ease = std::make_shared<Cubic>(easeCubic);
  std::shared_ptr<Curve> linear = std::make_shared<Linear>(Linear());
  
  AnimationStyle original(
    ease,
    seconds(1),
    ease,
    seconds(1)
  );
  
  AnimationStyle modified = original.copyWith(
    linear,
    seconds(2),
    linear,
    seconds(2)
  );

  EXPECT_EQ(modified.getCurve(), linear);
  EXPECT_EQ(modified.getDuration(), seconds(2));
  EXPECT_EQ(modified.getReverseCurve(), linear);
  EXPECT_EQ(modified.getReverseDuration(), seconds(2));
}

TEST(AnimationStyleTest, LerpIdenticalInstances) {
  // Null test
  auto result1 = AnimationStyle::lerp(nullptr, nullptr, 0.5);
  EXPECT_FALSE(result1.has_value());

  // same example test
  AnimationStyle instance;
  auto result2 = AnimationStyle::lerp(&instance, &instance, 0.5);
  EXPECT_TRUE(result2.has_value());
  EXPECT_EQ(*result2, instance);
}

TEST(AnimationStyleTest, LerpInterpolation) {
  std::shared_ptr<Curve> ease = std::make_shared<Cubic>(easeCubic);
  std::shared_ptr<Curve> linear = std::make_shared<Linear>(Linear());
  
  AnimationStyle styleA(
    ease,
    seconds(1),
    ease,
    seconds(1)
  );
  
  AnimationStyle styleB(
    linear,
    seconds(2),
    linear,
    seconds(2)
  );

  // edge测试
  auto result0 = AnimationStyle::lerp(&styleA, &styleB, 0.0);
  ASSERT_TRUE(result0.has_value());
  EXPECT_EQ(*result0, styleA);

  auto result1 = AnimationStyle::lerp(&styleA, &styleB, 1.0);
  ASSERT_TRUE(result1.has_value());
  EXPECT_EQ(*result1, styleB);
}


// TODO： DebugProperties
// TEST(AnimationStyleTest, DebugPropertiesEmpty) {
//   AnimationStyle style;
//   testing::internal::CaptureStdout();
//   style.debugFillProperties();
//   std::string output = testing::internal::GetCapturedStdout();
  
//   EXPECT_TRUE(output.find("curve: null") != std::string::npos);
//   EXPECT_TRUE(output.find("duration: null") != std::string::npos);
// }

// TEST(AnimationStyleTest, DebugPropertiesFilled) {
//   std::shared_ptr<Curve> ease = std::make_shared<Cubic>(easeCubic);
//   std::shared_ptr<Curve> linear = std::make_shared<Linear>(Linear());
  
//   AnimationStyle style(
//     ease,
//     seconds(1),
//     linear,
//     seconds(2)
//   );

//   testing::internal::CaptureStdout();
//   style.debugFillProperties();
//   std::string output = testing::internal::GetCapturedStdout();

//   EXPECT_TRUE(output.find("EaseCurve") != std::string::npos);
//   EXPECT_TRUE(output.find("LinearCurve") != std::string::npos);
//   EXPECT_TRUE(output.find("duration: 1s") != std::string::npos);
//   EXPECT_TRUE(output.find("reverseDuration: 2s") != std::string::npos);
// }

} // namespace keels