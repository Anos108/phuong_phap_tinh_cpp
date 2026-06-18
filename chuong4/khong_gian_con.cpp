// Chương 4.3: Phương pháp không gian con — Inverse iteration (trị riêng gần mu)
#include <cmath>
#include <iostream>
#include <vector>

using Matrix = std::vector<std::vector<double>>;
using Vector = std::vector<double>;

Matrix giaiGauss(Matrix A) {
    int n = static_cast<int>(A.size());
    for (int k = 0; k < n; ++k) {
        for (int i = k + 1; i < n; ++i) {
            double m = A[i][k] / A[k][k];
            for (int j = k; j < n; ++j) A[i][j] -= m * A[k][j];
        }
    }
    return A;
}

Vector giaiThayThe(const Matrix& A, Vector b) {
    int n = static_cast<int>(b.size());
    Vector x(n);
    for (int i = n - 1; i >= 0; --i) {
        double s = b[i];
        for (int j = i + 1; j < n; ++j) s -= A[i][j] * x[j];
        x[i] = s / A[i][i];
    }
    return x;
}

Vector nhanMaTran(const Matrix& A, const Vector& v) {
    int n = static_cast<int>(v.size());
    Vector r(n, 0.0);
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) r[i] += A[i][j] * v[j];
    return r;
}

double chuan2(const Vector& v) {
    double s = 0.0;
    for (double x : v) s += x * x;
    return std::sqrt(s);
}

struct KetQua {
    double triRieng;
    Vector vectorRieng;
};

KetQua inverseIteration(Matrix A, double mu, Vector v0, int maxIter = 50) {
    int n = static_cast<int>(A.size());
    Matrix B = A;
    for (int i = 0; i < n; ++i) B[i][i] -= mu;

    Matrix LU = giaiGauss(B);
    Vector v = v0;

    for (int iter = 0; iter < maxIter; ++iter) {
        Vector w = giaiThayThe(LU, v);
        double norm = chuan2(w);
        for (int i = 0; i < n; ++i) v[i] = w[i] / norm;
    }

    Vector Av = nhanMaTran(A, v);

    double lambda = 0.0;
    for (int i = 0; i < n; ++i) lambda += v[i] * Av[i];
    return {lambda, v};
}

int main() {
    Matrix A = {{4, 1}, {2, 3}};
    auto kq = inverseIteration(A, 3.5, {1.0, 0.0});
    std::cout << "Tri rieng gan mu=3.5: " << kq.triRieng << "\n";
    return 0;
}
