// Sofiia Lis AI-11 Saga 1, task 7 "Симетрична матриця"
#include <iostream>
using namespace std;

bool rowsSymmetric(char** a, int i, int n) {
    if (i == n) {
        return true;
    }
    for (int j = 0; j < i; j++) {
        if (a[i][j] != a[j][i]) {
            return false;
        }
    }
    // 12. Використала рекурсію
    return rowsSymmetric(a, i + 1, n);
}

int main() {
    int n;
    cin >> n;

    // 7. Використала двовимірний масив (зробила динамічним)
    char** matrix = new char*[n];
    for (int i = 0; i < n; i++) {
        matrix[i] = new char[n];
        for (int j = 0; j < n; j++) {
            cin >> matrix[i][j];
        }
    }

    cout << (rowsSymmetric(matrix, 0, n) ? "Yes" : "No") << endl;

    for (int i = 0; i < n; i++) {
        delete[] matrix[i];
    }
    delete[] matrix;

    return 0;
}
