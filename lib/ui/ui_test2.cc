#include <gtest/gtest.h>

#include "flutter/lib/ui/compositing.h"
#include "flutter/lib/ui/painting.h"
#include "flutter/lib/ui/painting/image_encoding.h"
#include "flutter/lib/ui/semantics.h"
#include "flutter/lib/ui/semantics/semantics_update_builder.h"
#include "flutter/lib/ui/singleton_flutter_window.h"

TEST(UI_TEST, createVertices) {
  int uint16max = 65535;
  int b = 1;
  std::vector<int32_t> colors = std::vector<int32_t>(uint16max);
  std::vector<float> coords = std::vector<float>(uint16max * 2);
  std::vector<uint16_t> indices = std::vector<uint16_t>(uint16max);
  std::vector<float> positions = std::vector<float>(uint16max * 2);
  colors[0] = ::keels::Color(0xFFFF0000).getValue();
  colors[1] = ::keels::Color(0xFF00FF00).getValue();
  colors[2] = ::keels::Color(0xFF0000FF).getValue();
  colors[3] = ::keels::Color(0xFF00FFFF).getValue();

  indices[1] = indices[3] = 1;
  indices[2] = indices[5] = 3;
  indices[4] = 2;
  positions[2] = positions[4] = positions[5] = positions[7] = 250.0;
  auto vertices =
      ::keels::Vertices::init2(static_cast<int>(::keels::VertexMode::TRIANGLES),
                               positions, coords, colors, indices);
  ASSERT_TRUE(vertices.get() != nullptr);
}

TEST(UI_TEST, sendSemanticsUpdate) {
  auto builder = ::keels::SemanticsUpdateBuilder::Create2();
  ASSERT_TRUE(builder.get() != nullptr);

  std::string identifier = "identifier";
  std::string label = "label";
  auto s1 = new ::keels::SpellOutStringAttribute(::keels::TextRange(1, 2));
  std::vector<::keels::StringAttribute*> labelAttributes = {s1};

  std::string value = "value";
  auto s2 = new ::keels::SpellOutStringAttribute(::keels::TextRange(2, 3));
  std::vector<::keels::StringAttribute*> valueAttributes = {s2};

  std::string increasedValue = "increasedValue";
  auto s3 = new ::keels::SpellOutStringAttribute(::keels::TextRange(4, 5));
  std::vector<::keels::StringAttribute*> increasedValueAttributes = {s3};

  std::string decreasedValue = "decreasedValue";
  auto s4 = new ::keels::SpellOutStringAttribute(::keels::TextRange(5, 6));
  std::vector<::keels::StringAttribute*> decreasedValueAttributes = {s4};

  std::string hint = "hint";
  auto s5 = new ::keels::LocaleStringAttribute(::keels::TextRange(0, 1),
                                               ::keels::Locale("en"));
  std::vector<::keels::StringAttribute*> hintAttributes = {s5};

  std::string tooltip = "tooltip";
  std::vector<double> transform = {1, 0, 0, 0, 0, 1, 0, 0,
                                   0, 0, 1, 0, 0, 0, 0, 0};

  std::vector<int32_t> childrenInTraversalOrder;
  std::vector<int32_t> childrenInHitTestOrder;
  std::vector<int32_t> additionalActions;

  builder->updateNode2(
      0, 0, 0, 0, 0, -1, -1, -1, 0, 0, 0, 0, 0, 0, 0, 10, 10, 0, 0, identifier,
      label, labelAttributes, value, valueAttributes, increasedValue,
      increasedValueAttributes, decreasedValue, decreasedValueAttributes, hint,
      hintAttributes, tooltip, static_cast<int>(::keels::TextDirection::LTR),
      transform, childrenInTraversalOrder, childrenInHitTestOrder,
      additionalActions);

  ASSERT_TRUE(builder->build2().get() != nullptr);
  // TODO: _semanticsUpdate(builder.build2());

  // Clean up dynamically allocated StringAttributes
  //   for (auto attr : labelAttributes)
  //     delete attr;
  //   for (auto attr : valueAttributes)
  //     delete attr;
  //   for (auto attr : increasedValueAttributes)
  //     delete attr;
  //   for (auto attr : decreasedValueAttributes)
  //     delete attr;
  //   for (auto attr : hintAttributes)
  //     delete attr;
}

TEST(UI_TEST, frameCallback) {}  // TODO: C++ layer do nothing

TEST(UI_TEST, platformMessagePortResponseTest) {
}  // TODO: ReceivePort/platformMessagePortResponseTest

TEST(UI_TEST, platformMessageResponseTest) {
}  // TODO: platformMessageResponseTest

TEST(UI_TEST, encodeImageProducesExternalUint8List) {
  auto recorder = ::keels::PictureRecorder::Create2();
  auto canvas = ::keels::Canvas::Create2(recorder.get());
  auto paint = std::make_shared<::keels::Paint>();
  paint->setColor(std::make_shared<::keels::Color>(255, 255, 255, 255));
  paint->setStyle(::keels::PaintingStyle::FILL);
  ::keels::Offset c(50.0, 50.0);
  canvas->drawCircle2(c, 25.0, *paint);
  auto picture = recorder->endRecording2();
  // auto image = picture->toImage2(100, 100);
  // EncodeImage(image, static_cast<int>(ImageByteFormat::PNG),
  // [](std::vector<uint8_t> result,  const std::string* error) {
  //     // The buffer should be non-null and writable.
  //     result[0] = 0;
  //     // The buffer should be external typed data.
  //     // TODO: only check element type == uint8_t, validateExternal(result);
  // })
}

