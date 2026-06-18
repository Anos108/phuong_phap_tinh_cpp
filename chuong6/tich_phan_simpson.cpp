// Chương 6.2.2: Tích phân Simpson + Richardson (ước lượng sai số)
#include <cmath>
#include <functional>
#include <iostream>

/**
 * Tích phân Simpson (xấp xỉ bằng parabol trên từng cặp đoạn, yêu cầu n chẵn)
 * @param f Hàm số cần tích phân
 * @param a Cận dưới tích phân
 * @param b Cận trên tích phân
 * @param n Số đoạn chia (tự động tăng lên số chẵn nếu cần)
 * @return Giá trị xấp xỉ ∫f(x)dx trên [a,b]
 */
double simpson(std::function<double(double)> f, double a, double b, int n) {
    if (n % 2 != 0) ++n;
    double h = (b - a) / n;
    double s = f(a) + f(b);
    for (int i = 1; i < n; ++i) {
        double x = a + i * h;
        s += (i % 2 == 0 ? 2.0 : 4.0) * f(x);
    }
    return s * h / 3.0;
}

/**
 * Ngoại suy Richardson (kết hợp hai kết quả Simpson với n và 2n để tăng độ chính xác)
 * @param f Hàm số cần tích phân
 * @param a Cận dưới tích phân
 * @param b Cận trên tích phân
 * @param n Số đoạn chia ban đầu
 * @return Giá trị tích phân sau hiệu chỉnh Richardson
 */
double richardson(std::function<double(double)> f, double a, double b, int n) {
    double S1 = simpson(f, a, b, n);
    double S2 = simpson(f, a, b, 2 * n);
    return S2 + (S2 - S1) / 15.0;
}

int main() {
    auto f = [](double x) { return std::exp(-x * x); };
    double a = 0, b = 1;

    std::cout << "Simpson n=10:  " << simpson(f, a, b, 10) << "\n";
    std::cout << "Richardson:    " << richardson(f, a, b, 10) << "\n";
    return 0;
}
