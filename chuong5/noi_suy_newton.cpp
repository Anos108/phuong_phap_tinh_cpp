// Chương 5.3: Nội suy Newton (bảng sai phân)
#include <iostream>
#include <vector>

/**
 * Lập bảng sai phân tiến từ các giá trị hàm tại các mốc đều nhau
 * @param y Mảng giá trị hàm tại các mốc x_0, x_1, ..., x_{n-1}
 * @return Bảng sai phân dạng tam giác n×n
 */
std::vector<std::vector<double>> bangSaiPhan(const std::vector<double>& y) {
    int n = static_cast<int>(y.size());
    std::vector<std::vector<double>> table(n, std::vector<double>(n));
    for (int i = 0; i < n; ++i) table[i][0] = y[i];

    for (int j = 1; j < n; ++j) {
        for (int i = 0; i < n - j; ++i) {
            table[i][j] = table[i + 1][j - 1] - table[i][j - 1];
        }
    }
    return table;
}

/**
 * Nội suy Newton (dùng bảng sai phân và đa thức Newton tiến)
 * @param x Mảng các mốc nội suy (bước đều h = x[1]-x[0])
 * @param y Giá trị hàm tại các mốc
 * @param xp Điểm cần nội suy
 * @return Giá trị xấp xỉ P(xp)
 */
double noiSuyNewton(const std::vector<double>& x, const std::vector<double>& y, double xp) {
    int n = static_cast<int>(x.size());
    auto table = bangSaiPhan(y);
    double h = x[1] - x[0];
    double t = (xp - x[0]) / h;

    double result = table[0][0];
    double term = 1.0;
    double giaiThua = 1.0;
    for (int j = 1; j < n; ++j) {
        term *= (t - (j - 1));
        giaiThua *= j;
        result += term * table[0][j] / giaiThua;
    }
    return result;
}

int main() {
    std::vector<double> x = {0, 1, 2, 3};
    std::vector<double> y = {1, 4, 9, 16};

    std::cout << "P(2.5) = " << noiSuyNewton(x, y, 2.5) << "\n";
    return 0;
}
