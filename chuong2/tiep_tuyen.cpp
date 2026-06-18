// Chương 2.2.3: Phương pháp tiếp tuyến (Newton-Raphson)
#include <cmath>
#include <functional>
#include <iostream>

struct KetQuaNewton {
    double nghiem;
    int soLanLap;
    bool thanhCong;
};

/**
 * Phương pháp tiếp tuyến Newton-Raphson (lặp x_{n+1} = x_n - f(x_n)/f'(x_n))
 * @param f Hàm số f(x) cần tìm nghiệm
 * @param df Đạo hàm f'(x)
 * @param x0 Giá trị khởi tạo ban đầu
 * @param eps Ngưỡng sai số |f(x)| hoặc |x_{n+1} - x_n|
 * @param maxIter Số lần lặp tối đa
 * @return KetQuaNewton gồm nghiệm, số lần lặp và trạng thái hội tụ
 */
KetQuaNewton tiepTuyen(std::function<double(double)> f,
                       std::function<double(double)> df,
                       double x0, double eps = 1e-10, int maxIter = 50) {
    double x = x0;
    for (int i = 0; i < maxIter; ++i) {
        double fx = f(x);
        if (std::fabs(fx) < eps) return {x, i, true};

        double dfx = df(x);
        if (std::fabs(dfx) < 1e-15) return {x, i, false};

        double xNew = x - fx / dfx;
        if (std::fabs(xNew - x) < eps) return {xNew, i + 1, true};
        x = xNew;
    }
    return {x, maxIter, false};
}

int main() {
    auto f = [](double x) { return x * x - 2.0; };
    auto df = [](double x) { return 2.0 * x; };

    auto kq = tiepTuyen(f, df, 1.0);
    std::cout << "sqrt(2) ≈ " << kq.nghiem << ", lap: " << kq.soLanLap << "\n";
    return 0;
}
