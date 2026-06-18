// Chương 5.2: Nội suy Lagrange
#include <iostream>
#include <vector>

double noiSuyLagrange(const std::vector<double>& x, const std::vector<double>& y, double xp) {
    int n = static_cast<int>(x.size());
    double result = 0.0;

    for (int i = 0; i < n; ++i) {
        double Li = 1.0;
        for (int j = 0; j < n; ++j) {
            if (j != i) Li *= (xp - x[j]) / (x[i] - x[j]);
        }
        result += y[i] * Li;
    }
    return result;
}

int main() {
    std::vector<double> x = {0, 1, 2, 3};
    std::vector<double> y = {1, 3, 2, 5};

    std::cout << "P(1.5) = " << noiSuyLagrange(x, y, 1.5) << "\n";
    return 0;
}
