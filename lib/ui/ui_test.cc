#include <gtest/gtest.h>

#include "flutter/lib/ui/compositing.h"
#include "flutter/lib/ui/compositing/scene_builder.h"
#include "flutter/lib/ui/painting.h"
#include "flutter/lib/ui/painting/immutable_buffer.h"
#include "flutter/lib/ui/capsule_future.h"
#include "flutter/lib/ui/capsule_stream.h"

TEST(UI_TEST, validateSceneBuilderAndScene) {
  auto builder = ::flutter::SceneBuilder::Create();
  builder->pushOffset(10.0, 10.0, nullptr);
  ASSERT_EQ(builder->layer_stack().size(), 2ul);

  auto scene = builder->build();
  ASSERT_EQ(builder->layer_stack().size(), 0ul);

  scene->dispose();
  EXPECT_FALSE(scene->takeLayerTree(100, 100));
}

TEST(UI_TEST, validateEngineLayerDispose) {
  auto message_latch = std::make_shared<fml::AutoResetWaitableEvent>();

  auto builder = ::flutter::SceneBuilder::Create();
  auto layer = builder->pushOffset(10.0, 10.0, nullptr);
  auto root_layer = builder->layer_stack()[0];
  ASSERT_TRUE(root_layer);

  auto scene = builder->build();
  scene->dispose();
  EXPECT_EQ(root_layer->layers().front().use_count(), 2);

  layer->dispose();
  EXPECT_EQ(root_layer->layers().front().use_count(), 1);
  root_layer.reset();
  message_latch->Signal();
}

// TODO, 部分功能无法测试
TEST(UI_TEST, createSingleFrameCodec) {
  auto buffer = ::flutter::ImmutableBuffer::Create(4);
  auto descriptor = ::flutter::ImageDescriptor::initRaw(
      buffer, 1, 1, -1, static_cast<int32_t>(::keels::PixelFormat::RGBA8888));
  auto target_width = descriptor->width();
  auto target_height = descriptor->height();

  // TODO, instantiateCodec2 with no argument
  auto codec = descriptor->instantiateCodec(target_width, target_height);

  ASSERT_TRUE(codec);
  // auto info = codec.getNextFrame(); // 这个是异步操作,
  // 当前的异步操作是把任务抛到 IO 线程做事
  // IO 线程需要系统启动才有，但是 UT 中没有启动
  // 所以这个操作暂时无法做
}

TEST(UI_TEST, createPath) {
  // TODO
  // Path 的构造函数依赖
  // ::keels::PlatformDispatcher::instance().context()->volatile_path_tracker 在
  // UT 阶段 ::keels::PlatformDispatcher::instance().context() 这个值是 null
  // auto path = ::keels::Path::Create();
}

TEST(UI_TEST, toByteDataWithoutGPU_toByteDataRetries) {
  auto pictureRecorder = ::keels::PictureRecorder::Create();
  auto canvas = ::keels::Canvas::Create(pictureRecorder.get());
  auto paint = std::make_shared<::keels::Paint>();
  paint->setColor(std::make_shared<::keels::Color>(
      ::keels::Color::fromRGBO(255, 255, 255, 1.0)));
  paint->setStyle(::keels::PaintingStyle::FILL);
  ::keels::Offset c(50.0, 50.0);
  canvas->drawCircle(c, 25.0, *paint);
  auto picture = pictureRecorder->endRecording();
  ASSERT_TRUE(picture);

  // TODO toImage 需要异步操作，但是 UT 没有启动 IO 线程
  // 在UT 阶段 ::keels::PlatformDispatcher::instance().context() 这个值是 null
  // auto image = picture->toImage2(100, 100);
}

TEST(UI_TEST, AysnTast1) {
  std::function<int()> f1 = [](){return 10;};
  auto r1 = ::keels::CapsuleFuture::PostTask(f1);
  int val = 0;
  std::function<void()> f2 = [&val](){val=100;};
  auto r2 = ::keels::CapsuleFuture::PostTask(f2);
  ASSERT_TRUE(r1.get()==10);
  r2.get();
  ASSERT_TRUE(val==100);
}

TEST(UI_TEST, StreamTest) {
  keels::CapsuleStreamController<int32_t> cs;
  auto &stream = cs.stream;
  int sum = 0;
  bool closed = false;
  stream.listen([&sum](const int&d){ sum += d;}, nullptr, [&closed](){closed=true;});
  for(int i=0;i<10;i++) {
    cs.add(i);
  }
  std::this_thread::sleep_for(std::chrono::milliseconds(100));
  cs.close();
  EXPECT_EQ(sum, 45);
  EXPECT_TRUE(closed);
}