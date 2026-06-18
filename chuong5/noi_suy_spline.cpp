// Chương 5.4: Nội suy Spline bậc 3 tự nhiên (natural cubic spline)
#include <cmath>
#include <iostream>
#include <vector>

struct Spline {
    std::vector<double> x, a, b, c, d;
};

/**
 * Xây dựng spline bậc 3 tự nhiên qua các điểm mốc (S''(x_0) = S''(x_n) = 0)
 * @param x Mảng các điểm mốc (tăng dần)
 * @param y Giá trị hàm tại các mốc
 * @return Cấu trúc Spline chứa hệ số a, b, c, d trên từng đoạn
 */
Spline taoSplineTuNhien(const std::vector<double>& x, const std::vector<double>& y) {
    int n = static_cast<int>(x.size()) - 1;
    std::vector<double> h(n), alpha(n);
    for (int i = 0; i < n; ++i) h[i] = x[i + 1] - x[i];

    for (int i = 1; i < n; ++i) {
        alpha[i] = 3.0 / h[i] * (y[i + 1] - y[i]) - 3.0 / h[i - 1] * (y[i] - y[i - 1]);
    }

    std::vector<double> l(n + 1, 1.0), mu(n + 1, 0.0), z(n + 1, 0.0);
    for (int i = 1; i < n; ++i) {
        l[i] = 2.0 * (x[i + 1] - x[i - 1]) - h[i - 1] * mu[i - 1];
        mu[i] = h[i] / l[i];
        z[i] = (alpha[i] - h[i - 1] * z[i - 1]) / l[i];
    }

    std::vector<double> c(n + 1), b(n), d(n);
    std::vector<double> a = y;
    c[n] = 0.0;
    for (int j = n - 1; j >= 0; --j) {
        c[j] = z[j] - mu[j] * c[j + 1];
        b[j] = (y[j + 1] - y[j]) / h[j] - h[j] * (c[j + 1] + 2.0 * c[j]) / 3.0;
        d[j] = (c[j + 1] - c[j]) / (3.0 * h[j]);
    }

    return {x, a, b, c, d};
}

/**
 * Tính giá trị spline tại điểm xp (dùng đa thức bậc 3 trên đoạn chứa xp)
 * @param s Cấu trúc spline đã xây dựng
 * @param xp Điểm cần tính giá trị
 * @return Giá trị S(xp)
 */
double giaTriSpline(const Spline& s, double xp) {
    int n = static_cast<int>(s.x.size()) - 1;
    int i = 0;
    while (i < n - 1 && xp > s.x[i + 1]) ++i;

    double dx = xp - s.x[i];
    return s.a[i] + s.b[i] * dx + s.c[i] * dx * dx + s.d[i] * dx * dx * dx;
}

int main() {
    std::vector<double> x = {0, 1, 2, 3};
    std::vector<double> y = {0, 1, 0, 1};

    Spline s = taoSplineTuNhien(x, y);
    std::cout << "S(1.5) = " << giaTriSpline(s, 1.5) << "\n";
    return 0;
}
