// Copyright 2014 The Flutter Authors. All rights reserved.

#include <gtest/gtest.h>
#include <vector>
#include <memory>
#include "hit_test.h"
#include "matrix4.h"

using namespace keels;

// Custom HitTestResult class that exposes pushTransform, pushOffset, and popTransform methods.
class MyHitTestResult : public HitTestResult {
 public:
  MyHitTestResult() = default;

  HitTestResult wrap(const HitTestResult& result) {
    return HitTestResult(result);
  }

  void publicPushTransform(const Matrix4& transform) {
    pushTransform(transform);
  }

  void publicPushOffset(const Offset& offset) {
    pushOffset(offset);
  }

  void publicPopTransform() {
    popTransform();
  }
};

// Test case class to define preconditions for HitTestResult tests.
class HitTestResultTest : public ::testing::Test {
 protected:
  std::shared_ptr<_DummyHitTestTarget> target1 = std::make_shared<_DummyHitTestTarget>();
  std::shared_ptr<_DummyHitTestTarget> target2 = std::make_shared<_DummyHitTestTarget>();
  std::shared_ptr<_DummyHitTestTarget> target3 = std::make_shared<_DummyHitTestTarget>();
  Matrix4 transform = Matrix4::translationValues(40.0f, 150.0f, 0.0f);
  bool ComparePath(const std::vector<HitTestEntry<HitTestTarget>>& expected, const std::vector<HitTestEntry<HitTestTarget>>& actual) {
    if (expected.size() != actual.size()) {
      std::cout << "Expected size: " << expected.size() << " Actual size: " << actual.size() << std::endl;
      return false;
    }
    for (size_t i = 0; i < expected.size(); i++) {
      if (expected[i].target() == actual[i].target() && 
        expected[i].transform() == actual[i].transform()) {
        continue;
      }
      std::cout << "Expected: " << expected[i].target().get() << std::endl;
      std::cout << "Actual: " << actual[i].target().get() << std::endl;
      expected[i].transform().print();
      actual[i].transform().print();
      return false;
    }
    return true;
  }
};

TEST_F(HitTestResultTest, WrappedHitTestResultGetsHitTestEntryAddedToWrappingHitTestResult) {
  HitTestEntry<HitTestTarget> entry1(target1);
  HitTestEntry<HitTestTarget> entry2(target2);
  HitTestEntry<HitTestTarget> entry3(target3);
  std::vector<HitTestEntry<HitTestTarget>> expectedPath;
  auto son = std::make_shared<MyHitTestResult>();
  son->publicPushTransform(transform);
  std::shared_ptr<HitTestResult> wrapped = son;
  wrapped->add(entry1);

  expectedPath = {entry1};
  EXPECT_TRUE(ComparePath(expectedPath, wrapped->path()));
  EXPECT_EQ(entry1.transform(), transform);

  std::shared_ptr<HitTestResult> wrapping = std::make_shared<HitTestResult>(*wrapped);
  EXPECT_TRUE(ComparePath(wrapping->path(), expectedPath));
  EXPECT_TRUE(ComparePath(wrapping->path(), wrapped->path()));

  wrapping->add(entry2);
  expectedPath = {entry1, entry2};
  EXPECT_TRUE(ComparePath(wrapping->path(), expectedPath));
  EXPECT_TRUE(ComparePath(wrapped->path(), expectedPath));
  EXPECT_EQ(entry2.transform(), transform);

  wrapped->add(entry3);
  expectedPath = {entry1, entry2, entry3};
  EXPECT_EQ(wrapping->path(), expectedPath);
  EXPECT_EQ(wrapped->path(), expectedPath);
  EXPECT_EQ(entry3.transform(), transform);
}

TEST_F(HitTestResultTest, HitTestResultShouldCorrectlyPushAndPopTransforms) {
  auto currentTransform = [](std::shared_ptr<HitTestResult> targetResult) {
      std::shared_ptr<_DummyHitTestTarget> target1 = std::make_shared<_DummyHitTestTarget>();
      HitTestEntry<HitTestTarget> entry(target1);
      targetResult->add(entry);
      return entry.transform();
  };

  std::shared_ptr<MyHitTestResult> result = std::make_shared<MyHitTestResult>();

  Matrix4 m1 = Matrix4::translationValues(10.0f, 20.0f, 0.0f);
  Matrix4 m2 = Matrix4::rotationZ(1.0f);
  Matrix4 m3 = Matrix4::diagonal3Values(1.1f, 1.2f, 1.0f);

  result->publicPushTransform(m1);
  EXPECT_EQ(currentTransform(result), m1);

  result->publicPushTransform(m2);
  EXPECT_EQ(currentTransform(result), m2 * m1);
  EXPECT_EQ(currentTransform(result), m2 * m1); // Test repeated add

  // The `wrapped` is wrapped at [m1, m2]
  std::shared_ptr<MyHitTestResult> wrapped = std::make_shared<MyHitTestResult>(*result);
  EXPECT_EQ(currentTransform(wrapped), m2 * m1);

  result->publicPushTransform(m3);
  EXPECT_EQ(currentTransform(result), m3 * m2 * m1);
  EXPECT_EQ(currentTransform(wrapped), m3 * m2 * m1);

  result->publicPopTransform();
  result->publicPopTransform();
  EXPECT_EQ(currentTransform(result), m1);

  result->publicPopTransform();
  result->publicPushTransform(m3);
  EXPECT_EQ(currentTransform(result), m3);

  result->publicPushTransform(m2);
  EXPECT_EQ(currentTransform(result), m2 * m3);
}

TEST_F(HitTestResultTest, HitTestResultShouldCorrectlyPushAndPopOffsets) {
  auto currentTransform = [](std::shared_ptr<HitTestResult> targetResult) {
      std::shared_ptr<_DummyHitTestTarget> target1 = std::make_shared<_DummyHitTestTarget>();
      HitTestEntry<HitTestTarget> entry(target1);
      targetResult->add(entry);
      return entry.transform();
  };

  std::shared_ptr<MyHitTestResult> result = std::make_shared<MyHitTestResult>();

  Matrix4 m1 = Matrix4::rotationZ(1);
  Matrix4 m2 = Matrix4::diagonal3Values(1.1, 1.2, 1.0);
  Offset o3(10, 20);
  Matrix4 m3 = Matrix4::translationValues(o3.dx(), o3.dy(), 0.0);
  // Test pushing offset as the first element
  result->publicPushOffset(o3);
  EXPECT_EQ(currentTransform(result), m3);
  result->publicPopTransform();

  result->publicPushOffset(o3);
  result->publicPushTransform(m1);
  EXPECT_EQ(currentTransform(result), m1 * m3);
  EXPECT_EQ(currentTransform(result), m1 * m3); // Test repeated add

  // The `wrapped` is wrapped at [m1, m2]
  std::shared_ptr<HitTestResult> wrapped = std::make_shared<HitTestResult>(*result);
  EXPECT_EQ(currentTransform(wrapped), m1 * m3);

  result->publicPushTransform(m2);
  EXPECT_EQ(currentTransform(result), m2 * m1 * m3);
  EXPECT_EQ(currentTransform(wrapped), m2 * m1 * m3);

  result->publicPopTransform();
  result->publicPopTransform();
  result->publicPopTransform();
  EXPECT_EQ(currentTransform(result), Matrix4::identity());

  result->publicPushTransform(m2);
  result->publicPushOffset(o3);
  result->publicPushTransform(m1);

  EXPECT_EQ(currentTransform(result), m1 * m3 * m2);

  result->publicPopTransform();

  EXPECT_EQ(currentTransform(result), m3 * m2);
}