TEST(UI_TEST, pumpImage) {
  const int width = 60;
  const int height = 60;
  std::vector<uint8_t> pixels(width * height * 4, 0xFF);

  std::promise<::keels::_Image*> promise;
  std::future<::keels::_Image*> future = promise.get_future();

  // TODO decodeImageFromPixels调用中getNextFrame2 需要异步操作，但是 UT
  // 没有启动 IO 线程 在UT 阶段
  // ::keels::PlatformDispatcher::instance().context() 这个值是 null

  //   decodeImageFromPixels(
  //       pixels, width, height, ::keels::PixelFormat::RGBA8888,
  //       [&promise](::keels::_Image* image) {
  //         // Fulfill the promise when image is decoded
  //         promise.set_value(image);
  //       },
  //       std::nullopt, std::nullopt, std::nullopt, true);

  //   auto image = future.get();
  //   fml::RefPtr<::keels::Picture> picture;
  //   fml::RefPtr<::keels::EngineLayer> layer;

  //   auto renderBlank = [&](const ::keels::Duration& duration) {
  //     if (image)
  //       image->dispose();
  //     if (picture)
  //       picture->dispose();
  //     if (layer)
  //       layer->dispose();
  //     auto recorder = ::keels::PictureRecorder::Create2();
  //     auto canvas = ::keels::Canvas::Create2(recorder.get());
  //     canvas->drawPaint2(::keels::Paint());
  //     picture = recorder->endRecording2();
  //     auto builder = ::keels::SceneBuilder::Create2();
  //     layer = builder->pushOffset2(0, 0, nullptr);
  //     builder->addPicture2(::keels::Offset::zero, picture.get());

  //     auto scene = builder->build2();
  //     ::keels::window->render(scene.get());
  //     scene->dispose();
  //   };

  //   auto renderImage = [&](const ::keels::Duration& duration) {
  //     auto recorder = ::keels::PictureRecorder::Create2();
  //     auto canvas = ::keels::Canvas::Create2(recorder.get());
  //     canvas->drawImage2(image, ::keels::Offset::zero, ::keels::Paint());
  //     picture = recorder->endRecording2();

  //     auto builder = ::keels::SceneBuilder::Create2();
  //     layer = builder->pushOffset2(0, 0, nullptr);
  //     builder->addPicture2(::keels::Offset::zero, picture.get());

  //     // _captureImageAndPicture(image, picture);

  //     auto scene = builder->build2();
  //     ::keels::window->render(scene.get());
  //     scene->dispose();
  //     ::keels::window->setOnBeginFrame(renderBlank);
  //     ::keels::window->scheduleFrame();
  //   };

  //   ::keels::window->setOnBeginFrame(renderImage);
  //   ::keels::window->scheduleFrame();
}

TEST(UI_TEST, convertPaintToDlPaint) {
  keels::Paint paint = keels::Paint();
  paint.setBlendMode(::keels::BlendMode::MODULATE);
  paint.setColor(std::make_shared<::keels::Color>(0x11, 0x22, 0x33, 0x44));

  auto color_filter = ::keels::ColorFilter(
      ::keels::Color(0x55, 0x66, 0x77, 0x88), ::keels::BlendMode::XOR_);
  paint.setColorFilter(color_filter._toNativeColorFilter());

  auto mask_filter = ::keels::MaskFilter(::keels::BlurStyle::INNER, 0.75);
  paint.setMaskFilter(mask_filter);

  paint.setStyle(::keels::PaintingStyle::STROKE);

  ::flutter::Paint fPaint = ::flutter::Paint(
      paint.getObjects(),
      paint.getData().getBuffer().empty()
          ? std::nullopt
          : std::optional<std::vector<uint8_t>>(paint.getData().getBuffer()));
  ::flutter::DlPaint dl_paint;
  fPaint.toDlPaint2(dl_paint);
}

TEST(UI_TEST, deprecatedRegionEquals) {
  ::keels::Locale x = ::keels::Locale("en", "ZR");
  ::keels::Locale y = ::keels::Locale("en", "CD");
  ASSERT_TRUE(x == y);
  ASSERT_TRUE(x.countryCode() == y.countryCode());
}

// TEST(UI_TEST, _backgroundIsolateSendWithoutRegistering) {
//     bool didError = false;
//     fml::RefPtr<fml::MessageLoopTaskQueues> message_port =
//     fml::MessageLoopTaskQueues::GetInstance(); try {
//         ::keels::PlatformDispatcher::instance()->SendPortPlatformMessage( //
//         not realize
//             "foo",
//             nullptr,
//             1,
//             message_port  // 假设 SendPort 对应 MessageLoopTaskQueues
//         );
//     } catch (...) {
//         didError = true;
//     }
//     port->Send(didError);
// }
