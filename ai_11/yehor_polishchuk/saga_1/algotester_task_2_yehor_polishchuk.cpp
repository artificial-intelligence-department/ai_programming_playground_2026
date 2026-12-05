#include <iostream>
using namespace std;

// Критерій 7: в коді використаний двовимірний масив 
int a[1000][1000];

// Критерій 6: в коді використаний одновимірний масив 
int colMax[1000];

int main() {
    int n, m;
    cin >> n >> m;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> a[i][j];
        }
    }

     for (int j = 0; j < m; j++) {
        colMax[j] = a[0][j];
        for (int i = 1; i < n; i++) {
            if (a[i][j] > colMax[j]) {
                colMax[j] = a[i][j];
            }
        }
    }

    int result = colMax[0];
    for (int j = 1; j < m; j++) {
        if (colMax[j] < result) {
            result = colMax[j];
        }
    }

    cout << result << endl;

    return 0;
}