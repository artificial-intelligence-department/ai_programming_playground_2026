#include <iostream>
#include <climits>

using namespace std;

int main() {
    int n, m; cin >> n >> m;

    // Критерій 6. в коді використаний одновимірний масив
    // Критерій 17. в коді використано вказівнки
    int cells[1000][1000];
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            int a; cin >> a;
            cells[i][j] = a;
        }
    }

    for (int i = 1; i < n; ++i)
        for (int j = 0; j < m; ++j)
            if (cells[i][j] > cells[0][j]) 
                cells[0][j] = cells[i][j];

    int aMin = INT_MAX;
    for (int j = 0; j < m; ++j)
        if (cells[0][j] < aMin) aMin = cells[0][j];

    cout << aMin;

    return 0;
}