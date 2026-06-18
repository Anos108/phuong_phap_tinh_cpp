// Chương 5.5: Xấp xỉ bình phương tối thiểu bằng đa thức
#include <cmath>
#include <iostream>
#include <vector>

using Matrix = std::vector<std::vector<double>>;
using Vector = std::vector<double>;

Matrix chuyenVi(const Matrix& A) {
    int m = static_cast<int>(A.size());
    int n = static_cast<int>(A[0].size());
    Matrix At(n, Vector(m));
    for (int i = 0; i < m; ++i)
        for (int j = 0; j < n; ++j) At[j][i] = A[i][j];
    return At;
}

Matrix nhanMaTran(const Matrix& A, const Matrix& B) {
    int m = static_cast<int>(A.size());
    int n = static_cast<int>(B[0].size());
    int p = static_cast<int>(B.size());
    Matrix C(m, Vector(n, 0.0));
    for (int i = 0; i < m; ++i)
        for (int j = 0; j < n; ++j)
            for (int k = 0; k < p; ++k) C[i][j] += A[i][k] * B[k][j];
    return C;
}

Vector giaiHeBinhPhuong(const Matrix& V, const Vector& y) {
    Matrix Vt = chuyenVi(V);
    Matrix A = nhanMaTran(Vt, V);
    Vector b(static_cast<int>(Vt.size()));
    for (int i = 0; i < static_cast<int>(Vt.size()); ++i) {
        b[i] = 0.0;
        for (int j = 0; j < static_cast<int>(y.size()); ++j) b[i] += Vt[i][j] * y[j];
    }

    int n = static_cast<int>(A.size());
    for (int k = 0; k < n; ++k) {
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

Vector xapXiDaThuc(const std::vector<double>& x, const std::vector<double>& y, int bac) {
    int m = static_cast<int>(x.size());
    Matrix V(m, Vector(bac + 1));
    for (int i = 0; i < m; ++i) {
        double p = 1.0;
        for (int j = 0; j <= bac; ++j) {
            V[i][j] = p;
            p *= x[i];
        }
    }
    return giaiHeBinhPhuong(V, y);
}

double danhGiaDaThuc(const Vector& coef, double xp) {
    double s = 0.0, p = 1.0;
    for (double c : coef) {
        s += c * p;
        p *= xp;
    }
    return s;
}

int main() {
    std::vector<double> x = {0, 1, 2, 3, 4};
    std::vector<double> y = {1, 2.1, 3.9, 6.2, 8.1};

    Vector coef = xapXiDaThuc(x, y, 2);
    std::cout << "He so da thuc bac 2: ";
    for (double c : coef) std::cout << c << " ";
    std::cout << "\nP(2.5) = " << danhGiaDaThuc(coef, 2.5) << "\n";
    return 0;
}
