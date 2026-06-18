// Chương 6: Tích phân Monte Carlo
#include <cmath>
#include <functional>
#include <iostream>
#include <random>

double tichPhanMonteCarlo(std::function<double(double)> f,
                          double a, double b, int samples, unsigned seed = 42) {
    std::mt19937 rng(seed);
    std::uniform_real_distribution<double> dist(a, b);

    double sum = 0.0;
    for (int i = 0; i < samples; ++i) sum += f(dist(rng));
    return (b - a) * sum / samples;
}

int main() {
    auto f = [](double x) { return std::sin(x); };
    double kq = tichPhanMonteCarlo(f, 0, M_PI, 100000);
    std::cout << "Monte Carlo: " << kq << " (dung: 2)\n";
    return 0;
}
