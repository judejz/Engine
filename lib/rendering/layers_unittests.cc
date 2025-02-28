#include <gtest/gtest.h>
#include "layer.h"
#include "flutter/lib/scheduler/binding.h"

namespace keels {
class TestAlwaysNeedsAddToSceneLayer : public ContainerLayer {
public:
    bool getAlwaysNeedsAddToScene() const override {
        return true;
    }
    void updateSubtreeNeedsAddToScene() override {
        needsAddToScene_ = needsAddToScene_ || getAlwaysNeedsAddToScene();
    }
};

TEST(LayerTest, updateSubtreeNeedsAddToSceneAlwaysNeedsAddToScene) {
#ifdef NDEBUG
    GTEST_SKIP() << "This test is skipped in release mode.";
#else
    auto a = std::make_shared<ContainerLayer>();
    auto b = std::make_shared<ContainerLayer>();
    auto c = std::make_shared<ContainerLayer>();
    auto d = std::make_shared<TestAlwaysNeedsAddToSceneLayer>();
    auto e = std::make_shared<ContainerLayer>();
    auto f = std::make_shared<ContainerLayer>();

    // Tree structure:
    //        a
    //       / \
    //      b   c
    //     / \
    // (x)d   e
    //   /
    //  f
    a->append(b);
    a->append(c);
    b->append(d);
    b->append(e);
    d->append(f);

    a->debugMarkClean();
    b->debugMarkClean();
    c->debugMarkClean();
    d->debugMarkClean();
    e->debugMarkClean();
    f->debugMarkClean();

    EXPECT_FALSE(a->getDebugSubtreeNeedsAddToScene().value());
    EXPECT_FALSE(b->getDebugSubtreeNeedsAddToScene().value());
    EXPECT_FALSE(c->getDebugSubtreeNeedsAddToScene().value());
    EXPECT_FALSE(d->getDebugSubtreeNeedsAddToScene().value());
    EXPECT_FALSE(e->getDebugSubtreeNeedsAddToScene().value());
    EXPECT_FALSE(f->getDebugSubtreeNeedsAddToScene().value());

    a->updateSubtreeNeedsAddToScene();

    EXPECT_TRUE(a->getDebugSubtreeNeedsAddToScene().value());
    EXPECT_TRUE(b->getDebugSubtreeNeedsAddToScene().value());
    EXPECT_FALSE(c->getDebugSubtreeNeedsAddToScene().value());
    EXPECT_TRUE(d->getDebugSubtreeNeedsAddToScene().value());
    EXPECT_FALSE(e->getDebugSubtreeNeedsAddToScene().value());
    EXPECT_FALSE(f->getDebugSubtreeNeedsAddToScene().value());
#endif
}

TEST(LayerTest, updateSubtreeNeedsAddToSceneNeedsAddToScene) {
#ifdef NDEBUG
    GTEST_SKIP() << "This test is skipped in release mode.";
#else
    auto a = std::make_shared<ContainerLayer>();
    auto b = std::make_shared<ContainerLayer>();
    auto c = std::make_shared<ContainerLayer>();
    auto d = std::make_shared<ContainerLayer>();
    auto e = std::make_shared<ContainerLayer>();
    auto f = std::make_shared<ContainerLayer>();
    auto g = std::make_shared<ContainerLayer>();
    std::vector<std::shared_ptr<ContainerLayer>> allLayers = {a, b, c, d, e, f, g};

    // The tree is like the following where b and j are dirty:
    //        a____
    //       /     \
    //   (x)b___    c
    //     / \  \   |
    //    d   e  f  g(x)
    a->append(b);
    a->append(c);
    b->append(d);
    b->append(e);
    b->append(f);
    c->append(g);

    for(const auto& layer : allLayers) {
        EXPECT_TRUE(layer->getDebugSubtreeNeedsAddToScene().value());
    }

    for(const auto& layer : allLayers) {
        layer->debugMarkClean();
    }

    for(const auto& layer : allLayers) {
        EXPECT_FALSE(layer->getDebugSubtreeNeedsAddToScene().value());
    }

    b->markNeedsAddToScene();
    a->updateSubtreeNeedsAddToScene();

    EXPECT_TRUE(a->getDebugSubtreeNeedsAddToScene().value());
    EXPECT_TRUE(b->getDebugSubtreeNeedsAddToScene().value());
    EXPECT_FALSE(c->getDebugSubtreeNeedsAddToScene().value());
    EXPECT_FALSE(d->getDebugSubtreeNeedsAddToScene().value());
    EXPECT_FALSE(e->getDebugSubtreeNeedsAddToScene().value());
    EXPECT_FALSE(f->getDebugSubtreeNeedsAddToScene().value());
    EXPECT_FALSE(g->getDebugSubtreeNeedsAddToScene().value());

    g->markNeedsAddToScene();
    a->updateSubtreeNeedsAddToScene();

    EXPECT_TRUE(a->getDebugSubtreeNeedsAddToScene().value());
    EXPECT_TRUE(b->getDebugSubtreeNeedsAddToScene().value());
    EXPECT_TRUE(c->getDebugSubtreeNeedsAddToScene().value());
    EXPECT_FALSE(d->getDebugSubtreeNeedsAddToScene().value());
    EXPECT_FALSE(e->getDebugSubtreeNeedsAddToScene().value());
    EXPECT_FALSE(f->getDebugSubtreeNeedsAddToScene().value());
    EXPECT_TRUE(g->getDebugSubtreeNeedsAddToScene().value());
#endif
}

TEST(LayerTest, followerLayersAreAlwaysDirty) {
#ifdef NDEBUG
    GTEST_SKIP() << "This test is skipped in release mode.";
#else
    auto link = std::make_shared<LayerLink>();
    auto leaderLayer = std::make_shared<LeaderLayer>(link);
    auto followerLayer = std::make_shared<FollowerLayer>(link);
    leaderLayer->debugMarkClean();
    followerLayer->debugMarkClean();
    leaderLayer->updateSubtreeNeedsAddToScene();
    followerLayer->updateSubtreeNeedsAddToScene();
    EXPECT_TRUE(followerLayer->getDebugSubtreeNeedsAddToScene().value());
#endif
}

TEST(LayerTest, leaderLayersNotDirtyWhenConnectedToFollowerLayer) {
#ifdef NDEBUG
    GTEST_SKIP() << "This test is skipped in release mode.";
#else
    auto root = std::make_shared<ContainerLayer>();
    int tmp = 1;
    root->attach(&tmp);

    auto link = std::make_shared<LayerLink>();
    auto leaderLayer = std::make_shared<LeaderLayer>(link);
    auto followerLayer = std::make_shared<FollowerLayer>(link);

    root->append(leaderLayer);
    root->append(followerLayer);

    leaderLayer->debugMarkClean();
    followerLayer->debugMarkClean();
    leaderLayer->updateSubtreeNeedsAddToScene();
    followerLayer->updateSubtreeNeedsAddToScene();
    EXPECT_FALSE(leaderLayer->getDebugSubtreeNeedsAddToScene().value());
#endif
}

TEST(LayerTest, leaderLayersAreNotDirtyWhenAllFollowersDisconnects) {
#ifdef NDEBUG
    GTEST_SKIP() << "This test is skipped in release mode.";
#else
    auto root = std::make_shared<ContainerLayer>();
    int tmp = 1;
    root->attach(&tmp);

    auto link = std::make_shared<LayerLink>();
    auto leaderLayer = std::make_shared<LeaderLayer>(link);
    root->append(leaderLayer);

    leaderLayer->debugMarkClean();
    leaderLayer->updateSubtreeNeedsAddToScene();
    EXPECT_FALSE(leaderLayer->getDebugSubtreeNeedsAddToScene().value());

    auto followerLayer1 = std::make_shared<FollowerLayer>(link);
    root->append(followerLayer1);
    leaderLayer->debugMarkClean();
    leaderLayer->updateSubtreeNeedsAddToScene();
    EXPECT_FALSE(leaderLayer->getDebugSubtreeNeedsAddToScene().value());

    auto followerLayer2 = std::make_shared<FollowerLayer>(link);
    root->append(followerLayer2);
    leaderLayer->debugMarkClean();
    leaderLayer->updateSubtreeNeedsAddToScene();
    EXPECT_FALSE(leaderLayer->getDebugSubtreeNeedsAddToScene().value());

    followerLayer2->remove();
    leaderLayer->debugMarkClean();
    leaderLayer->updateSubtreeNeedsAddToScene();
    EXPECT_FALSE(leaderLayer->getDebugSubtreeNeedsAddToScene().value());
#endif
}

TEST(LayerTest, depthFirstIterateChildren) {
    auto a = std::make_shared<ContainerLayer>();
    auto b = std::make_shared<ContainerLayer>();
    auto c = std::make_shared<ContainerLayer>();
    auto d = std::make_shared<ContainerLayer>();
    auto e = std::make_shared<ContainerLayer>();
    auto f = std::make_shared<ContainerLayer>();
    auto g = std::make_shared<ContainerLayer>();
    
    auto h = std::make_shared<PictureLayer>(Rect::zero);
    auto i = std::make_shared<PictureLayer>(Rect::zero);
    auto j = std::make_shared<PictureLayer>(Rect::zero);

    // The tree is like the following:
    //        a____
    //       /     \
    //      b___    c
    //     / \  \   |
    //    d   e  f  g
    //   / \        |
    //  h   i       j
    a->append(b);
    a->append(c);
    b->append(d);
    b->append(e);
    b->append(f);
    c->append(g);
    d->append(h);
    d->append(i);
    g->append(j);

    std::vector<std::shared_ptr<Layer>> expect1;
    expect1.push_back(b);
    expect1.push_back(d);
    expect1.push_back(h);
    expect1.push_back(i);
    expect1.push_back(e);
    expect1.push_back(f);
    expect1.push_back(c);
    expect1.push_back(g);
    expect1.push_back(j);

    auto res1 =  a->depthFirstIterateChildren();
    EXPECT_EQ(res1.size(), expect1.size());

    for (size_t i = 0; i < res1.size(); ++i) {
        EXPECT_TRUE((res1[i].get() == expect1[i].get()));
    }

    d->remove();
    //        a____
    //       /     \
    //      b___    c
    //       \  \   |
    //        e  f  g
    //              |
    //              j

    std::vector<std::shared_ptr<Layer>> expect2;
    expect2.push_back(b);
    expect2.push_back(e);
    expect2.push_back(f);
    expect2.push_back(c);
    expect2.push_back(g);
    expect2.push_back(j);

    auto res2 =  a->depthFirstIterateChildren();
    EXPECT_EQ(res2.size(), expect2.size());

    for (size_t i = 0; i < res2.size(); ++i) {
        EXPECT_TRUE((res2[i].get() == expect2[i].get()));
    }
}

void checkNeedsAddToScene(std::shared_ptr<Layer> layer, std::function<void()> mutateCallback) {
#ifdef NDEBUG
    GTEST_SKIP() << "This test is skipped in release mode.";
#else
    layer->debugMarkClean();
    layer->updateSubtreeNeedsAddToScene();
    EXPECT_FALSE(layer->getDebugSubtreeNeedsAddToScene().value());
    mutateCallback();
    layer->updateSubtreeNeedsAddToScene();
    EXPECT_TRUE(layer->getDebugSubtreeNeedsAddToScene().value());
#endif
}

TEST(LayerTest, OffsetLayerTriggersNeedsAddToScene) {
    auto layer = std::make_shared<OffsetLayer>();
    checkNeedsAddToScene(layer, [&]() {
      layer->setOffset(Offset(1, 1));
    });
}

TEST(LayerTest, PictureLayerTriggersNeedsAddToScene) {
    auto pictureLayer = std::make_shared<PictureLayer>(Rect::zero);
    // TODO

    pictureLayer->setIsComplexHint(false);
    checkNeedsAddToScene(pictureLayer, [&]() {
        pictureLayer->setIsComplexHint(true);
    });

    pictureLayer->setWillChangeHint(false);
    checkNeedsAddToScene(pictureLayer, [&]() {
        pictureLayer->setWillChangeHint(true);
    });
}

const Rect unitRect = Rect::fromLTRB(0, 0, 1, 1);

TEST(LayerTest, PerformanceOverlayLayerTriggersNeedsAddToScene) {
    auto layer = std::make_shared<PerformanceOverlayLayer>(Rect::zero, 0, 0, false, false);
    checkNeedsAddToScene(layer, [&]() {
      layer->setOverlayRect(unitRect);
    });
}

TEST(LayerTest, ClipRectLayerTriggersNeedsAddToScene) {
    auto layer = std::make_shared<ClipRectLayer>(Rect::zero);
    checkNeedsAddToScene(layer, [&]() {
      layer->setClipRect(unitRect);
    });
    checkNeedsAddToScene(layer, [&]() {
      layer->setClipBehavior(Clip::ANTI_ALIAS_WITH_SAVE_LAYER);
    });
}

TEST(LayerTest, ClipRRectLayerTriggersNeedsAddToScene) {
    auto layer = std::make_shared<ClipRRectLayer>(RRect::zero);
    checkNeedsAddToScene(layer, [&]() {
      layer->setClipRRect(RRect::fromRectAndRadius(unitRect, Radius::zero));
    });
    checkNeedsAddToScene(layer, [&]() {
      layer->setClipBehavior(Clip::ANTI_ALIAS_WITH_SAVE_LAYER);
    });
}

// [TODO] Path::Create2 can not be used isolated
// TEST(LayerTest, ClipPathTriggersNeedsAddToScene) {
//     auto path = Path::Create2();
//     auto layer = std::make_shared<ClipPathLayer>(path);
//     checkNeedsAddToScene(layer, [&]() {
//         auto newPath = Path::Create2();
//         newPath->addRect2(unitRect);
//         layer->setClipPath(newPath);
//     });
//     checkNeedsAddToScene(layer, [&]() {
//         layer->setClipBehavior(Clip::ANTI_ALIAS_WITH_SAVE_LAYER);
//     });
// }

TEST(LayerTest, OpacityLayerTriggersNeedsAddToScene) {
    auto layer = std::make_shared<OpacityLayer>(0);
    checkNeedsAddToScene(layer, [&]() {
        layer->setAlpha(1);
    });
    checkNeedsAddToScene(layer, [&]() {
        layer->setOffset(Offset(1, 1));
    });
}

TEST(LayerTest, ColorFilterLayerTriggersNeedsAddToScene) {
    auto colorFilter = std::make_shared<ColorFilter>(Color(0xFFFF0000), BlendMode::COLOR);
    auto layer = std::make_shared<ColorFilterLayer>(colorFilter);
    checkNeedsAddToScene(layer, [&]() {
        auto colorFilter2 = std::make_shared<ColorFilter>(Color(0xFF00FF00), BlendMode::COLOR);
        layer->setColorFilter(colorFilter2);
    });
}

TEST(LayerTest, PictureLayerNotCallDisposeUnlessRefcountIs0) {
#ifdef NDEBUG
    GTEST_SKIP() << "This test is skipped in release mode.";
#else
    auto layer = std::make_shared<PictureLayer>(Rect::zero);
    EXPECT_EQ(layer->getDebugHandleCount(), 0);
    layer->dispose();
    EXPECT_TRUE(layer->getDebugDisposed());

    layer = std::make_shared<PictureLayer>(Rect::zero);
    LayerHandle<PictureLayer> handle(layer);
    EXPECT_EQ(layer->getDebugHandleCount(), 1);
    
    EXPECT_DEATH(layer->dispose(),""); // 断言失败
    handle.setLayer(nullptr);
    EXPECT_EQ(layer->getDebugHandleCount(), 0);
    EXPECT_TRUE(layer->getDebugDisposed());
    // already disposed.
    EXPECT_DEATH(layer->dispose(),""); // 断言失败
#endif
}

TEST(LayerTest, LayerAppendOrRemoveIncreasesOrDecreasesHandleCount) {
#ifdef NDEBUG
    GTEST_SKIP() << "This test is skipped in release mode.";
#else
    auto layer = std::make_shared<PictureLayer>(Rect::zero);
    auto parent = std::make_shared<ContainerLayer>();
    EXPECT_EQ(layer->getDebugHandleCount(), 0);
    EXPECT_FALSE(layer->getDebugDisposed());

    parent->append(layer);
    EXPECT_EQ(layer->getDebugHandleCount(), 1);
    EXPECT_FALSE(layer->getDebugDisposed());
    layer->remove();
    EXPECT_EQ(layer->getDebugHandleCount(), 0);
    EXPECT_TRUE(layer->getDebugDisposed());
#endif
}

class ConcreteLayer : public Layer {
public:
    void addToScene(SceneBuilder& builder) override {}
};

TEST(LayerTest, LayerHandleDisposesTheLayer) {
#ifdef NDEBUG
    GTEST_SKIP() << "This test is skipped in release mode.";
#else
    auto layer = std::make_shared<ConcreteLayer>();
    auto layer2 = std::make_shared<ConcreteLayer>();
    EXPECT_EQ(layer->getDebugHandleCount(), 0);
    EXPECT_EQ(layer2->getDebugHandleCount(), 0);

    LayerHandle<ConcreteLayer> holder = LayerHandle<ConcreteLayer>(layer);
    EXPECT_EQ(layer->getDebugHandleCount(), 1);
    EXPECT_FALSE(layer->getDebugDisposed());
    EXPECT_EQ(layer2->getDebugHandleCount(), 0);
    EXPECT_FALSE(layer2->getDebugDisposed());

    holder.setLayer(layer);
    EXPECT_EQ(layer->getDebugHandleCount(), 1);
    EXPECT_FALSE(layer->getDebugDisposed());
    EXPECT_EQ(layer2->getDebugHandleCount(), 0);
    EXPECT_FALSE(layer2->getDebugDisposed());

    holder.setLayer(layer2);
    EXPECT_EQ(layer->getDebugHandleCount(), 0);
    EXPECT_TRUE(layer->getDebugDisposed());
    EXPECT_EQ(layer2->getDebugHandleCount(), 1);
    EXPECT_FALSE(layer2->getDebugDisposed());

    holder.setLayer(nullptr);
    EXPECT_EQ(layer->getDebugHandleCount(), 0);
    EXPECT_TRUE(layer->getDebugDisposed());
    EXPECT_EQ(layer2->getDebugHandleCount(), 0);
    EXPECT_TRUE(layer2->getDebugDisposed());

    EXPECT_DEATH(holder.setLayer(layer),""); // 断言失败
#endif
}

// [TODO] Path::Create2 can not be used isolated
// TEST(LayerTest, LayersDescribeClipBounds) {
//     auto layer = std::make_shared<ContainerLayer>();
//     EXPECT_EQ(layer->describeClipBounds(), std::nullopt);
// 
//     Rect bounds = Rect::fromLTRB(10, 10, 20, 20);
//     RRect rbounds = RRect::fromRectXY(bounds, 2, 2);
// 
//     layer = std::make_shared<ClipRectLayer>(bounds);
//     EXPECT_EQ(layer->describeClipBounds().value(), bounds);
// 
//     layer = std::make_shared<ClipRRectLayer>(rbounds);
//     EXPECT_EQ(layer->describeClipBounds().value(), rbounds.outerRect());
// 
//     auto path = Path::Create2();
//     path->addRect2(bounds);
//     layer = std::make_shared<ClipPathLayer>(path);
//     EXPECT_EQ(layer->describeClipBounds().value(), bounds);
// }

TEST(LayerTest, SubtreeHasCompositionCallbacks) {
    auto root = std::make_shared<ContainerLayer>();
    EXPECT_FALSE(root->getSubtreeHasCompositionCallbacks());

    std::vector<VoidCallback> cancellationCallbacks;
    cancellationCallbacks.push_back(root->addCompositionCallback([](std::shared_ptr<Layer> layerTemp){}));
    EXPECT_TRUE(root->getSubtreeHasCompositionCallbacks());

    auto a1 = std::make_shared<ContainerLayer>();
    auto a2 = std::make_shared<ContainerLayer>();
    auto b1 = std::make_shared<ContainerLayer>();
    root->append(a1);
    root->append(a2);
    a1->append(b1);

    EXPECT_TRUE(root->getSubtreeHasCompositionCallbacks());
    EXPECT_FALSE(a1->getSubtreeHasCompositionCallbacks());
    EXPECT_FALSE(a2->getSubtreeHasCompositionCallbacks());
    EXPECT_FALSE(b1->getSubtreeHasCompositionCallbacks());
    cancellationCallbacks.push_back(b1->addCompositionCallback([](std::shared_ptr<Layer> layerTemp){}));

    EXPECT_TRUE(root->getSubtreeHasCompositionCallbacks());
    EXPECT_TRUE(a1->getSubtreeHasCompositionCallbacks());
    EXPECT_FALSE(a2->getSubtreeHasCompositionCallbacks());
    EXPECT_TRUE(b1->getSubtreeHasCompositionCallbacks());

    cancellationCallbacks[0]();
    EXPECT_TRUE(root->getSubtreeHasCompositionCallbacks());
    EXPECT_TRUE(a1->getSubtreeHasCompositionCallbacks());
    EXPECT_FALSE(a2->getSubtreeHasCompositionCallbacks());
    EXPECT_TRUE(b1->getSubtreeHasCompositionCallbacks());

    cancellationCallbacks[1]();
    EXPECT_FALSE(root->getSubtreeHasCompositionCallbacks());
    EXPECT_FALSE(a1->getSubtreeHasCompositionCallbacks());
    EXPECT_FALSE(a2->getSubtreeHasCompositionCallbacks());
    EXPECT_FALSE(b1->getSubtreeHasCompositionCallbacks());
}

TEST(LayerTest, SubtreeHasCompositionCallbacksRemoveChild) {
    auto root = std::make_shared<ContainerLayer>();
    EXPECT_FALSE(root->getSubtreeHasCompositionCallbacks());

    auto a1 = std::make_shared<ContainerLayer>();
    auto a2 = std::make_shared<ContainerLayer>();
    auto b1 = std::make_shared<ContainerLayer>();
    root->append(a1);
    root->append(a2);
    a1->append(b1);

    EXPECT_FALSE(root->getSubtreeHasCompositionCallbacks());
    EXPECT_FALSE(a1->getSubtreeHasCompositionCallbacks());
    EXPECT_FALSE(a2->getSubtreeHasCompositionCallbacks());
    EXPECT_FALSE(b1->getSubtreeHasCompositionCallbacks());

    b1->addCompositionCallback([](std::shared_ptr<Layer> layerTemp){});

    EXPECT_TRUE(root->getSubtreeHasCompositionCallbacks());
    EXPECT_TRUE(a1->getSubtreeHasCompositionCallbacks());
    EXPECT_FALSE(a2->getSubtreeHasCompositionCallbacks());
    EXPECT_TRUE(b1->getSubtreeHasCompositionCallbacks());

    b1->remove();
    EXPECT_FALSE(root->getSubtreeHasCompositionCallbacks());
    EXPECT_FALSE(a1->getSubtreeHasCompositionCallbacks());
    EXPECT_FALSE(a2->getSubtreeHasCompositionCallbacks());
    EXPECT_TRUE(b1->getSubtreeHasCompositionCallbacks());
}

TEST(LayerTest, ObserveLayerTreeCompositionDetachTriggersCallback) {
    auto root = std::make_shared<ContainerLayer>();
    
    auto a1 = std::make_shared<ContainerLayer>();
    auto a2 = std::make_shared<ContainerLayer>();
    auto b1 = std::make_shared<ContainerLayer>();
    root->append(a1);
    root->append(a2);
    a1->append(b1);

    bool compositedB1 = false;

    b1->addCompositionCallback([&](std::shared_ptr<Layer> layer){
        compositedB1 = true;
    });

    int tmp = 1;
    root->attach(&tmp);
    EXPECT_FALSE(compositedB1);
    root->detach();
    EXPECT_TRUE(compositedB1);
}

TEST(LayerTest, ObserverCountCorrectlyMaintained) { 
    auto root = std::make_shared<ContainerLayer>();
    auto a1 = std::make_shared<ContainerLayer>();
    root->append(a1);

    EXPECT_FALSE(root->getSubtreeHasCompositionCallbacks());
    EXPECT_FALSE(a1->getSubtreeHasCompositionCallbacks());

    VoidCallback remover1 = a1->addCompositionCallback([](std::shared_ptr<Layer> layerTemp){});
    VoidCallback remover2 = a1->addCompositionCallback([](std::shared_ptr<Layer> layerTemp){});

    EXPECT_TRUE(root->getSubtreeHasCompositionCallbacks());
    EXPECT_TRUE(a1->getSubtreeHasCompositionCallbacks());

    remover1();

    EXPECT_TRUE(root->getSubtreeHasCompositionCallbacks());
    EXPECT_TRUE(a1->getSubtreeHasCompositionCallbacks());

    remover2();

    EXPECT_FALSE(root->getSubtreeHasCompositionCallbacks());
    EXPECT_FALSE(a1->getSubtreeHasCompositionCallbacks());
}

TEST(LayerTest, DoubleRemovingAObserveCallbackThrows) {
    auto root = std::make_shared<ContainerLayer>();

    VoidCallback callback = root->addCompositionCallback([](std::shared_ptr<Layer> layerTemp){});
    callback();
    #ifdef NDEBUG
        // GTEST_SKIP() << "This test is skipped in release mode.";
    #else
        EXPECT_DEATH(callback(),""); // 断言失败
    #endif
}

TEST(LayerTest, RemovingAnObserveCallbackOnADisposedLayerDoesNotThrow) {
    auto root = std::make_shared<ContainerLayer>();
    VoidCallback callback = root->addCompositionCallback([](std::shared_ptr<Layer> layerTemp){});
    root->dispose();

    callback();
}

TEST(LayerTest, LayerTypesThatSupportRasterization) {
    auto offsetLayer = std::make_shared<OffsetLayer>();
    auto opacityLayer = std::make_shared<OpacityLayer>();
    auto clipRectLayer = std::make_shared<ClipRectLayer>();
    auto clipRRectLayer = std::make_shared<ClipRRectLayer>();
    auto imageFilterLayer = std::make_shared<ImageFilterLayer>();
    auto backdropFilterLayer = std::make_shared<BackdropFilterLayer>();
    auto colorFilterLayer = std::make_shared<ColorFilterLayer>();
    auto shaderMaskLayer = std::make_shared<ShaderMaskLayer>();
    auto textureLayer = std::make_shared<TextureLayer>(Rect::zero, 1);
    EXPECT_TRUE(offsetLayer->supportsRasterization());
    EXPECT_TRUE(opacityLayer->supportsRasterization());
    EXPECT_TRUE(clipRectLayer->supportsRasterization());
    EXPECT_TRUE(clipRRectLayer->supportsRasterization());
    EXPECT_TRUE(imageFilterLayer->supportsRasterization());
    EXPECT_TRUE(backdropFilterLayer->supportsRasterization());
    EXPECT_TRUE(colorFilterLayer->supportsRasterization());
    EXPECT_TRUE(shaderMaskLayer->supportsRasterization());
    EXPECT_TRUE(textureLayer->supportsRasterization());

    auto platformViewLayer = std::make_shared<PlatformViewLayer>(Rect::zero, 1);
    EXPECT_FALSE(platformViewLayer->supportsRasterization());
}
} // namespace keels