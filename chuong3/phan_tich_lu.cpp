// Chương 3.4: Phân tích LU (Doolittle, không hoán vị)
#include <iostream>
#include <vector>

using Matrix = std::vector<std::vector<double>>;
using Vector = std::vector<double>;

void phanTichLU(const Matrix& A, Matrix& L, Matrix& U) {
    int n = static_cast<int>(A.size());
    L.assign(n, Vector(n, 0.0));
    U.assign(n, Vector(n, 0.0));

    for (int i = 0; i < n; ++i) L[i][i] = 1.0;

    for (int k = 0; k < n; ++k) {
        for (int j = k; j < n; ++j) {
            double s = 0.0;
            for (int p = 0; p < k; ++p) s += L[k][p] * U[p][j];
            U[k][j] = A[k][j] - s;
        }
        for (int i = k + 1; i < n; ++i) {
            double s = 0.0;
            for (int p = 0; p < k; ++p) s += L[i][p] * U[p][k];
            L[i][k] = (A[i][k] - s) / U[k][k];
        }
    }
}

Vector giaiTamGiacDuoi(const Matrix& L, const Vector& b) {
    int n = static_cast<int>(b.size());
    Vector y(n);
    for (int i = 0; i < n; ++i) {
        double s = b[i];
        for (int j = 0; j < i; ++j) s -= L[i][j] * y[j];
        y[i] = s / L[i][i];
    }
    return y;
}

Vector giaiTamGiacTren(const Matrix& U, const Vector& y) {
    int n = static_cast<int>(y.size());
    Vector x(n);
    for (int i = n - 1; i >= 0; --i) {
        double s = y[i];
        for (int j = i + 1; j < n; ++j) s -= U[i][j] * x[j];
        x[i] = s / U[i][i];
    }
    return x;
}

Vector giaiLU(const Matrix& L, const Matrix& U, const Vector& b) {
    return giaiTamGiacTren(U, giaiTamGiacDuoi(L, b));
}

int main() {
    Matrix A = {{4, 3}, {6, 3}};
    Matrix L, U;
    phanTichLU(A, L, U);

    Vector b = {10, 12};
    Vector x = giaiLU(L, U, b);
    std::cout << "x = [" << x[0] << ", " << x[1] << "]\n";
    return 0;
}
