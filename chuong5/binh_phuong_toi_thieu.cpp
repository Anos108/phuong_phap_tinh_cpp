// Chương 5.5: Xấp xỉ bình phương tối thiểu bằng đa thức
#include <cmath>
#include <iostream>
#include <vector>

using Matrix = std::vector<std::vector<double>>;
using Vector = std::vector<double>;

/**
 * Chuyển vị ma trận
 * @param A Ma trận m×n
 * @return Ma trận chuyển vị A^T kích thước n×m
 */
Matrix chuyenVi(const Matrix& A) {
    int m = static_cast<int>(A.size());
    int n = static_cast<int>(A[0].size());
    Matrix At(n, Vector(m));
    for (int i = 0; i < m; ++i)
        for (int j = 0; j < n; ++j) At[j][i] = A[i][j];
    return At;
}

/**
 * Nhân hai ma trận C = A·B
 * @param A Ma trận m×p
 * @param B Ma trận p×n
 * @return Ma trận tích C kích thước m×n
 */
Matrix nhanMaTran(const Matrix& A, const Matrix& B) {
    int m = static_cast<int>(A.size());
    int n = static_cast<int>(B[0].size());
    int p = static_cast<int>(B.size());
    Matrix C(m, Vector(n, 0.0));
    for (int i = 0; i < m; ++i)
        for (int j = 0; j < n; ++j)
            for (int k = 0; k < p; ++k) C[i][j] += A[i][k] * B[k][j];
    return C;
}

/**
 * Giải bài toán bình phương tối thiểu min||Vc - y||² qua phương trình chuẩn V^T V c = V^T y
 * @param V Ma trận Vandermonde hoặc ma trận cơ sở
 * @param y Véc-tơ giá trị quan sát
 * @return Véc-tơ hệ số c tối ưu
 */
Vector giaiHeBinhPhuong(const Matrix& V, const Vector& y) {
    Matrix Vt = chuyenVi(V);
    Matrix A = nhanMaTran(Vt, V);
    Vector b(static_cast<int>(Vt.size()));
    for (int i = 0; i < static_cast<int>(Vt.size()); ++i) {
        b[i] = 0.0;
        for (int j = 0; j < static_cast<int>(y.size()); ++j) b[i] += Vt[i][j] * y[j];
    }

    int n = static_cast<int>(A.size());
    for (int k = 0; k < n; ++k) {
        for (int i = k + 1; i < n; ++i) {
            double m = A[i][k] / A[k][k];
            for (int j = k; j < n; ++j) A[i][j] -= m * A[k][j];
            b[i] -= m * b[k];
        }
    }
    Vector x(n);
    for (int i = n - 1; i >= 0; --i) {
        double s = b[i];
        for (int j = i + 1; j < n; ++j) s -= A[i][j] * x[j];
        x[i] = s / A[i][i];
    }
    return x;
}

/**
 * Xấp xỉ dữ liệu bằng đa thức bậc bac theo phương pháp bình phương tối thiểu
 * @param x Mảng các điểm dữ liệu
 * @param y Giá trị hàm tại các điểm dữ liệu
 * @param bac Bậc đa thức xấp xỉ
 * @return Véc-tơ hệ số đa thức [a0, a1, ..., a_bac]
 */
Vector xapXiDaThuc(const std::vector<double>& x, const std::vector<double>& y, int bac) {
    int m = static_cast<int>(x.size());
    Matrix V(m, Vector(bac + 1));
    for (int i = 0; i < m; ++i) {
        double p = 1.0;
        for (int j = 0; j <= bac; ++j) {
            V[i][j] = p;
            p *= x[i];
        }
    }
    return giaiHeBinhPhuong(V, y);
}

/**
 * Tính giá trị đa thức tại điểm xp từ hệ số
 * @param coef Véc-tơ hệ số [a0, a1, ..., an]
 * @param xp Điểm cần đánh giá
 * @return Giá trị P(xp) = a0 + a1·xp + ... + an·xp^n
 */
double danhGiaDaThuc(const Vector& coef, double xp) {
    double s = 0.0, p = 1.0;
    for (double c : coef) {
        s += c * p;
        p *= xp;
    }
    return s;
}

int main() {
    std::vector<double> x = {0, 1, 2, 3, 4};
    std::vector<double> y = {1, 2.1, 3.9, 6.2, 8.1};

    Vector coef = xapXiDaThuc(x, y, 2);
    std::cout << "He so da thuc bac 2: ";
    for (double c : coef) std::cout << c << " ";
    std::cout << "\nP(2.5) = " << danhGiaDaThuc(coef, 2.5) << "\n";
    return 0;
}
