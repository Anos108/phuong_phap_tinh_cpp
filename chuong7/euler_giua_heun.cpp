// Chương 7.2.2: Phương pháp Euler điểm giữa và Heun
#include <functional>
#include <iostream>
#include <vector>

struct Diem {
    double x, y;
};

std::vector<Diem> eulerDiemGiua(std::function<double(double, double)> f,
                                double x0, double y0, double xEnd, int n) {
    double h = (xEnd - x0) / n;
    std::vector<Diem> result;
    double x = x0, y = y0;
    result.push_back({x, y});

    for (int i = 0; i < n; ++i) {
        double k1 = f(x, y);
        double k2 = f(x + 0.5 * h, y + 0.5 * h * k1);
        y += h * k2;
        x += h;
        result.push_back({x, y});
    }
    return result;
}

std::vector<Diem> heun(std::function<double(double, double)> f,
                       double x0, double y0, double xEnd, int n) {
    double h = (xEnd - x0) / n;
    std::vector<Diem> result;
    double x = x0, y = y0;
    result.push_back({x, y});

    for (int i = 0; i < n; ++i) {
        double k1 = f(x, y);
        double yPred = y + h * k1;
        double k2 = f(x + h, yPred);
        y += 0.5 * h * (k1 + k2);
        x += h;
        result.push_back({x, y});
    }
    return result;
}

int main() {
    auto f = [](double x, double y) { (void)x; return y; };

    auto mid = eulerDiemGiua(f, 0, 1, 1, 10);
    auto h = heun(f, 0, 1, 1, 10);

    std::cout << "Euler diem giua y(1) ≈ " << mid.back().y << "\n";
    std::cout << "Heun y(1) ≈ " << h.back().y << "\n";
    return 0;
}
