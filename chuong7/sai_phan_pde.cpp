// Chương 7.3: Sai phân hữu hạn cho PDE (ví dụ: truyền nhiệt 1D)
#include <cmath>
#include <functional>
#include <iostream>
#include <vector>

/**
 * Phương pháp sai phân hữu hạn giải phương trình truyền nhiệt 1D u_t = α·u_xx
 * @param alpha Hệ số khuếch tán nhiệt
 * @param L Chiều dài miền không gian [0, L]
 * @param T Thời gian tính đến
 * @param nx Số điểm lưới theo trục x (gồm biên)
 * @param nt Số bước thời gian
 * @param dieuKienDau Hàm điều kiện đầu u(x, 0) = f(x)
 * @return Ma trận nghiệm u[thời gian][vị trí]
 */
std::vector<std::vector<double>> saiPhanTruyenNhiet(
    double alpha, double L, double T,
    int nx, int nt,
    std::function<double(double)> dieuKienDau) {

    double dx = L / (nx - 1);
    double dt = T / nt;
    double r = alpha * dt / (dx * dx);

    if (r > 0.5) {
        std::cerr << "Canh bao: r = " << r << " > 0.5, co the khong on dinh!\n";
    }

    std::vector<std::vector<double>> u(nt + 1, std::vector<double>(nx));
    for (int i = 0; i < nx; ++i) u[0][i] = dieuKienDau(i * dx);

    for (int n = 0; n < nt; ++n) {
        u[n + 1][0] = 0.0;
        u[n + 1][nx - 1] = 0.0;
        for (int i = 1; i < nx - 1; ++i) {
            u[n + 1][i] = u[n][i] + r * (u[n][i + 1] - 2 * u[n][i] + u[n][i - 1]);
        }
    }
    return u;
}

int main() {
    auto f = [](double x) { return std::sin(M_PI * x); };
    auto u = saiPhanTruyenNhiet(0.01, 1.0, 0.1, 21, 100, f);

    std::cout << "u(0.5, 0.1) ≈ " << u.back()[10] << "\n";
    return 0;
}
