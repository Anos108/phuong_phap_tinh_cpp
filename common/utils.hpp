#pragma once

#include <cmath>
#include <functional>
#include <iostream>
#include <stdexcept>
#include <vector>

namespace ppt {

constexpr double EPS = 1e-12;

/**
 * Tính sai số tuyệt đối giữa giá trị đúng và gần đúng
 * @param exact Giá trị chính xác
 * @param approx Giá trị xấp xỉ
 * @return |exact - approx|
 */
inline double absError(double exact, double approx) {
    return std::fabs(exact - approx);
}

/**
 * Tính sai số tương đối so với giá trị đúng
 * @param exact Giá trị chính xác
 * @param approx Giá trị xấp xỉ
 * @return |exact - approx| / |exact|; nếu exact ≈ 0 thì trả về sai số tuyệt đối
 */
inline double relError(double exact, double approx) {
    if (std::fabs(exact) < EPS) {
        return absError(exact, approx);
    }
    return std::fabs((exact - approx) / exact);
}

using Matrix = std::vector<std::vector<double>>;
using Vector = std::vector<double>;

/**
 * In véc-tơ ra màn hình
 * @param v Véc-tơ cần in
 * @param name Tên hiển thị
 * @return Không trả về giá trị
 */
inline void printVector(const Vector& v, const char* name = "v") {
    std::cout << name << " = [";
    for (size_t i = 0; i < v.size(); ++i) {
        std::cout << v[i] << (i + 1 < v.size() ? ", " : "");
    }
    std::cout << "]\n";
}

/**
 * In ma trận ra màn hình
 * @param A Ma trận cần in
 * @param name Tên hiển thị
 * @return Không trả về giá trị
 */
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
