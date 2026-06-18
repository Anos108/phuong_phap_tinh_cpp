// Chương 1: Sai số tuyệt đối, sai số tương đối, sai số tích lũy
#include <cmath>
#include <iostream>
#include <vector>

/**
 * Tính sai số tuyệt đối (lấy trị tuyệt đối hiệu giữa giá trị đúng và giá trị gần đúng)
 * @param giaTriDung Giá trị chính xác
 * @param giaTriGanDung Giá trị xấp xỉ
 * @return Sai số tuyệt đối |giaTriDung - giaTriGanDung|
 */
double saiSoTuyetDoi(double giaTriDung, double giaTriGanDung) {
    return std::fabs(giaTriDung - giaTriGanDung);
}

/**
 * Tính sai số tương đối (tỷ lệ sai số tuyệt đối so với giá trị đúng)
 * @param giaTriDung Giá trị chính xác
 * @param giaTriGanDung Giá trị xấp xỉ
 * @return Sai số tương đối; nếu giaTriDung ≈ 0 thì trả về sai số tuyệt đối
 */
double saiSoTuongDoi(double giaTriDung, double giaTriGanDung) {
    if (std::fabs(giaTriDung) < 1e-15) {
        return saiSoTuyetDoi(giaTriDung, giaTriGanDung);
    }
    return std::fabs((giaTriDung - giaTriGanDung) / giaTriDung);
}

/**
 * Cộng dồn trực tiếp các số hạng (minh họa sai số tích lũy khi cộng số nhỏ vào số lớn)
 * @param terms Danh sách các số hạng cần cộng
 * @return Tổng của tất cả số hạng
 */
double tongTrucTiep(const std::vector<double>& terms) {
    double s = 0.0;
    for (double t : terms) s += t;
    return s;
}

/**
 * Cộng dồn sau khi sắp xếp số hạng theo độ lớn tăng dần (giảm mất mát chữ số có nghĩa)
 * @param terms Danh sách các số hạng cần cộng
 * @return Tổng với thứ tự cộng tối ưu hơn
 */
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

/**
 * Ước lượng sai số lan truyền của hàm hai biến z = f(x, y) theo công thức tuyến tính
 * @param dfDx Giá trị đạo hàm riêng ∂f/∂x tại điểm xét
 * @param dfDy Giá trị đạo hàm riêng ∂f/∂y tại điểm xét
 * @param deltaX Sai số tuyệt đối của x
 * @param deltaY Sai số tuyệt đối của y
 * @return Ước lượng sai số tuyệt đối Δz ≈ |∂f/∂x|Δx + |∂f/∂y|Δy
 */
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

    double dz = uocLuongSaiSoHam(5.0, 10.0, 0.1, 0.05);
    std::cout << "Sai so uoc luong z=x*y: " << dz << "\n";
    return 0;
}
