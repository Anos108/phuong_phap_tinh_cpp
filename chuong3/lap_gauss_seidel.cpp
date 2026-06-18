// Chương 3.5.2: Phương pháp lặp Gauss-Seidel
#include <cmath>
#include <iostream>
#include <vector>

using Matrix = std::vector<std::vector<double>>;
using Vector = std::vector<double>;

/**
 * Phương pháp lặp Gauss-Seidel (dùng giá trị mới ngay khi tính được từng thành phần)
 * @param A Ma trận hệ số
 * @param b Véc-tơ hệ số tự do
 * @param eps Ngưỡng sai số max|x_i^{k+1} - x_i^k|
 * @param maxIter Số lần lặp tối đa
 * @return Véc-tơ nghiệm xấp xỉ
 */
Vector lapGaussSeidel(const Matrix& A, const Vector& b,
                      double eps = 1e-8, int maxIter = 1000) {
    int n = static_cast<int>(b.size());
    Vector x(n, 0.0);

    for (int iter = 0; iter < maxIter; ++iter) {
        double err = 0.0;
        for (int i = 0; i < n; ++i) {
            double s = 0.0;
            for (int j = 0; j < n; ++j) {
                if (j != i) s += A[i][j] * x[j];
            }
            double xNew = (b[i] - s) / A[i][i];
            err = std::max(err, std::fabs(xNew - x[i]));
            x[i] = xNew;
        }
        if (err < eps) break;
    }
    return x;
}

int main() {
    Matrix A = {{4, 1, 1}, {2, 5, 2}, {1, 2, 4}};
    Vector b = {6, 9, 7};
    Vector x = lapGaussSeidel(A, b);
    std::cout << "Gauss-Seidel: " << x[0] << ", " << x[1] << ", " << x[2] << "\n";
    return 0;
}
