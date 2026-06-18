// Chương 7.2.1: Phương pháp Euler giải bài toán Cauchy y' = f(x,y), y(x0)=y0
#include <functional>
#include <iostream>
#include <vector>

struct Diem {
    double x, y;
};

/**
 * Phương pháp Euler (y_{n+1} = y_n + h·f(x_n, y_n) với bước h cố định)
 * @param f Hàm số f(x,y) trong phương trình vi phân y' = f(x,y)
 * @param x0 Điểm ban đầu
 * @param y0 Giá trị ban đầu y(x0)
 * @param xEnd Điểm kết thúc cần tính đến
 * @param n Số bước chia (h = (xEnd - x0) / n)
 * @return Danh sách các điểm (x_i, y_i) dọc theo nghiệm
 */
std::vector<Diem> euler(std::function<double(double, double)> f,
                        double x0, double y0, double xEnd, int n) {
    double h = (xEnd - x0) / n;
    std::vector<Diem> result;
    double x = x0, y = y0;
    result.push_back({x, y});

    for (int i = 0; i < n; ++i) {
        y += h * f(x, y);
        x += h;
        result.push_back({x, y});
    }
    return result;
}

int main() {
    auto f = [](double x, double y) { (void)x; return y; };
    auto pts = euler(f, 0, 1, 1, 10);

    std::cout << "Euler y(1) ≈ " << pts.back().y << " (dung: e ≈ 2.71828)\n";
    return 0;
}
