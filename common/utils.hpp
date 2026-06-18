#pragma once

#include <cmath>
#include <functional>
#include <iostream>
#include <stdexcept>
#include <vector>

namespace ppt {

constexpr double EPS = 1e-12;

inline double absError(double exact, double approx) {
    return std::fabs(exact - approx);
}

inline double relError(double exact, double approx) {
    if (std::fabs(exact) < EPS) {
        return absError(exact, approx);
    }
    return std::fabs((exact - approx) / exact);
}

using Matrix = std::vector<std::vector<double>>;
using Vector = std::vector<double>;

inline void printVector(const Vector& v, const char* name = "v") {
    std::cout << name << " = [";
    for (size_t i = 0; i < v.size(); ++i) {
        std::cout << v[i] << (i + 1 < v.size() ? ", " : "");
    }
    std::cout << "]\n";
}

inline void printMatrix(const Matrix& A, const char* name = "A") {
    std::cout << name << " =\n";
    for (const auto& row : A) {
        std::cout << "  [";
        for (size_t j = 0; j < row.size(); ++j) {
            std::cout << row[j] << (j + 1 < row.size() ? ", " : "");
        }
        std::cout << "]\n";
    }
}

}  // namespace ppt
