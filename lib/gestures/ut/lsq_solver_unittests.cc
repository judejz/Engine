#include "flutter/testing/testing.h"
#include "gtest/gtest.h"
#include "lsq_solver.h"

namespace keels {
namespace testing {
bool approx(double value, double expectation) {
    const double eps = 1e-6;
    return std::abs(value - expectation) < eps;
}

class LeastSquaresSolverTest : public ::testing::Test {};

TEST(LeastSquaresSolverTest, LinearPolynomialToLine) {
    std::vector<double> x = {0.0, 1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0};
    std::vector<double> y = {1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0};
    std::vector<double> w = {1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0};

    keels::LeastSquaresSolver solver(x, y, w);
    std::optional<keels::PolynomialFit> fit = solver.solve(1);

    ASSERT_TRUE(fit.has_value());
    EXPECT_EQ(static_cast<int>(fit->coefficients.size()), 2);
    EXPECT_TRUE(approx(fit->coefficients[0], 1.0));
    EXPECT_TRUE(approx(fit->coefficients[1], 0.0));
    EXPECT_TRUE(approx(fit->confidence, 1.0));
}

TEST(LeastSquaresSolverTest, LinearPolynomialToSlopedLine) {
    std::vector<double> x = {0.0, 1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0};
    std::vector<double> y = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0};
    std::vector<double> w = {1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0};

    keels::LeastSquaresSolver solver(x, y, w);
    std::optional<keels::PolynomialFit> fit = solver.solve(1);

    ASSERT_TRUE(fit.has_value());
    EXPECT_EQ(static_cast<int>(fit->coefficients.size()), 2);
    EXPECT_TRUE(approx(fit->coefficients[0], 1.0));
    EXPECT_TRUE(approx(fit->coefficients[1], 1.0));
    EXPECT_TRUE(approx(fit->confidence, 1.0));
}

TEST(LeastSquaresSolverTest, QuadraticPolynomialToLine) {
    std::vector<double> x = {0.0, 1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0};
    std::vector<double> y = {1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0};
    std::vector<double> w = {1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0};

    keels::LeastSquaresSolver solver(x, y, w);
    std::optional<keels::PolynomialFit> fit = solver.solve(2);

    ASSERT_TRUE(fit.has_value());
    EXPECT_EQ(static_cast<int>(fit->coefficients.size()), 3);
    EXPECT_TRUE(approx(fit->coefficients[0], 1.0));
    EXPECT_TRUE(approx(fit->coefficients[1], 0.0));
    EXPECT_TRUE(approx(fit->coefficients[2], 0.0));
    EXPECT_TRUE(approx(fit->confidence, 1.0));
}

TEST(LeastSquaresSolverTest, QuadraticPolynomialToSlopedLine) {
    std::vector<double> x = {0.0, 1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0};
    std::vector<double> y = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0};
    std::vector<double> w = {1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0};

    keels::LeastSquaresSolver solver(x, y, w);
    std::optional<keels::PolynomialFit> fit = solver.solve(2);

    ASSERT_TRUE(fit.has_value());
    EXPECT_EQ(static_cast<int>(fit->coefficients.size()), 3);
    EXPECT_TRUE(approx(fit->coefficients[0], 1.0));
    EXPECT_TRUE(approx(fit->coefficients[1], 1.0));
    EXPECT_TRUE(approx(fit->confidence, 1.0));
}

TEST(PolynomialFitTest, toString) {
    keels::PolynomialFit fit(2);
    fit.coefficients[0] = 123.45;
    fit.coefficients[1] = 54.321;
    fit.coefficients[2] = 1.3579;
    fit.confidence = 0.9876;
    EXPECT_EQ(fit.toString(), "PolynomialFit([123, 54.3, 1.36], confidence: 0.988)");
}
}  // namespace testing
}  // namespace keels