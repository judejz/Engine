#include <vector>
#include <cmath>
#include <optional>
#include <iostream>

namespace flutter {
class Vector {
public:
    Vector(size_t size) : data(size, 0.0) {}
    Vector(const std::vector<double>& values) : data(values) {}

    double& operator[](size_t index) {
        return data[index];
    }

    const double& operator[](size_t index) const {
        return data[index];
    }

    size_t size() const {
        return data.size();
    }

    double norm() const {
        double sum = 0.0;
        for (double val : data) {
            sum += val * val;
        }
        return std::sqrt(sum);
    }

    std::optional<double> dot(const Vector& other) const {
        if (data.size() != other.size()) {
            return std::nullopt; // Return nullopt if vectors are not of the same size
        }
        double result = 0.0;
        for (size_t i = 0; i < data.size(); ++i) {
            result += data[i] * other[i];
        }
        return result;
    }

private:
    std::vector<double> data;
};

class Matrix {
public:
    Matrix(size_t rows, size_t cols) : data(rows, std::vector<double>(cols, 0.0)) {}

    double& get(size_t row, size_t col) {
        return data[row][col];
    }

    const double& get(size_t row, size_t col) const {
        return data[row][col];
    }

    void set(size_t row, size_t col, double value) {
        data[row][col] = value;
    }

    Vector getRow(size_t row) const {
        return Vector(data[row]);
    }

    size_t rows() const {
        return data.size();
    }

    size_t cols() const {
        return data.empty() ? 0 : data[0].size();
    }

private:
    std::vector<std::vector<double>> data;
};

class PolynomialFit {
public:
    PolynomialFit(size_t degree) : coefficients(degree + 1, 0.0), confidence(0.0) {}

    std::vector<double> coefficients;
    double confidence;
};

class LeastSquaresSolver {
public:
    LeastSquaresSolver(const std::vector<double>& x, const std::vector<double>& y, const std::vector<double>& w)
        : x(x), y(y), w(w) {
        if (x.size() != y.size() || y.size() != w.size()) {
            // If sizes don't match, mark as invalid
            valid = false;
        } else {
            valid = true;
        }
    }

    std::optional<PolynomialFit> solve(size_t degree) {
        if (!valid || degree > x.size()) {
            // Not enough data to fit a curve or invalid input.
            return std::nullopt;
        }

        PolynomialFit result(degree);

        // Shorthands for the purpose of notation equivalence to original C++ code.
        const int m = x.size();
        const int n = degree + 1;

        // Expand the X vector to a matrix A, pre-multiplied by the weights.
        Matrix a(n, m);
        for (int h = 0; h < m; ++h) {
            a.set(0, h, w[h]);
            for (int i = 1; i < n; ++i) {
                a.set(i, h, a.get(i - 1, h) * x[h]);
            }
        }

        // Apply the Gram-Schmidt process to A to obtain its QR decomposition.
        Matrix q(n, m);
        Matrix r(n, n);

        for (int j = 0; j < n; ++j) {
            for (int h = 0; h < m; ++h) {
                q.set(j, h, a.get(j, h));
            }

            for (int i = 0; i < j; ++i) {
                auto dot = q.getRow(j).dot(q.getRow(i));
                if (!dot) {
                    return std::nullopt; // Vectors are linearly dependent or zero so no solution.
                }
                for (int h = 0; h < m; ++h) {
                    q.set(j, h, q.get(j, h) - *dot * q.get(i, h));
                }
            }

            double norm = q.getRow(j).norm();
            if (norm < precisionErrorTolerance) {
                // Vectors are linearly dependent or zero so no solution.
                return std::nullopt;
            }

            double inverseNorm = 1.0 / norm;
            for (int h = 0; h < m; ++h) {
                q.set(j, h, q.get(j, h) * inverseNorm);
            }

            for (int i = 0; i < n; ++i) {
                auto dot = q.getRow(j).dot(a.getRow(i));
                if (!dot) {
                    return std::nullopt; // Vectors are linearly dependent or zero so no solution.
                }
                r.set(j, i, i < j ? 0.0 : *dot);
            }
        }

        // Solve R B = Qt W Y to find B.
        Vector wy(m);
        for (int h = 0; h < m; ++h) {
            wy[h] = y[h] * w[h];
        }

        for (int i = n - 1; i >= 0; --i) {
            auto dot = q.getRow(i).dot(wy);
            if (!dot) {
                return std::nullopt; // Vectors are linearly dependent or zero so no solution.
            }
            result.coefficients[i] = *dot;
            for (int j = n - 1; j > i; --j) {
                result.coefficients[i] -= r.get(i, j) * result.coefficients[j];
            }
            result.coefficients[i] /= r.get(i, i);
        }

        // Calculate the coefficient of determination (confidence).
        double yMean = 0.0;
        for (int h = 0; h < m; ++h) {
            yMean += y[h];
        }
        yMean /= m;

        double sumSquaredError = 0.0;
        double sumSquaredTotal = 0.0;

        for (int h = 0; h < m; ++h) {
            double term = 1.0;
            double err = y[h] - result.coefficients[0];
            for (int i = 1; i < n; ++i) {
                term *= x[h];
                err -= term * result.coefficients[i];
            }
            sumSquaredError += w[h] * w[h] * err * err;

            double v = y[h] - yMean;
            sumSquaredTotal += w[h] * w[h] * v * v;
        }

        result.confidence = sumSquaredTotal <= precisionErrorTolerance ? 1.0 : 1.0 - (sumSquaredError / sumSquaredTotal);

        return result;
    }

private:
    const std::vector<double> x;
    const std::vector<double> y;
    const std::vector<double> w;
    bool valid;

    static constexpr double precisionErrorTolerance = 1e-10;
};
}  // namespace flutter