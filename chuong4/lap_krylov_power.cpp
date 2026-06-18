// Chương 4.2: Phương pháp lặp Krylov — Power iteration (trị riêng lớn nhất)
#include <cmath>
#include <iostream>
#include <vector>

using Matrix = std::vector<std::vector<double>>;
using Vector = std::vector<double>;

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

struct KetQuaTriRieng {
    double triRieng;
    Vector vectorRieng;
    int soLanLap;
};

KetQuaTriRieng powerIteration(const Matrix& A, Vector v0,
                              double eps = 1e-10, int maxIter = 1000) {
    int n = static_cast<int>(v0.size());
    Vector v = v0;
    double lambda = 0.0, lambdaOld;

    for (int iter = 0; iter < maxIter; ++iter) {
        Vector w = nhanMaTran(A, v);
        double norm = chuan2(w);
        for (int i = 0; i < n; ++i) v[i] = w[i] / norm;

        lambdaOld = lambda;
        lambda = 0.0;
        for (int i = 0; i < n; ++i) lambda += v[i] * w[i] / norm;

        if (iter > 0 && std::fabs(lambda - lambdaOld) < eps) {
            return {lambda, v, iter + 1};
        }
    }
    return {lambda, v, maxIter};
}

int main() {
    Matrix A = {{4, 1}, {2, 3}};
    Vector v0 = {1.0, 1.0};
    auto kq = powerIteration(A, v0);
    std::cout << "Tri rieng lon nhat: " << kq.triRieng << "\n";
    std::cout << "Vector rieng: [" << kq.vectorRieng[0] << ", " << kq.vectorRieng[1] << "]\n";
    return 0;
}
