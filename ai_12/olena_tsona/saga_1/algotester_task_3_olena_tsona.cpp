#include <iostream>
using namespace std;

// 7. Двовимірний масив: лотерейна таблиця n x m
int a[1005][1005];

int main() {
    int n, m;
    cin >> n >> m;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> a[i][j];
        }
    }

    int answer = 1000000;   

    for (int j = 0; j < m; j++) {
        int colMax = a[0][j];

        for (int i = 1; i < n; i++) {
            if (a[i][j] > colMax) {
                colMax = a[i][j];
            }
        }

        if (colMax < answer) {
            answer = colMax;
        }
    }

    cout << answer << endl;

    return 0;
}