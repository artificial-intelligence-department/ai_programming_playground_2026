#include <iostream>
#include <string>
using namespace std;

char matrix[1000][1000]; // двовимірний масив

int main() {
    int n;
    cin >> n;

    for (int i {0}; i < n; i++) {
        string row;
        cin >> row;

        for (int j {0}; j < n; j++) {
            matrix[i][j] = row[j];
        }
    }

    int is_symmetric {1};

    for (int i {0}; i < n; i++) {
        for (int j {i + 1}; j < n; j++) {
            if (matrix[i][j] != matrix[j][i]) is_symmetric = 0;
        }
    }

    if (is_symmetric == 1) cout << "Yes";
    else cout << "No";
}