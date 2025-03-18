#include <gtest/gtest.h>
#include "flutter/lib/painting/box_decoration.h"
#include "flutter/lib/painting/flutter_logo.h"

namespace keels {

auto start = std::make_shared<FlutterLogoDecoration>(
    FlutterLogoDecoration(Color(0xFFD4F144),
                          FlutterLogoStyle::STACKED,
                          EdgeInsets(10.0)));

auto end = std::make_shared<FlutterLogoDecoration>(
    FlutterLogoDecoration(Color(0xFF81D4FA),
                          FlutterLogoStyle::STACKED,
                          EdgeInsets(10.0)));

TEST(FlutterLogoTest, LerpNull) {
  auto logo = FlutterLogoDecoration::lerp(nullptr, nullptr, 0.5);
  EXPECT_EQ(logo, nullptr);
}

TEST(FlutterLogoTest, LerpIdenticalAB) {
  EXPECT_EQ(FlutterLogoDecoration::lerp(nullptr, nullptr, 0.0), nullptr);
  auto shared_logo =
      std::make_shared<FlutterLogoDecoration>(FlutterLogoDecoration());
  auto result = FlutterLogoDecoration::lerp(shared_logo, shared_logo, 0.5);
  EXPECT_EQ(result, shared_logo);
}

TEST(FlutterLogoTest, LerpFromNonNullToNullLerpsMargin) {
  auto logo = FlutterLogoDecoration::lerp(start, nullptr, 0.4);
  EXPECT_EQ(logo->textColor, start->textColor);
  EXPECT_EQ(logo->style, start->style);
  EXPECT_EQ(logo->margin,
            *static_cast<EdgeInsets*>((start->margin * 0.4).get()));
}

TEST(FlutterLogoTest, LerpFromNullToNonNullLerpsMargin) {
  auto logo = FlutterLogoDecoration::lerp(nullptr, end, 0.6);
  EXPECT_EQ(logo->textColor, end->textColor);
  EXPECT_EQ(logo->style, end->style);
  EXPECT_EQ(logo->margin, *static_cast<EdgeInsets*>((end->margin * 0.6).get()));
}

TEST(FlutterLogoTest, LerpsColorsAndMargins) {
  auto logo = FlutterLogoDecoration::lerp(start, end, 0.5);
  EXPECT_EQ(logo->textColor,
            Color::lerp(&(start->textColor), &(end->textColor), 0.5));
  EXPECT_EQ(logo->margin, *(EdgeInsets::lerp(
                              std::make_shared<EdgeInsets>(start->margin),
                              std::make_shared<EdgeInsets>(end->margin),
                              0.5)));
}

TEST(FlutterLogoTest, LerpFromAndLerpTo) {
  auto tmpBoxDec = std::make_shared<BoxDecoration>(BoxDecoration());
  EXPECT_EQ(Decoration::lerp(start, tmpBoxDec, 0.0), start);
  EXPECT_EQ(Decoration::lerp(start, tmpBoxDec, 1.0), tmpBoxDec);
  EXPECT_EQ(Decoration::lerp(tmpBoxDec, end, 0.0), tmpBoxDec);
  EXPECT_EQ(Decoration::lerp(tmpBoxDec, end, 1.0), end);
}

TEST(FlutterLogoTest, LerpChangesStylesAt0_5) {
  auto logo = FlutterLogoDecoration::lerp(start, end, 0.4);
  EXPECT_EQ(logo->style, start->style);
  logo = FlutterLogoDecoration::lerp(start, end, 0.5);
  EXPECT_EQ(logo->style, end->style);
}

// TODO toString方法 待Decoration 继承 Diagnosticable之后可直接调用
// TEST(FlutterLogoTest, ToString) {
// EXPECT_EQ(start->toString(), "FlutterLogoDecoration(textColor:
// Color(0xffd4f144), style: stacked)");
// EXPECT_EQ(
//     FlutterLogoDecoration::lerp(nullptr, end, 0.5).>toString(),
//     "FlutterLogoDecoration(textColor: Color(0xffd4f144), style: stacked)");
// }

}  // namespace keels