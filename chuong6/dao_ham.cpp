// Chương 6.1: Tính gần đúng đạo hàm bậc 1 và bậc 2
#include <cmath>
#include <functional>
#include <iostream>

double daoHamTien(double (*f)(double), double x, double h = 1e-4) {
    return (f(x + h) - f(x)) / h;
}

double daoHamTrungTam(double (*f)(double), double x, double h = 1e-4) {
    return (f(x + h) - f(x - h)) / (2.0 * h);
}

double daoHamBacHai(double (*f)(double), double x, double h = 1e-3) {
    return (f(x + h) - 2.0 * f(x) + f(x - h)) / (h * h);
}

double hamDemo(double x) { return std::sin(x); }
double daoChinhXac(double x) { return std::cos(x); }

int main() {
    double x = 1.0;
    double dung = daoChinhXac(x);

    std::cout << "Dao ham dung: " << dung << "\n";
    std::cout << "Tien:       " << daoHamTien(hamDemo, x) << "\n";
    std::cout << "Trung tam:  " << daoHamTrungTam(hamDemo, x) << "\n";
    std::cout << "Bac 2 f''(x): " << daoHamBacHai(hamDemo, x) << " (dung: " << -std::sin(x) << ")\n";
    return 0;
}
