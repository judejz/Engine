#include "layer.h"
#include <gtest/gtest.h>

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
}

TEST(LayerTest, updateSubtreeNeedsAddToSceneNeedsAddToScene) {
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
    layer->debugMarkClean();
    layer->updateSubtreeNeedsAddToScene();
    EXPECT_FALSE(layer->getDebugSubtreeNeedsAddToScene().value());
    mutateCallback();
    layer->updateSubtreeNeedsAddToScene();
    EXPECT_TRUE(layer->getDebugSubtreeNeedsAddToScene().value());
}

TEST(LayerTest, OffsetLayerTriggersNeedsAddToScene) {
    auto layer = std::make_shared<OffsetLayer>();
    checkNeedsAddToScene(layer, [&]() {
      layer->setOffset(Offset(1, 1));
    });
}

const Rect unitRect = Rect::fromLTRB(0, 0, 1, 1);

TEST(LayerTest, ClipRectLayerTriggersNeedsAddToScene) {
    auto layer = std::make_shared<ClipRectLayer>(Rect::zero);
    checkNeedsAddToScene(layer, [&]() {
      layer->setClipRect(unitRect);
    });
    checkNeedsAddToScene(layer, [&]() {
      layer->setClipBehavior(Clip::AntiAliasWithSaveLayer);
    });
}

TEST(LayerTest, ClipRRectLayerTriggersNeedsAddToScene) {
    auto layer = std::make_shared<ClipRRectLayer>(RRect::zero);
    checkNeedsAddToScene(layer, [&]() {
      layer->setClipRRect(RRect::fromRectAndRadius(unitRect, Radius::zero));
    });
    checkNeedsAddToScene(layer, [&]() {
      layer->setClipBehavior(Clip::AntiAliasWithSaveLayer);
    });
}

TEST(LayerTest, OpacityLayerTriggersNeedsAddToScene) {
    auto layer = std::make_shared<OpacityLayer>(0);
    checkNeedsAddToScene(layer, [&]() {
        layer->setAlpha(1);
    });
    checkNeedsAddToScene(layer, [&]() {
        layer->setOffset(Offset(1, 1));
    });
}

TEST(LayerTest, PictureLayerNotCallDisposeUnlessRefcountIs0) { // TODO
    auto layer = std::make_shared<PictureLayer>(Rect::zero);
    EXPECT_EQ(layer->getDebugHandleCount(), 0);
    layer->dispose();
    EXPECT_TRUE(layer->getDebugDisposed());

    layer = std::make_shared<PictureLayer>(Rect::zero);
    LayerHandle<PictureLayer> handle(layer);
    EXPECT_EQ(layer->getDebugHandleCount(), 1);
    // layer->dispose();
    // EXPECT_THROW(layer->dispose(), std::logic_error);
    handle.setLayer(nullptr);
    EXPECT_EQ(layer->getDebugHandleCount(), 0);
    EXPECT_TRUE(layer->getDebugDisposed());
    // EXPECT_THROW(layer->dispose(), std::logic_error); // already disposed.
}

TEST(LayerTest, LayerAppendOrRemoveIncreasesOrDecreasesHandleCount) {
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
}

class ConcreteLayer : public Layer {
public:
    void addToScene(SceneBuilder& builder) override {}
};

TEST(LayerTest, LayerHandleDisposesTheLayer) {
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

    // holder.setLayer(layer); TODO
}

TEST(LayerTest, LayersDescribeClipBounds) {
    auto layer = std::make_shared<ContainerLayer>();
    EXPECT_EQ(layer->describeClipBounds(), std::nullopt);

    Rect bounds = Rect::fromLTRB(10, 10, 20, 20);
    RRect rbounds = RRect::fromRectXY(bounds, 2, 2);

    layer = std::make_shared<ClipRectLayer>(bounds);
    EXPECT_EQ(layer->describeClipBounds().value(), bounds);

    layer = std::make_shared<ClipRRectLayer>(rbounds);
    EXPECT_EQ(layer->describeClipBounds().value(), rbounds.outerRect());

    // TODO Path..addRect()
}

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
        GTEST_SKIP() << "This test is skipped in release mode.";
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
} // namespace keels