#include <gtest/gtest.h>

#include "flutter/lib/ui/compositing/scene_builder.h"
#include "flutter/lib/ui/painting/immutable_buffer.h"
#include "flutter/lib/ui/painting.h"
#include "flutter/lib/ui/compositing.h"

TEST(UI_TEST,validateSceneBuilderAndScene) {
    auto builder = ::flutter::SceneBuilder::Create2();
    builder->pushOffset2(10.0, 10.0,nullptr);
    ASSERT_EQ(builder->layer_stack().size(), 2ul);

    auto scene = builder->build2();
    ASSERT_EQ(builder->layer_stack().size(), 0ul);

    scene->dispose2();
    EXPECT_FALSE(scene->takeLayerTree(100, 100));
}

TEST(UI_TEST,validateEngineLayerDispose) {
    auto message_latch = std::make_shared<fml::AutoResetWaitableEvent>();

    auto builder = ::flutter::SceneBuilder::Create2();
    auto layer = builder->pushOffset2(10.0, 10.0,nullptr);
    auto root_layer = builder->layer_stack()[0];
    ASSERT_TRUE(root_layer);

    auto scene = builder->build2();
    scene->dispose2();
    EXPECT_EQ(root_layer->layers().front().use_count(), 2);

    layer->dispose2();
    EXPECT_EQ(root_layer->layers().front().use_count(), 1);
    root_layer.reset();
    message_latch->Signal();
}

//TODO, 部分功能无法测试
TEST(UI_TEST,createSingleFrameCodec) {
    auto buffer = ::flutter::ImmutableBuffer::init2(std::vector<uint8_t>(4,100));
    auto descriptor = ::flutter::ImageDescriptor::initRaw2(buffer,1,1,-1, static_cast<int32_t>(::keels::PixelFormat::RGBA8888));
    auto target_width = descriptor->width();
    auto target_height= descriptor->height();

    //TODO, instantiateCodec2 with no argument
    auto codec = descriptor->instantiateCodec2(target_width, target_height);
    
    ASSERT_TRUE(codec);
    // auto info = codec.getNextFrame(); // 这个是异步操作, 
                                         // 当前的异步操作是把任务抛到 IO 线程做事
                                         // IO 线程需要系统启动才有，但是 UT 中没有启动
                                         // 所以这个操作暂时无法做 
}

TEST(UI_TEST,createPath) {
    // TODO
    // Path 的构造函数依赖  ::keels::PlatformDispatcher::instance().context()->volatile_path_tracker
    // 在 UT 阶段 ::keels::PlatformDispatcher::instance().context() 这个值是 null
    // auto path = ::keels::Path::Create2();
}

TEST(UI_TEST, toByteDataWithoutGPU_toByteDataRetries) {
    auto pictureRecorder = ::keels::PictureRecorder::Create2();
    auto canvas = ::keels::Canvas::Create2(pictureRecorder.get());
    auto paint = std::make_shared<::keels::Paint>();
    paint->setColor(std::make_shared<::keels::Color>(::keels::Color::fromRGBO(255, 255, 255, 1.0)));
    paint->setStyle(::keels::PaintingStyle::FILL);
    ::keels::Offset c(50.0, 50.0);
    canvas->drawCircle2(c, 25.0, *paint);
    auto picture = pictureRecorder->endRecording2();
    ASSERT_TRUE(picture);

    //TODO toImage 需要异步操作，但是 UT 没有启动 IO 线程
    //在UT 阶段 ::keels::PlatformDispatcher::instance().context() 这个值是 null
    //auto image = picture->toImage2(100, 100);

    
    
}