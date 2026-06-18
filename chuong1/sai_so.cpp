// Chương 1: Sai số tuyệt đối, sai số tương đối, sai số tích lũy
#include <cmath>
#include <iostream>
#include <vector>

double saiSoTuyetDoi(double giaTriDung, double giaTriGanDung) {
    return std::fabs(giaTriDung - giaTriGanDung);
}

double saiSoTuongDoi(double giaTriDung, double giaTriGanDung) {
    if (std::fabs(giaTriDung) < 1e-15) {
        return saiSoTuyetDoi(giaTriDung, giaTriGanDung);
    }
    return std::fabs((giaTriDung - giaTriGanDung) / giaTriDung);
}

// Tính tổng nhiều số nhỏ cùng dấu — minh họa sai số tích lũy
double tongTrucTiep(const std::vector<double>& terms) {
    double s = 0.0;
    for (double t : terms) s += t;
    return s;
}

// Cộng từ nhỏ đến lớn để giảm mất mát chữ số có nghĩa
double tongSapXep(const std::vector<double>& terms) {
    std::vector<double> sorted = terms;
    for (size_t i = 0; i < sorted.size(); ++i) {
        for (size_t j = i + 1; j < sorted.size(); ++j) {
            if (std::fabs(sorted[j]) < std::fabs(sorted[i])) {
                std::swap(sorted[i], sorted[j]);
            }
        }
    }
    double s = 0.0;
    for (double t : sorted) s += t;
    return s;
}

// Sai số lan truyền: z = f(x, y), ước lượng Δz ≈ |∂f/∂x|Δx + |∂f/∂y|Δy
double uocLuongSaiSoHam(double dfDx, double dfDy, double deltaX, double deltaY) {
    return std::fabs(dfDx) * deltaX + std::fabs(dfDy) * deltaY;
}

int main() {
    double dung = 1.0 / 3.0;
    double gan = 0.333;

    std::cout << "Sai so tuyet doi: " << saiSoTuyetDoi(dung, gan) << "\n";
    std::cout << "Sai so tuong doi: " << saiSoTuongDoi(dung, gan) << "\n";

    std::vector<double> terms = {1e-10, 1e-10, 1e-10, 1.0, 1.0};
    std::cout << "Tong truc tiep: " << tongTrucTiep(terms) << "\n";
    std::cout << "Tong sap xep:   " << tongSapXep(terms) << "\n";

    // z = x * y, x=10±0.1, y=5±0.05
    double dz = uocLuongSaiSoHam(5.0, 10.0, 0.1, 0.05);
    std::cout << "Sai so uoc luong z=x*y: " << dz << "\n";
    return 0;
}
