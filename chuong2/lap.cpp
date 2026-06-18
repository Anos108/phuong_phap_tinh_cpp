// Chương 2.2.2: Phương pháp lặp (Fixed-point iteration) x = g(x)
#include <cmath>
#include <functional>
#include <iostream>

struct KetQuaLap {
    double nghiem;
    int soLanLap;
    bool thanhCong;
};

KetQuaLap lapCoDinh(std::function<double(double)> g, double x0,
                    double eps = 1e-8, int maxIter = 100) {
    double x = x0;
    for (int i = 0; i < maxIter; ++i) {
        double xNew = g(x);
        if (std::fabs(xNew - x) < eps) {
            return {xNew, i + 1, true};
        }
        x = xNew;
    }
    return {x, maxIter, false};
}

// Kiểm tra điều kiện hội tụ: |g'(x)| < 1 tại nghiệm
double daoHamSo(double (*g)(double), double x, double h = 1e-6) {
    return (g(x + h) - g(x - h)) / (2.0 * h);
}

double g_demo(double x) {
    return std::cos(x);  // cos(x) = x
}

int main() {
    // cos(x) = x  =>  x = cos(x)
    auto kq = lapCoDinh([](double x) { return std::cos(x); }, 0.5);
    std::cout << "Nghiem cos(x)=x: " << kq.nghiem << ", lap: " << kq.soLanLap << "\n";

    // sqrt(5) bằng x = (x + 5/x)/2
    auto kq2 = lapCoDinh([](double x) { return 0.5 * (x + 5.0 / x); }, 2.0);
    std::cout << "sqrt(5): " << kq2.nghiem << "\n";
    return 0;
}
