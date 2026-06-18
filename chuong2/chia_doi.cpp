// Chương 2.2.1: Phương pháp chia đôi (Bisection)
#include <cmath>
#include <functional>
#include <iostream>

struct KetQuaChiaDoi {
    double nghiem;
    int soLanLap;
    bool thanhCong;
};

/**
 * Phương pháp chia đôi (liên tục chia đôi khoảng [a,b] cho đến khi đạt độ chính xác eps)
 * @param f Hàm số f(x) cần tìm nghiệm
 * @param a Điểm đầu khoảng chứa nghiệm (f(a)*f(b) < 0)
 * @param b Điểm cuối khoảng chứa nghiệm
 * @param eps Ngưỡng sai số cho phép (độ rộng khoảng hoặc |f(c)|)
 * @param maxIter Số lần lặp tối đa
 * @return KetQuaChiaDoi gồm nghiệm xấp xỉ, số lần lặp và trạng thái thành công
 */
KetQuaChiaDoi chiaDoi(std::function<double(double)> f, double a, double b,
                      double eps = 1e-8, int maxIter = 100) {
    if (f(a) * f(b) > 0) {
        return {0.0, 0, false};
    }

    int iter = 0;
    double c = a;
    while ((b - a) / 2.0 > eps && iter < maxIter) {
        c = (a + b) / 2.0;
        if (std::fabs(f(c)) < eps || (b - a) / 2.0 < eps) break;
        if (f(a) * f(c) < 0) {
            b = c;
        } else {
            a = c;
        }
        ++iter;
    }
    return {c, iter, true};
}

int main() {
    auto f = [](double x) { return x * x * x - x - 2.0; };

    auto kq = chiaDoi(f, 1.0, 2.0);
    if (kq.thanhCong) {
        std::cout << "Nghiem: " << kq.nghiem << ", so lan lap: " << kq.soLanLap << "\n";
    } else {
        std::cout << "Khong tim duoc nghiem trong khoang.\n";
    }
    return 0;
}
