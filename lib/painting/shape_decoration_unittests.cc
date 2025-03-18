#include <gtest/gtest.h>
#include "flutter/lib/base/geometry.h"
#include "flutter/lib/foundation/synchronous_future.h"
#include "flutter/lib/painting/circle_border.h"
#include "flutter/lib/painting/rounded_rectangle_border.h"
#include "flutter/lib/painting/shape_decoration.h"
#include "flutter/lib/ui/painting.h"

namespace keels {
TEST(ShapeDecorationTest, constructor) {
  const Color colorG(0xff00ff00);
  EXPECT_EQ(ShapeDecoration(std::nullopt, std::nullopt, nullptr, std::nullopt,
                            std::make_shared<Border>(Border())),
            ShapeDecoration(std::nullopt, std::nullopt, nullptr, std::nullopt,
                            std::make_shared<Border>()));

  // TODO throwsAssertionError
  // const Color colorR(0xffff0000);
  // std::shared_ptr<LinearGradient> gradient =
  // std::make_shared<LinearGradient>(
  //     std::make_shared<Alignment>(Alignment::centerLeft),
  //     std::make_shared<Alignment>(Alignment::centerRight),
  //     std::vector<Color>{colorR, colorG});
  //   EXPECT_EQ(ShapeDecoration(colorR, std::nullopt, gradient, std::nullopt,
  //                             std::make_shared<Border>(Border())),
  //             throwsAssertionError);

  EXPECT_EQ(*ShapeDecoration::fromBoxDecoration(
                BoxDecoration(nullptr, nullptr, nullptr, nullptr, std::nullopt,
                              nullptr, std::nullopt, BoxShape::circle)),
            *std::make_shared<ShapeDecoration>(
                std::nullopt, std::nullopt, nullptr, std::nullopt,
                std::make_shared<CircleBorder>(CircleBorder())));

  EXPECT_EQ(
      *ShapeDecoration::fromBoxDecoration(
          BoxDecoration(nullptr, nullptr, nullptr,
                        std::make_shared<BorderRadius>(
                            BorderRadiusDirectional::circular(100.0)))),
      *std::make_shared<ShapeDecoration>(
          std::nullopt, std::nullopt, nullptr, std::nullopt,
          std::make_shared<RoundedRectangleBorder>(
              BorderSide::none, BorderRadiusDirectional::circular(100.0))));

  EXPECT_EQ(
      *ShapeDecoration::fromBoxDecoration(BoxDecoration(
          nullptr, nullptr, std::make_shared<Border>(Border::all(colorG)),
          nullptr, std::nullopt, nullptr, std::nullopt, BoxShape::circle)),
      *std::make_shared<ShapeDecoration>(
          std::nullopt, std::nullopt, nullptr, std::nullopt,
          std::make_shared<CircleBorder>(BorderSide(colorG))));

  EXPECT_EQ(*ShapeDecoration::fromBoxDecoration(BoxDecoration(
                nullptr, nullptr, std::make_shared<Border>(Border::all(colorG)),
                nullptr, std::nullopt, nullptr, std::nullopt)),
            *std::make_shared<ShapeDecoration>(
                std::nullopt, std::nullopt, nullptr, std::nullopt,
                std::make_shared<Border>(Border::all(colorG))));

  EXPECT_EQ(
      *ShapeDecoration::fromBoxDecoration(BoxDecoration(
          nullptr, nullptr,
          std::make_shared<BorderDirectional>(BorderSide::none, BorderSide()))),
      *std::make_shared<ShapeDecoration>(
          std::nullopt, std::nullopt, nullptr, std::nullopt,
          std::make_shared<BorderDirectional>(BorderSide::none, BorderSide())));
}

TEST(ShapeDecorationTest, LerpIdenticalTests) {
  EXPECT_EQ(ShapeDecoration::lerp(nullptr, nullptr, 0), nullptr);
  const ShapeDecoration& shape =
      ShapeDecoration(std::nullopt, std::nullopt, nullptr, std::nullopt,
                      std::shared_ptr<CircleBorder>());
  std::shared_ptr<ShapeDecoration> shape_ptr =
      std::make_shared<ShapeDecoration>(shape);
  EXPECT_EQ(ShapeDecoration::lerp(shape_ptr, shape_ptr, 0.5), shape_ptr);
}

TEST(ShapeDecorationTest, LerpNullTests) {
  ShapeDecoration a =
      ShapeDecoration(std::nullopt, std::nullopt, nullptr, std::nullopt,
                      std::shared_ptr<CircleBorder>());

  ShapeDecoration b =
      ShapeDecoration(std::nullopt, std::nullopt, nullptr, std::nullopt,
                      std::shared_ptr<RoundedRectangleBorder>());
  std::shared_ptr<Decoration> a_ptr = std::make_shared<ShapeDecoration>(a);
  std::shared_ptr<Decoration> b_ptr = std::make_shared<ShapeDecoration>(b);
  EXPECT_EQ(*std::static_pointer_cast<ShapeDecoration>(
                Decoration::lerp(a_ptr, nullptr, 0.0)),
            a);
  EXPECT_EQ(*std::static_pointer_cast<ShapeDecoration>(
                Decoration::lerp(nullptr, b_ptr, 0.0)),
            b);

  EXPECT_EQ(Decoration::lerp(nullptr, nullptr, 0.0), nullptr);
}

TEST(ShapeDecorationTest, LerpAndHitTestTests) {
  ShapeDecoration a =
      ShapeDecoration(std::nullopt, std::nullopt, nullptr, std::nullopt,
                      std::make_shared<CircleBorder>());
  ShapeDecoration b =
      ShapeDecoration(std::nullopt, std::nullopt, nullptr, std::nullopt,
                      std::make_shared<RoundedRectangleBorder>());
  ShapeDecoration c =
      ShapeDecoration(std::nullopt, std::nullopt, nullptr, std::nullopt,
                      std::make_shared<CircleBorder>());

  std::shared_ptr<Decoration> a_ptr = std::make_shared<ShapeDecoration>(a);
  std::shared_ptr<Decoration> b_ptr = std::make_shared<ShapeDecoration>(b);
  std::shared_ptr<Decoration> c_ptr = std::make_shared<ShapeDecoration>(c);

  EXPECT_EQ(*std::static_pointer_cast<ShapeDecoration>(
                Decoration::lerp(a_ptr, b_ptr, 0.0)),
            a);
  EXPECT_EQ(*std::static_pointer_cast<ShapeDecoration>(
                Decoration::lerp(a_ptr, b_ptr, 1.0)),
            b);
  EXPECT_EQ(*std::static_pointer_cast<ShapeDecoration>(
                Decoration::lerp(a_ptr, c_ptr, 0.0)),
            a);
  EXPECT_EQ(*std::static_pointer_cast<ShapeDecoration>(
                Decoration::lerp(a_ptr, c_ptr, 1.0)),
            c);
  EXPECT_EQ(*std::static_pointer_cast<ShapeDecoration>(
                Decoration::lerp(b_ptr, c_ptr, 0.0)),
            b);
  EXPECT_EQ(*std::static_pointer_cast<ShapeDecoration>(
                Decoration::lerp(b_ptr, c_ptr, 1.0)),
            c);

  // TODO hitTest -> getOuterPath -> path::create(),依赖上下文
  //   Size size = Size(200.0, 100.0);
  //   EXPECT_FALSE(a.hitTest(size, Offset(20.0, 50.0)));
  //   EXPECT_FALSE(c.hitTest(size, Offset(50.0, 5.0)));
  //   EXPECT_FALSE(c.hitTest(size, Offset(5.0, 30.0)));
  //   EXPECT_FALSE(
  //       Decoration::lerp(a_ptr, b_ptr, 0.1)->hitTest(size,
  //       Offset(20.0, 50.0)));
  //   EXPECT_FALSE(
  //       Decoration::lerp(a_ptr, b_ptr, 0.5)->hitTest(size,
  //       Offset(20.0, 50.0)));
  //   EXPECT_TRUE(
  //       Decoration::lerp(a_ptr, b_ptr, 0.9)->hitTest(size,
  //       Offset(20.0, 50.0)));
  //   EXPECT_FALSE(
  //       Decoration::lerp(a_ptr, c_ptr, 0.1)->hitTest(size,
  //       Offset(30.0, 50.0)));
  //   EXPECT_TRUE(
  //       Decoration::lerp(a_ptr, c_ptr, 0.5)->hitTest(size,
  //       Offset(30.0, 50.0)));
  //   EXPECT_TRUE(
  //       Decoration::lerp(a_ptr, c_ptr, 0.9)->hitTest(size,
  //       Offset(30.0, 50.0)));
  //   EXPECT_TRUE(
  //       Decoration::lerp(b_ptr, c_ptr, 0.1)->hitTest(size,
  //       Offset(45.0, 10.0)));
  //   EXPECT_TRUE(
  //       Decoration::lerp(b_ptr, c_ptr, 0.5)->hitTest(size,
  //       Offset(30.0, 10.0)));
  //   EXPECT_TRUE(
  //       Decoration::lerp(b_ptr, c_ptr, 0.9)->hitTest(size,
  //       Offset(10.0, 30.0)));
  //   EXPECT_TRUE(b.hitTest(size, Offset(20.0, 50.0)));
}

// TestImageProvider
class TestImageProvider : public ImageProvider<TestImageProvider> {
 public:
  TestImageProvider(const std::shared_ptr<Image>& image) : image_(image) {}

