// Chương 3.3: Phương pháp Gauss-Jordan
#include <iostream>
#include <vector>

using Matrix = std::vector<std::vector<double>>;

Matrix giaiGaussJordan(Matrix aug) {
    int n = static_cast<int>(aug.size());
    int m = static_cast<int>(aug[0].size());

    for (int k = 0; k < n; ++k) {
        double pivot = aug[k][k];
        for (int j = 0; j < m; ++j) aug[k][j] /= pivot;

        for (int i = 0; i < n; ++i) {
            if (i == k) continue;
            double factor = aug[i][k];
            for (int j = 0; j < m; ++j) aug[i][j] -= factor * aug[k][j];
        }
    }
    return aug;
}

int main() {
    // [A | b]
    Matrix aug = {
        {2, 1, -1, 8},
        {-3, -1, 2, -11},
        {-2, 1, 2, -3}
    };

    Matrix result = giaiGaussJordan(aug);
    std::cout << "Nghiem: " << result[0][3] << ", " << result[1][3] << ", " << result[2][3] << "\n";
    return 0;
}
