// Chương 6.2.3: Tích phân Gauss-Legendre (2 điểm mẫu)
#include <cmath>
#include <functional>
#include <iostream>

/**
 * Tích phân Gauss-Legendre 2 điểm mẫu (chính xác cho đa thức bậc ≤ 3)
 * @param f Hàm số cần tích phân
 * @param a Cận dưới tích phân
 * @param b Cận trên tích phân
 * @return Giá trị xấp xỉ ∫f(x)dx trên [a,b]
 */
double tichPhanGauss2(std::function<double(double)> f, double a, double b) {
    const double x1 = -1.0 / std::sqrt(3.0);
    const double x2 = 1.0 / std::sqrt(3.0);
    const double w1 = 1.0, w2 = 1.0;

    auto bienDoi = [&](double t) { return 0.5 * (b - a) * t + 0.5 * (a + b); };
    double scale = 0.5 * (b - a);

    return scale * (w1 * f(bienDoi(x1)) + w2 * f(bienDoi(x2)));
}

/**
 * Tích phân Gauss-Legendre 3 điểm mẫu (chính xác cho đa thức bậc ≤ 5)
 * @param f Hàm số cần tích phân
 * @param a Cận dưới tích phân
 * @param b Cận trên tích phân
 * @return Giá trị xấp xỉ ∫f(x)dx trên [a,b]
 */
double tichPhanGauss3(std::function<double(double)> f, double a, double b) {
    const double nodes[] = {-std::sqrt(0.6), 0.0, std::sqrt(0.6)};
    const double weights[] = {5.0 / 9.0, 8.0 / 9.0, 5.0 / 9.0};
    double scale = 0.5 * (b - a);
    auto bienDoi = [&](double t) { return 0.5 * (b - a) * t + 0.5 * (a + b); };

    double s = 0.0;
    for (int i = 0; i < 3; ++i) s += weights[i] * f(bienDoi(nodes[i]));
    return scale * s;
}

int main() {
    auto f = [](double x) { return x * x; };
    std::cout << "Gauss 2 diem: " << tichPhanGauss2(f, 0, 1) << " (dung: 1/3)\n";
    std::cout << "Gauss 3 diem: " << tichPhanGauss3(f, 0, 1) << "\n";
    return 0;
}
