#include <iostream>
using namespace std;

// 12. Використано власні функції (znajtyRyadokAndriya та znajtyStovpchykOli)
// 13. Використано передачу параметрів двовимірного вказівника matrix та розмірів n, m у функцію 
// 17. Використано вказівники. Вказівник на масив вказівників long long** matrix
int znajtyRyadokAndriya(long long** matrix, int n, int m) {
    for (int r = 0; r < n; r++) {
        bool pidhodyt = true;
        for (int j = 0; j < m; j++) {
            for (int i = 0; i < n; i++) {
                if (matrix[i][j] > matrix[r][j]) {
                    pidhodyt = false;
                    break;
                }
            }
            if (!pidhodyt) break;
        }
        if (pidhodyt) {
            return r + 1;
        }
    }
    return -1;
}
int znajtyStovpchykOli(long long** matrix, int n, int m) {
    for (int c = 0; c < m; c++) {
        bool pidhodyt = true;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (matrix[i][j] < matrix[i][c]) {
                    pidhodyt = false;
                    break;
                }
            }
            if (!pidhodyt) break;
        }
        if (pidhodyt) {
            return c + 1;
        }
    }
    return -1;
}

int main() {
    int n, m;
    cin >> n >> m;
    // 7. Використано двовимірний динамічний масив
    // 17. Використано вказівники для виділення пам'яті через long long** та new
    long long** matrix = new long long*[n];
    for (int i = 0; i < n; i++) {
        matrix[i] = new long long[m];
    }
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> matrix[i][j];
        }
    }
    cout << znajtyRyadokAndriya(matrix, n, m) << endl;
    cout << znajtyStovpchykOli(matrix, n, m) << endl;
    for (int i = 0; i < n; i++) {
        delete[] matrix[i];
        matrix[i] = nullptr;
    }
    delete[] matrix;
    matrix = nullptr;
    return 0;
}