// Chương 3.4: Phân tích LU (Doolittle, không hoán vị)
#include <iostream>
#include <vector>

using Matrix = std::vector<std::vector<double>>;
using Vector = std::vector<double>;

/**
 * Phân tích LU kiểu Doolittle (A = L·U, L đường chéo chính bằng 1)
 * @param A Ma trận vuông cần phân tích
 * @param L Ma trận tam giác dưới đầu ra
 * @param U Ma trận tam giác trên đầu ra
 * @return Không trả về giá trị; kết quả ghi vào L và U
 */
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

/**
 * Giải hệ tam giác dưới Ly = b bằng thế xuôi
 * @param L Ma trận tam giác dưới
 * @param b Véc-tơ hệ số tự do
 * @return Véc-tơ nghiệm trung gian y
 */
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

/**
 * Giải hệ tam giác trên Ux = y bằng thế ngược
 * @param U Ma trận tam giác trên
 * @param y Véc-tơ trung gian từ bước giải Ly = b
 * @return Véc-tơ nghiệm x
 */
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

/**
 * Giải hệ Ax = b qua phân tích LU (giải Ly = b rồi Ux = y)
 * @param L Ma trận tam giác dưới từ phân tích LU
 * @param U Ma trận tam giác trên từ phân tích LU
 * @param b Véc-tơ hệ số tự do
 * @return Véc-tơ nghiệm x
 */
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
