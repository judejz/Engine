#include <gtest/gtest.h>
#include <cmath>
#include "flutter/lib/painting/matrix_utils.h"

namespace keels {
TEST(MatrixUtilsTest, TransformRect_handles_very_large_finite_values) {
  Rect evilRect = Rect::fromLTRB(0.0, -std::numeric_limits<double>::max(),
                                 800.0, std::numeric_limits<double>::max());
  Matrix4 transform = Matrix4::identity();
  transform.translate(10.0);
  Rect transformedRect = MatrixUtils::transformRect(transform, evilRect);
  EXPECT_TRUE(std::isfinite(transformedRect.left) &&
              std::isfinite(transformedRect.top) &&
              std::isfinite(transformedRect.right) &&
              std::isfinite(transformedRect.bottom));
}

TEST(MatrixUtilsTest, MatrixUtils_getAsTranslation) {
  Matrix4 test = Matrix4::identity();
  EXPECT_EQ(MatrixUtils::getAsTranslation(test), Offset::zero);

  test = Matrix4::zero();
  EXPECT_EQ(MatrixUtils::getAsTranslation(test), std::nullopt);

  test = Matrix4::rotationX(1.0);
  EXPECT_EQ(MatrixUtils::getAsTranslation(test), std::nullopt);

  test = Matrix4::rotationZ(1.0);
  EXPECT_EQ(MatrixUtils::getAsTranslation(test), std::nullopt);

  test = Matrix4::translationValues(1.0, 2.0, 0.0);
  EXPECT_EQ(MatrixUtils::getAsTranslation(test), Offset(1.0, 2.0));

  test = Matrix4::translationValues(1.0, 2.0, 3.0);
  EXPECT_EQ(MatrixUtils::getAsTranslation(test), std::nullopt);

  test = Matrix4::identity();
  EXPECT_EQ(MatrixUtils::getAsTranslation(test), Offset::zero);

  test.rotateX(2.0);
  EXPECT_EQ(MatrixUtils::getAsTranslation(test), std::nullopt);

  test = Matrix4::identity();
  EXPECT_EQ(MatrixUtils::getAsTranslation(test), Offset::zero);

  test.scale(2.0);
  EXPECT_EQ(MatrixUtils::getAsTranslation(test), std::nullopt);

  test = Matrix4::identity();
  EXPECT_EQ(MatrixUtils::getAsTranslation(test), Offset::zero);

  test.translate(2.0, -2.0);
  EXPECT_EQ(MatrixUtils::getAsTranslation(test), Offset(2.0, -2.0));
  test.translate(4.0, 8.0);
  EXPECT_EQ(MatrixUtils::getAsTranslation(test), Offset(6.0, 6.0));
}

TEST(MatrixUtilsTest, MatrixUtils_cylindricalProjectionTransform_identity) {
  Matrix4 initialState =
      MatrixUtils::createCylindricalProjectionTransform(0.0, 0.0, 0.0);
  EXPECT_EQ(initialState, Matrix4::identity());
}

TEST(MatrixUtilsTest,
     MatrixUtils_cylindricalProjectionTransform_rotate_with_no_radius) {
  Matrix4 simpleRotate =
      MatrixUtils::createCylindricalProjectionTransform(0.0, M_PI / 2.0, 0.0);
  EXPECT_EQ(simpleRotate, Matrix4::rotationX(M_PI / 2.0));
}

TEST(MatrixUtilsTest,
     MatrixUtils_cylindricalProjectionTransform_radius_does_not_change_scale) {
  Matrix4 noRotation =
      MatrixUtils::createCylindricalProjectionTransform(1000000.0, 0.0, 0.0);
  EXPECT_EQ(noRotation, Matrix4::identity());
}

TEST(MatrixUtilsTest,
     MatrixUtils_cylindricalProjectionTransform_calculation_spot_check) {
  Matrix4 actual =
      MatrixUtils::createCylindricalProjectionTransform(100.0, M_PI / 3.0);
  EXPECT_NEAR(actual[0][0], 1.0, 0.0001);
  EXPECT_NEAR(actual[1][1], 0.5, 0.0001);
  EXPECT_NEAR(actual[2][1], 0.8660254037844386, 0.0001);
  EXPECT_NEAR(actual[3][1], -0.0008660254037844386, 0.0001);
  EXPECT_NEAR(actual[1][2], -0.8660254037844386, 0.0001);
  EXPECT_NEAR(actual[2][2], 0.5, 0.0001);
  EXPECT_NEAR(actual[3][2], -0.0005, 0.0001);
  EXPECT_NEAR(actual[1][3], -86.60254037844386, 0.0001);
  EXPECT_NEAR(actual[2][3], -50.0, 0.0001);
  EXPECT_NEAR(actual[3][3], 1.05, 0.0001);
}

TEST(MatrixUtilsTest, MatrixUtils_forceToPoint) {
  Offset forcedOffset = Offset(20.0, -30.0);
  Matrix4 forcedTransform = MatrixUtils::forceToPoint(forcedOffset);
  EXPECT_EQ(MatrixUtils::transformPoint(forcedTransform, forcedOffset),
            forcedOffset);
  EXPECT_EQ(MatrixUtils::transformPoint(forcedTransform, Offset::zero),
            forcedOffset);
  EXPECT_EQ(MatrixUtils::transformPoint(forcedTransform, Offset(1.0, 1.0)),
            forcedOffset);
  EXPECT_EQ(MatrixUtils::transformPoint(forcedTransform, Offset(-1.0, -1.0)),
            forcedOffset);
  EXPECT_EQ(MatrixUtils::transformPoint(forcedTransform, Offset(-20.0, 30.0)),
            forcedOffset);
  EXPECT_EQ(
      MatrixUtils::transformPoint(forcedTransform, Offset(-1.2344, 1422434.23)),
      forcedOffset);
}

TEST(MatrixUtilsTest, MatrixUtils_transformRect_with_no_perspective_wEqual1) {
  Rect rectangle20x20 = Rect::fromLTRB(10.0, 20.0, 30.0, 40.0);
  // Identity
  EXPECT_EQ(MatrixUtils::transformRect(Matrix4::identity(), rectangle20x20),
            rectangle20x20);
  // 2D Scaling
  EXPECT_EQ(MatrixUtils::transformRect(Matrix4::diagonal3Values(2, 2, 2),
                                       rectangle20x20),
            Rect::fromLTRB(20.0, 40.0, 60.0, 80.0));
  // Rotation
  Rect golden = Rect::fromLTRB(-40.0, 10.0, -20.0, 30.0);
  Rect result = MatrixUtils::transformRect(Matrix4::rotationZ(M_PI / 2.0),
                                           rectangle20x20);
  EXPECT_NEAR(result.left, golden.left, 0.00001);
  EXPECT_NEAR(result.top, golden.top, 0.00001);
  EXPECT_NEAR(result.right, golden.right, 0.00001);
  EXPECT_NEAR(result.bottom, golden.bottom, 0.00001);
}

double _min4(double a, double b, double c, double d) {
  return std::min(a, std::min(b, std::min(c, d)));
}

double _max4(double a, double b, double c, double d) {
  return std::max(a, std::max(b, std::max(c, d)));
}

Offset _transformPoint(const Matrix4& transform, const Offset& point) {
  Vector3 position3(point.dx(), point.dy(), 0.0);
  Vector3 transformed3 = transform.perspectiveTransform(position3);
  return Offset(transformed3.x, transformed3.y);
}

// Function to transform a rectangle by transforming each of its points.
Rect _vectorWiseTransformRect(const Matrix4& transform, const Rect& rect) {
  Offset point1 = _transformPoint(transform, Offset(rect.left, rect.top));
  Offset point2 = _transformPoint(transform, Offset(rect.right, rect.top));
  Offset point3 = _transformPoint(transform, Offset(rect.left, rect.bottom));
  Offset point4 = _transformPoint(transform, Offset(rect.right, rect.bottom));

  return Rect::fromLTRB(_min4(point1.dx(), point2.dx(), point3.dx(), point4.dx()),
                        _min4(point1.dy(), point2.dy(), point3.dy(), point4.dy()),
                        _max4(point1.dx(), point2.dx(), point3.dx(), point4.dx()),
                        _max4(point1.dy(), point2.dy(), point3.dy(), point4.dy()));
}


TEST(MatrixUtilsTest, MatrixUtils_transformRect_with_perspective_wNotEqual1) {
  Matrix4 transform =
      MatrixUtils::createCylindricalProjectionTransform(10.0, M_PI / 8.0, 0.3);
  for (int i = 1; i < 10000; i++) {
    Rect rect = Rect::fromLTRB(11.0 * i, 12.0 * i, 15.0 * i, 18.0 * i);
    Rect golden = _vectorWiseTransformRect(transform, rect);
    Rect result = MatrixUtils::transformRect(transform, rect);
    EXPECT_NEAR(result.left, golden.left, 0.00001);
    EXPECT_NEAR(result.top, golden.top, 0.00001);
    EXPECT_NEAR(result.right, golden.right, 0.00001);
    EXPECT_NEAR(result.bottom, golden.bottom, 0.00001);
  }
}
}  // namespace keels