  std::future<TestImageProvider> obtainKey(
      const ImageConfiguration& configuration) override {
    return std::async(std::launch::deferred, [this]() { return *this; });
  };

  std::shared_ptr<ImageStreamCompleter> loadImage(const TestImageProvider& key,
                                                  DecodeCB decode) override {
    return std::make_shared<OneFrameImageStreamCompleter>(
        [this, decode](std::function<Error(ImageInfo)> callback) {
          ImageInfo imageInfo(image_);
          return callback(imageInfo);
        });
  };
  const std::shared_ptr<Image>& image_;
};

TEST(ShapeDecorationTest, ImageRTLSupport) {
  // TODO async
}

// TODO mock_canvas.dart、mock path 对应的代码待实现
// TEST(ShapeDecorationTest, GetClipPathTests) {
//   const ShapeDecoration decoration(std::nullopt, std::nullopt, nullptr,
//                                    std::nullopt,
//                                    std::shared_ptr<CircleBorder>());
//   const Rect rect = Rect::fromLTWH(0.0, 0.0, 100.0, 20.0);
//   auto clipPath = decoration.getClipPath(rect, TextDirection::LTR);
//   Matcher isLookLikeExpectedPath =
//       isPathThat({Offset(50.0, 10.0)},
//                  {Offset(1.0, 1.0), Offset(30.0, 10.0),
//                  Offset(99.0, 19.0)});
//   EXPECT_EQ(clipPath, isLookLikeExpectedPath);
// }

// TODO mock_canvas.dart、mock path 对应的代码待实现
// TEST(ShapeDecorationTest, GetClipPathForOvalTests) {
//   const ShapeDecoration decoration(std::nullopt, std::nullopt, nullptr,
//                                    std::nullopt,
//                                    std::shared_ptr<OvalBorder>());
//   const Rect rect = Rect::fromLTWH(0.0, 0.0, 100.0, 50.0);
//   auto clipPath = decoration.getClipPath(rect, TextDirection::LTR);
//   Matcher isLookLikeExpectedPath =
//       isPathThat({Offset(50.0, 10.0)},
//                  {Offset(1.0, 1.0), Offset(15.0, 1.0), Offset(99.0, 19.0)});
//   EXPECT_EQ(clipPath, isLookLikeExpectedPath);
// }

}  // namespace keels