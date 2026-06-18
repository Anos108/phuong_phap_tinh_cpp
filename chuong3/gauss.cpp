// Chương 3.2: Phương pháp Gauss (khử Gauss + thế ngược)
#include <cmath>
#include <iostream>
#include <vector>

using Matrix = std::vector<std::vector<double>>;
using Vector = std::vector<double>;

/**
 * Phương pháp Gauss có chọn phần tử trội (khử Gauss rồi thế ngược giải Ax = b)
 * @param A Ma trận hệ số (bị thay đổi trong quá trình khử)
 * @param b Véc-tơ hệ số tự do (bị thay đổi trong quá trình khử)
 * @return Véc-tơ nghiệm x
 */
Vector giaiGauss(Matrix A, Vector b) {
    int n = static_cast<int>(A.size());

    for (int k = 0; k < n; ++k) {
        int pivot = k;
        for (int i = k + 1; i < n; ++i) {
            if (std::fabs(A[i][k]) > std::fabs(A[pivot][k])) pivot = i;
        }
        std::swap(A[k], A[pivot]);
        std::swap(b[k], b[pivot]);

        for (int i = k + 1; i < n; ++i) {
            double m = A[i][k] / A[k][k];
            for (int j = k; j < n; ++j) A[i][j] -= m * A[k][j];
            b[i] -= m * b[k];
        }
    }

    Vector x(n);
    for (int i = n - 1; i >= 0; --i) {
        double s = b[i];
        for (int j = i + 1; j < n; ++j) s -= A[i][j] * x[j];
        x[i] = s / A[i][i];
    }
    return x;
}

int main() {
    Matrix A = {{3, 2, -1}, {2, -2, 4}, {-1, 0.5, -1}};
    Vector b = {1, -2, 0};

    Vector x = giaiGauss(A, b);
    std::cout << "Nghiem: ";
    for (double v : x) std::cout << v << " ";
    std::cout << "\n";
    return 0;
}
