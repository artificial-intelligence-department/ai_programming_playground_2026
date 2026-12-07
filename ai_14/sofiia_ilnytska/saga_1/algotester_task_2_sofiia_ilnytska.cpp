#include <iostream>
using namespace std;

int main() {
    int n;
    cin >> n;
    // Вимога 7: в коді використаний двовимірний масив 
    int N[n][n];
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if ((i + j) % 2 == 0) {
                N[i][j] = 1;
            } else {
                N[i][j] = 0;
            }
        }
    }
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cout << N[i][j] << " ";
        }
        cout << endl;
    }
    return 0;
}