#include <iostream>

using namespace std;

int main() {
    int n;
    cin >> n;

    int *arr = new int[n];
    int *dp = new int[n];

    // Критерій 10: цикл for - записує введені значення у масив
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
        dp[i] = 1;
    }
    
    int max_count = 1;
    
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++) {
            if (arr[i] > arr[j] && dp[j] + 1 > dp[i]) {
                dp[i] = dp[j] + 1;
            }
        }
        if (dp[i] > max_count) {
            max_count = dp[i];
        }
    }
    
    cout << max_count;
    delete[] arr;
    delete[] dp;
    return 0;
}