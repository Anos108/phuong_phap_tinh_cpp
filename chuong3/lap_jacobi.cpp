// Chương 3.5.1: Phương pháp lặp Jacobi
#include <cmath>
#include <iostream>
#include <vector>

using Matrix = std::vector<std::vector<double>>;
using Vector = std::vector<double>;

/**
 * Phương pháp lặp Jacobi (cập nhật đồng thời từng thành phần nghiệm)
 * @param A Ma trận hệ số
 * @param b Véc-tơ hệ số tự do
 * @param eps Ngưỡng sai số max|x_i^{k+1} - x_i^k|
 * @param maxIter Số lần lặp tối đa
 * @return Véc-tơ nghiệm xấp xỉ
 */
Vector lapJacobi(const Matrix& A, const Vector& b,
                 double eps = 1e-8, int maxIter = 1000) {
    int n = static_cast<int>(b.size());
    Vector x(n, 0.0), xNew(n);

    for (int iter = 0; iter < maxIter; ++iter) {
        for (int i = 0; i < n; ++i) {
            double s = 0.0;
            for (int j = 0; j < n; ++j) {
                if (j != i) s += A[i][j] * x[j];
            }
            xNew[i] = (b[i] - s) / A[i][i];
        }

        double err = 0.0;
        for (int i = 0; i < n; ++i) err = std::max(err, std::fabs(xNew[i] - x[i]));
        x = xNew;
        if (err < eps) break;
    }
    return x;
}

int main() {
    Matrix A = {{4, 1, 1}, {2, 5, 2}, {1, 2, 4}};
    Vector b = {6, 9, 7};
    Vector x = lapJacobi(A, b);
    std::cout << "Jacobi: " << x[0] << ", " << x[1] << ", " << x[2] << "\n";
    return 0;
}
