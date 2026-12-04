#include <iostream>

using namespace std;

// Двовимірний масив — для зберігання квадратної матриці символів розміру n x n
char matrix[1005][1005];

int main() {
    int n = 0;
    cin >> n;

    for (int i = 0; i < n; i++) {
        cin >> matrix[i];
    }

    bool isSymmetric = true;

    for (int i = 0; i < n && isSymmetric; i++) {
        for (int j = i + 1; j < n; j++) {
            if (matrix[i][j] != matrix[j][i]) {
                isSymmetric = false;
            }
        }
    }

    if (isSymmetric) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }

    return 0;
}
