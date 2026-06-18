// Chương 6.1: Tính gần đúng đạo hàm bậc 1 và bậc 2
#include <cmath>
#include <functional>
#include <iostream>

/**
 * Đạo hàm bậc nhất xấp xỉ bằng sai phân tiến (f'(x) ≈ (f(x+h) - f(x)) / h)
 * @param f Con trỏ hàm số f(x)
 * @param x Điểm cần tính đạo hàm
 * @param h Bước sai phân
 * @return Giá trị xấp xỉ f'(x)
 */
double daoHamTien(double (*f)(double), double x, double h = 1e-4) {
    return (f(x + h) - f(x)) / h;
}

/**
 * Đạo hàm bậc nhất xấp xỉ bằng sai phân trung tâm (độ chính xác O(h²))
 * @param f Con trỏ hàm số f(x)
 * @param x Điểm cần tính đạo hàm
 * @param h Bước sai phân
 * @return Giá trị xấp xỉ f'(x)
 */
double daoHamTrungTam(double (*f)(double), double x, double h = 1e-4) {
    return (f(x + h) - f(x - h)) / (2.0 * h);
}

/**
 * Đạo hàm bậc hai xấp xỉ bằng sai phân trung tâm (f''(x) ≈ (f(x+h) - 2f(x) + f(x-h)) / h²)
 * @param f Con trỏ hàm số f(x)
 * @param x Điểm cần tính đạo hàm
 * @param h Bước sai phân
 * @return Giá trị xấp xỉ f''(x)
 */
double daoHamBacHai(double (*f)(double), double x, double h = 1e-3) {
    return (f(x + h) - 2.0 * f(x) + f(x - h)) / (h * h);
}

/**
 * Hàm mẫu f(x) = sin(x) dùng cho ví dụ minh họa
 * @param x Biến đầu vào
 * @return Giá trị sin(x)
 */
double hamDemo(double x) { return std::sin(x); }

/**
 * Đạo hàm chính xác của hàm mẫu: f'(x) = cos(x)
 * @param x Biến đầu vào
 * @return Giá trị cos(x)
 */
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
