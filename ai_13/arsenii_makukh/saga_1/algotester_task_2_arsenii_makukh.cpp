// Замовлення від квітникарів

#include <iostream>

using namespace std;

int main() {
    const int SIZE = 100;
    int n, m;

    if (!(cin >> n >> m) || n < 1 || n > SIZE || m < 1 || m > SIZE) {
        return 1;
    }

    int flowers[SIZE][SIZE];
    int rows[SIZE] = {0};
    int cols[SIZE] = {0};
    int i = 0;

    while (i < n) {
        for (int j = 0; j < m; j++) {
            if (!(cin >> flowers[i][j]) || flowers[i][j] < 0 || flowers[i][j] > 1000) {
                return 1;
            }

            rows[i] += flowers[i][j];
            cols[j] += flowers[i][j];
        }

        i++;
    }

    int maxFlowers = 0;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            int sum = rows[i] + cols[j] - flowers[i][j];

            if (sum > maxFlowers) {
                maxFlowers = sum;
            }
        }
    }

    cout << maxFlowers << endl;

    return 0;
}