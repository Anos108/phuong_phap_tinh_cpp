// Chương 2.2.4: Phương pháp dây cung (Secant)
#include <cmath>
#include <functional>
#include <iostream>

struct KetQuaDayCung {
    double nghiem;
    int soLanLap;
    bool thanhCong;
};

/**
 * Phương pháp dây cung (xấp xỉ đạo hàm bằng sai phân, không cần f'(x))
 * @param f Hàm số f(x) cần tìm nghiệm
 * @param x0 Điểm khởi tạo thứ nhất
 * @param x1 Điểm khởi tạo thứ hai
 * @param eps Ngưỡng sai số |f(x)| hoặc |x_{n+1} - x_n|
 * @param maxIter Số lần lặp tối đa
 * @return KetQuaDayCung gồm nghiệm, số lần lặp và trạng thái hội tụ
 */
KetQuaDayCung dayCung(std::function<double(double)> f,
                      double x0, double x1,
                      double eps = 1e-10, int maxIter = 50) {
    double f0 = f(x0), f1 = f(x1);
    for (int i = 0; i < maxIter; ++i) {
        if (std::fabs(f1) < eps) return {x1, i, true};
        if (std::fabs(f1 - f0) < 1e-15) return {x1, i, false};

        double x2 = x1 - f1 * (x1 - x0) / (f1 - f0);
        if (std::fabs(x2 - x1) < eps) return {x2, i + 1, true};

        x0 = x1;
        f0 = f1;
        x1 = x2;
        f1 = f(x1);
    }
    return {x1, maxIter, false};
}

int main() {
    auto f = [](double x) { return x * x * x - x - 2.0; };
    auto kq = dayCung(f, 1.0, 2.0);
    std::cout << "Nghiem: " << kq.nghiem << ", lap: " << kq.soLanLap << "\n";
    return 0;
}
