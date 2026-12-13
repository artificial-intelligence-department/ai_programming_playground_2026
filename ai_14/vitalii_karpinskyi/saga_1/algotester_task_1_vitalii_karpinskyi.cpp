#include <iostream>

using namespace std;

int main() {
    int m, n;
    cin >> n >> m;
    
    char **text = new char*[n];
    for (int i = 0; i < n; i++) {
        text[i] = new char[m];
    }
    // 7. В коді використаний двовимірний масив для зберігання кросворду
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> text[i][j];
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            bool ok = true;
            for (int rows = 0; rows < n; rows++) {
                if (text[i][j] == text[rows][j]) {
                    // 11. В коді використані оператори break(для оптимізації) та continue(для пропуску поточного елементу)
                    if (i == rows) continue;
                    ok = false;
                    break;
                }
            }
            for (int cols = 0; cols < m; cols++) {
                if (text[i][j] == text[i][cols]) {
                    if (j == cols) continue;
                    ok = false;
                    break;
                }
            }
            if (ok) {
                cout << text[i][j];
            }
        }
    }
    for (int i = 0; i < n; i++) {
        delete[] text[i];
    }
    delete[] text;

    return 0;
}