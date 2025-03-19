#include "gtest/gtest.h"
#include "animation.h"
#include "tween.h"
#include <memory>

namespace keels {

// template class Animatable<double>;

TEST(AnimationTest, CreatedFromValueListenable) {
  auto listenable = std::make_shared<ValueNotifier<double>>(0.0);
  auto animation = std::make_shared<ValueListenableDelegateAnimation<double>>(listenable);

  // initial state
  EXPECT_EQ(animation->getStatus(), AnimationStatus::forward);
  EXPECT_DOUBLE_EQ(animation->getValue(), 0.0);

  // update value
  listenable->setValue(1.0);
  EXPECT_DOUBLE_EQ(animation->getValue(), 1.0);

  // listener test
  bool listenerCalled = false;
  auto listener = std::make_shared<VoidCallback>([&]() {
    listenerCalled = true;
  });

  // add listener and test
  animation->addListener(listener);
  listenable->setValue(0.5);
  EXPECT_TRUE(listenerCalled);

  // remove listener and test
  listenerCalled = false;
  animation->removeListener(listener);
  listenable->setValue(0.2);
  EXPECT_FALSE(listenerCalled);
}

TEST(AnimationTest, WithValueTransformer) {
  auto listenable = std::make_shared<ValueNotifier<double>>(0.0);
  auto animation = std::make_shared<ValueListenableDelegateAnimation<double>>(
    listenable,
    [](double input) { return input / 10; }
  );

  // initial value
  EXPECT_DOUBLE_EQ(animation->getValue(), 0.0);

  // valuenotifier test
  listenable->setValue(10.0);
  EXPECT_DOUBLE_EQ(animation->getValue(), 1.0);
}

TEST(AnimationTest, DriveTransformation) {
  auto listenable = std::make_shared<ValueNotifier<double>>(0.5);
  auto animation = std::make_shared<ValueListenableDelegateAnimation<double>>(listenable);  // getValue = 0.5, getStatus = forward

  auto animatable_tmp = std::make_shared<Tween<double>>(0.0, 1.0);
  std::shared_ptr<Animatable<double>> animatable = animatable_tmp;
  // generate animationevaluation
  auto evalutation = animation->drive(animatable);  // = AnimatedEvaluation(animation, animatable)

  // initial value
  EXPECT_EQ(evalutation->getValue(), 0.5);  // = animatable.transform(animation.getValue)
  EXPECT_EQ(evalutation->getStatus(), AnimationStatus::forward);  // = animation.getStatus

  // update value
  listenable->setValue(1.0);
  EXPECT_EQ(evalutation->getValue(), 1.0);

  // listener test
  bool listenerCalled = false;
  auto listener = std::make_shared<VoidCallback>([&]() {
    listenerCalled = true;
  });

  evalutation->addListener(listener);
  listenable->setValue(0.5);
  EXPECT_TRUE(listenerCalled);

  listenerCalled = false;
  evalutation->removeListener(listener);
  listenable->setValue(0.2);
  EXPECT_FALSE(listenerCalled);
}

} // namespace keels