// Chương 7.2.3: Phương pháp Runge-Kutta bậc 4 (RK4)
#include <functional>
#include <iostream>
#include <vector>

struct Diem {
    double x, y;
};

/**
 * Phương pháp Runge-Kutta bậc 4 (kết hợp 4 hệ số góc k1..k4 với trọng số chuẩn)
 * @param f Hàm số f(x,y) trong phương trình vi phân y' = f(x,y)
 * @param x0 Điểm ban đầu
 * @param y0 Giá trị ban đầu y(x0)
 * @param xEnd Điểm kết thúc
 * @param n Số bước chia
 * @return Danh sách các điểm (x_i, y_i) dọc theo nghiệm
 */
std::vector<Diem> rungeKutta4(std::function<double(double, double)> f,
                              double x0, double y0, double xEnd, int n) {
    double h = (xEnd - x0) / n;
    std::vector<Diem> result;
    double x = x0, y = y0;
    result.push_back({x, y});

    for (int i = 0; i < n; ++i) {
        double k1 = f(x, y);
        double k2 = f(x + 0.5 * h, y + 0.5 * h * k1);
        double k3 = f(x + 0.5 * h, y + 0.5 * h * k2);
        double k4 = f(x + h, y + h * k3);
        y += h * (k1 + 2 * k2 + 2 * k3 + k4) / 6.0;
        x += h;
        result.push_back({x, y});
    }
    return result;
}

/**
 * Phương pháp Runge-Kutta bậc 4 cho hệ phương trình vi phân y' = f(x, y)
 * @param f Hàm vector f(x,y) trả về đạo hàm của từng thành phần
 * @param x0 Điểm ban đầu
 * @param y0 Véc-tơ giá trị ban đầu
 * @param xEnd Điểm kết thúc
 * @param n Số bước chia
 * @return Danh sách các véc-tơ nghiệm y tại từng bước
 */
std::vector<std::vector<double>> rungeKutta4He(
    std::function<std::vector<double>(double, const std::vector<double>&)> f,
    double x0, const std::vector<double>& y0, double xEnd, int n) {

    int m = static_cast<int>(y0.size());
    double h = (xEnd - x0) / n;
    std::vector<std::vector<double>> result;
    double x = x0;
    std::vector<double> y = y0;
    result.push_back(y);

    for (int step = 0; step < n; ++step) {
        auto k1 = f(x, y);
        std::vector<double> y2(m), y3(m), y4(m);
        for (int i = 0; i < m; ++i) y2[i] = y[i] + 0.5 * h * k1[i];
        auto k2 = f(x + 0.5 * h, y2);
        for (int i = 0; i < m; ++i) y3[i] = y[i] + 0.5 * h * k2[i];
        auto k3 = f(x + 0.5 * h, y3);
        for (int i = 0; i < m; ++i) y4[i] = y[i] + h * k3[i];
        auto k4 = f(x + h, y4);

        for (int i = 0; i < m; ++i)
            y[i] += h * (k1[i] + 2 * k2[i] + 2 * k3[i] + k4[i]) / 6.0;
        x += h;
        result.push_back(y);
    }
    return result;
}

int main() {
    auto f = [](double x, double y) { (void)x; return y; };
    auto pts = rungeKutta4(f, 0, 1, 1, 10);
    std::cout << "RK4 y(1) ≈ " << pts.back().y << " (dung: e)\n";

    auto fHe = [](double x, const std::vector<double>& y) {
        (void)x;
        return std::vector<double>{y[1], -y[0]};
    };
    auto he = rungeKutta4He(fHe, 0, {0, 1}, 3.14159265, 100);
    std::cout << "RK4 he: y(π) ≈ " << he.back()[0] << " (sin(π)≈0)\n";
    return 0;
}
