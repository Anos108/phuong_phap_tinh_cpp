// Chương 2.2.2: Phương pháp lặp (Fixed-point iteration) x = g(x)
#include <cmath>
#include <functional>
#include <iostream>

struct KetQuaLap {
    double nghiem;
    int soLanLap;
    bool thanhCong;
};

/**
 * Phương pháp lặp cố định (lặp công thức x_{n+1} = g(x_n) cho đến khi hội tụ)
 * @param g Hàm lặp g(x) sao cho nghiệm thỏa x = g(x)
 * @param x0 Giá trị khởi tạo ban đầu
 * @param eps Ngưỡng sai số |x_{n+1} - x_n|
 * @param maxIter Số lần lặp tối đa
 * @return KetQuaLap gồm nghiệm, số lần lặp và trạng thái hội tụ
 */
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

/**
 * Tính gần đúng đạo hàm của hàm g tại x bằng sai phân trung tâm
 * @param g Con trỏ hàm số g(x)
 * @param x Điểm cần tính đạo hàm
 * @param h Bước sai phân
 * @return Giá trị xấp xỉ g'(x)
 */
double daoHamSo(double (*g)(double), double x, double h = 1e-6) {
    return (g(x + h) - g(x - h)) / (2.0 * h);
}

/**
 * Hàm lặp mẫu: g(x) = cos(x), dùng để giải phương trình cos(x) = x
 * @param x Biến đầu vào
 * @return Giá trị cos(x)
 */
double g_demo(double x) {
    return std::cos(x);
}

int main() {
    auto kq = lapCoDinh([](double x) { return std::cos(x); }, 0.5);
    std::cout << "Nghiem cos(x)=x: " << kq.nghiem << ", lap: " << kq.soLanLap << "\n";

    auto kq2 = lapCoDinh([](double x) { return 0.5 * (x + 5.0 / x); }, 2.0);
    std::cout << "sqrt(5): " << kq2.nghiem << "\n";
    return 0;
}
