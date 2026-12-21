
#include <iostream>
using namespace std;

const int MAX = 1000; // Критерій 4: цілочисельна константа

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m; // Критерій 1: цілочисельна змінна
    cin >> n >> m;

    int a[MAX][MAX]; // Критерій 7: двовимірний масив

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> a[i][j];
        }
    }

    int answer = 2 * MAX;

    for (int j = 0; j < m; j++) {
        int mx = 0;

        for (int i = 0; i < n; i++) {
            if (a[i][j] > mx) {
                mx = a[i][j];
            }
        }

        if (mx < answer) {
            answer = mx;
        }
    }

    cout << answer;

    return 0;
}