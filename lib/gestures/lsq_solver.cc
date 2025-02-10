#include "lsq_solver.h"
#include <sstream>
#include <iomanip>
#include <string>

namespace keels {
double& Vector::operator[](size_t index) {
    return data[index];
}

const double& Vector::operator[](size_t index) const {
    return data[index];
}

double Vector::operator*(const Vector& a) const {
    double result = 0.0;
    for (int64_t i = 0; i < static_cast<int64_t>(a.size()); ++i) {
        result += (*this)[i] * a[i];
    }
    return result;
}

size_t Vector::size() const {
    return data.size();
}

double Vector::norm() const {
    double sum = 0.0;
    for (double val : data) {
        sum += val * val;
    }
    return std::sqrt(sum);
}

std::optional<double> Vector::dot(const Vector& other) const {
    if (data.size() != other.size()) {
        return std::nullopt;  // Return nullopt if vectors are not of the same size
    }
    double result = 0.0;
    for (size_t i = 0; i < data.size(); ++i) {
        result += data[i] * other[i];
    }
    return result;
}

double& Matrix::get(size_t row, size_t col) {
    return data[row][col];
}

const double& Matrix::get(size_t row, size_t col) const {
    return data[row][col];
}

void Matrix::set(size_t row, size_t col, double value) {
    data[row][col] = value;
}

Vector Matrix::getRow(size_t row) const {
    return Vector(data[row]);
}

size_t Matrix::rows() const {
    return data.size();
}

size_t Matrix::cols() const {
    return data.empty() ? 0 : data[0].size();
}

std::string PolynomialFit::toString() const {
    std::ostringstream oss;
    for (size_t i = 0; i < coefficients.size(); ++i) {
        oss << std::setprecision(3) << coefficients[i];
        if (i != coefficients.size() - 1) {
            oss << ", ";
        }
    }
    std::ostringstream resultStream;
    resultStream << "PolynomialFit([" << oss.str()
                 << "], confidence: " << std::fixed << std::setprecision(3)
                 << confidence << ")";
    return resultStream.str();
}

LeastSquaresSolver::LeastSquaresSolver(const std::vector<double>& x,
                                       const std::vector<double>& y,
                                       const std::vector<double>& w)
    : x(x), y(y), w(w) {
    if (x.size() != y.size() || y.size() != w.size()) {
        // If sizes don't match, mark as invalid
        valid = false;
    } else {
        valid = true;
    }
}

std::optional<PolynomialFit> LeastSquaresSolver::solve(size_t degree) {
    if (!valid || degree > x.size()) {
        // Not enough data to fit a curve or invalid input.
        return std::nullopt;
    }

    PolynomialFit result(degree);

    // Shorthands for the purpose of notation equivalence to original C++ code.
    const int64_t m = x.size();
    const int64_t n = degree + 1;

    // Expand the X vector to a matrix A, pre-multiplied by the weights.
    Matrix a(n, m);
    for (int64_t h = 0; h < m; ++h) {
        a.set(0, h, w[h]);
        for (int64_t i = 1; i < n; ++i) {
            a.set(i, h, a.get(i - 1, h) * x[h]);
        }
    }

    // Apply the Gram-Schmidt process to A to obtain its QR decomposition.
    Matrix q(n, m);
    Matrix r(n, n);

    for (int64_t j = 0; j < n; ++j) {
        for (int64_t h = 0; h < m; ++h) {
            q.set(j, h, a.get(j, h));
        }

        for (int64_t i = 0; i < j; ++i) {
            auto dot = q.getRow(j).dot(q.getRow(i));
            if (!dot) {
                // Vectors are linearly dependent or zero so no solution.
                return std::nullopt;
            }
            for (int64_t h = 0; h < m; ++h) {
                q.set(j, h, q.get(j, h) - *dot * q.get(i, h));
            }
        }

        double norm = q.getRow(j).norm();
        if (norm < precisionErrorTolerance) {
            // Vectors are linearly dependent or zero so no solution.
            return std::nullopt;
        }

        double inverseNorm = 1.0 / norm;
        for (int64_t h = 0; h < m; ++h) {
            q.set(j, h, q.get(j, h) * inverseNorm);
        }

        for (int64_t i = 0; i < n; ++i) {
            auto dot = q.getRow(j).dot(a.getRow(i));
            if (!dot) {
                // Vectors are linearly dependent or zero so no solution.
                return std::nullopt;
            }
            r.set(j, i, i < j ? 0.0 : *dot);
        }
    }

    // Solve R B = Qt W Y to find B.
    Vector wy(m);
    for (int64_t h = 0; h < m; ++h) {
        wy[h] = y[h] * w[h];
    }

    for (int64_t i = n - 1; i >= 0; --i) {
        auto dot = q.getRow(i).dot(wy);
        if (!dot) {
            // Vectors are linearly dependent or zero so no solution.
            return std::nullopt;  
        }
        result.coefficients[i] = *dot;
        for (int64_t j = n - 1; j > i; --j) {
            result.coefficients[i] -= r.get(i, j) * result.coefficients[j];
        }
        result.coefficients[i] /= r.get(i, i);
    }

    // Calculate the coefficient of determination (confidence).
    double yMean = 0.0;
    for (int64_t h = 0; h < m; ++h) {
        yMean += y[h];
    }
    yMean /= m;

    double sumSquaredError = 0.0;
    double sumSquaredTotal = 0.0;

    for (int64_t h = 0; h < m; ++h) {
        double term = 1.0;
        double err = y[h] - result.coefficients[0];
        for (int64_t i = 1; i < n; ++i) {
            term *= x[h];
            err -= term * result.coefficients[i];
        }
        sumSquaredError += w[h] * w[h] * err * err;
        double v = y[h] - yMean;
        sumSquaredTotal += w[h] * w[h] * v * v;
    }

    result.confidence = sumSquaredTotal <= precisionErrorTolerance
                            ? 1.0
                            : 1.0 - (sumSquaredError / sumSquaredTotal);

    return result;
}
}  // namespace keels