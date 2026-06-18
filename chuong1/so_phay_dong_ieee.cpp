// Chương 1: Biểu diễn số dấu phẩy động, chuẩn IEEE 754 (double)
#include <bitset>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <iomanip>
#include <iostream>

struct Float754 {
    uint64_t sign;
    uint64_t exponent;
    uint64_t mantissa;
    double value;
};

Float754 phanTichDouble(double x) {
    uint64_t bits;
    std::memcpy(&bits, &x, sizeof(double));

    Float754 f;
    f.sign = (bits >> 63) & 1;
    f.exponent = (bits >> 52) & 0x7FF;
    f.mantissa = bits & ((1ULL << 52) - 1);

    int exp = static_cast<int>(f.exponent) - 1023;
    double frac = 1.0 + static_cast<double>(f.mantissa) / (1ULL << 52);
    f.value = (f.sign ? -1.0 : 1.0) * frac * std::pow(2.0, exp);
    return f;
}

double lapDouble(uint64_t sign, int exponent, uint64_t mantissa) {
    uint64_t bits = (sign & 1ULL) << 63;
    bits |= (static_cast<uint64_t>(exponent + 1023) & 0x7FFULL) << 52;
    bits |= mantissa & ((1ULL << 52) - 1);
    double x;
    std::memcpy(&x, &bits, sizeof(double));
    return x;
}

void inPhanTich(double x) {
    Float754 f = phanTichDouble(x);
    std::cout << std::setprecision(17) << "Gia tri: " << x << "\n";
    std::cout << "Dau: " << f.sign << ", mu: " << (static_cast<int>(f.exponent) - 1023)
              << ", phan dinh: " << f.mantissa << "\n";
}

int main() {
    double a = 3.141592653589793;
    inPhanTich(a);

    double b = lapDouble(0, 2, 0);  // 1.0 * 2^2 = 4.0
    std::cout << "Lap lai tu bit: " << b << "\n";

    // Machine epsilon
    double eps = 1.0;
    while (1.0 + eps != 1.0) eps /= 2.0;
    std::cout << "Machine epsilon (double): " << eps << "\n";
    return 0;
}
