// Chương 6.2.1: Tích phân hình thang (Newton-Cotes)
#include <cmath>
#include <functional>
#include <iostream>

/**
 * Tích phân hình thang (chia [a,b] thành n đoạn, xấp xỉ diện tích bằng hình thang)
 * @param f Hàm số cần tích phân
 * @param a Cận dưới tích phân
 * @param b Cận trên tích phân
 * @param n Số đoạn chia (n càng lớn càng chính xác)
 * @return Giá trị xấp xỉ ∫f(x)dx trên [a,b]
 */
double tichPhanHinhThang(std::function<double(double)> f, double a, double b, int n) {
    double h = (b - a) / n;
    double s = 0.5 * (f(a) + f(b));
    for (int i = 1; i < n; ++i) s += f(a + i * h);
    return s * h;
}

int main() {
    auto f = [](double x) { return std::sin(x); };
    double kq = tichPhanHinhThang(f, 0, M_PI, 100);
    std::cout << "int sin(x)dx [0,pi] ≈ " << kq << " (dung: 2)\n";
    return 0;
}
