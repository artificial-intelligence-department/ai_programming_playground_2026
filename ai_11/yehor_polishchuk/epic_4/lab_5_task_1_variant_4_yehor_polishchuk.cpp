#include <iostream>

using namespace std;

const int N = 100;

int main() {
    int a[N][N];
    int n, m;
    cout << "Введіть кількість рядків та стовпців матриці: ";
    cin >> n >> m;  

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> a[i][j];
        }
    }

    bool ok = true;

    for (int i = 0; i < n && ok; i++) {
        for (int k = i; k < n && ok; k++) {
            // скалярний добуток 
            int s = 0;
            for (int j = 0; j < m; j++) {
                s += a[i][j] * a[k][j];
            }

            int need = (i == k) ? 1 : 0;

            if (s != need) {
                ok = false;
            }
        }
    }

    if (ok) {
        cout << "Матриця ортонормована" << endl;
    } else {
        cout << "Матриця не ортонормована" << endl;
    }

    return 0;
}