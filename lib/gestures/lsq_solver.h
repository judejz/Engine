#ifndef FLUTTER_LIB_GESTURES_LSQ_SOLVER_H_
#define FLUTTER_LIB_GESTURES_LSQ_SOLVER_H_

#include <cmath>
#include <iostream>
#include <optional>
#include <vector>
namespace keels {
class Vector {
public:
    Vector(size_t size) : data(size, 0.0) {}
    Vector(const std::vector<double>& values) : data(values) {}

    double& operator[](size_t index);

    const double& operator[](size_t index) const;

    double operator*(const Vector& a) const;

    size_t size() const;

    double norm() const;

    std::optional<double> dot(const Vector& other) const;

private:
    std::vector<double> data;
};

class Matrix {
public:
  Matrix(size_t rows, size_t cols)
      : data(rows, std::vector<double>(cols, 0.0)) {}

  double& get(size_t row, size_t col);

  const double& get(size_t row, size_t col) const;

  void set(size_t row, size_t col, double value);

  Vector getRow(size_t row) const;

  size_t rows() const;

  size_t cols() const;

 private:
  std::vector<std::vector<double>> data;
};

class PolynomialFit {
public:
    PolynomialFit(size_t degree)
        : coefficients(degree + 1, 0.0), confidence(0.0) {}
    std::string toString() const;
    
    std::vector<double> coefficients;
    double confidence;
};

class LeastSquaresSolver {
public:
    LeastSquaresSolver(const std::vector<double>& x,
                        const std::vector<double>& y,
                        const std::vector<double>& w);

    std::optional<PolynomialFit> solve(size_t degree);

private:
    const std::vector<double> x;
    const std::vector<double> y;
    const std::vector<double> w;
    bool valid;

    static constexpr double precisionErrorTolerance = 1e-10;
};
}  // namespace keels
#endif  // FLUTTER_LIB_GESTURES_LSQ_SOLVER_H_