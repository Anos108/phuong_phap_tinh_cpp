// Chương 7.2.1: Phương pháp Euler giải bài toán Cauchy y' = f(x,y), y(x0)=y0
#include <functional>
#include <iostream>
#include <vector>

struct Diem {
    double x, y;
};

std::vector<Diem> euler(std::function<double(double, double)> f,
                        double x0, double y0, double xEnd, int n) {
    double h = (xEnd - x0) / n;
    std::vector<Diem> result;
    double x = x0, y = y0;
    result.push_back({x, y});

    for (int i = 0; i < n; ++i) {
        y += h * f(x, y);
        x += h;
        result.push_back({x, y});
    }
    return result;
}

int main() {
    // y' = y, y(0) = 1  => y = e^x
    auto f = [](double x, double y) { (void)x; return y; };
    auto pts = euler(f, 0, 1, 1, 10);

    std::cout << "Euler y(1) ≈ " << pts.back().y << " (dung: e ≈ 2.71828)\n";
    return 0;
}
