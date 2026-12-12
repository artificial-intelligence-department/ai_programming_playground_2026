#include <iostream>
#include <cmath>
#include <algorithm>

int main() {
    int n, m; std::cin >> n >> m;
    int a[2005], b[2005];

    for (int i = 0; i < n; i++) std::cin >> a[i];
    for (int i = 0; i < m; i++) std::cin >> b[i];

    long long (*dp)[2005] = new long long[2005][2005](); // Критерій 17: вказівник на двовимірний масив у купі - 32 МБ не вміщаються на стек
    long long answer = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            dp[i][j] = abs(a[i] - b[j]);
            if (i > 0 && j > 0)
                dp[i][j] += dp[i - 1][j - 1];
            answer = std::max(answer, dp[i][j]);
        }
    }

    std::cout << answer;

    delete[] dp;
    return 0;
}