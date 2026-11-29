/*
Saga 1. Програмний Код №7
Algotester, задача "Симетрична матриця"
Автор: Кучер Дмитро
Група: ШІ-11
*/

#include <iostream>
#include <string>
using namespace std;

int main () {

    int n;
    cin >> n;

    int matrix[1000][1000]; // вимога №7. використовуємо двовимірний масив для створення матриці
    for (int i = 0; i<n; i++) {
        string row;
        cin >> row;
        for (int j = 0; j<n; j++) {
            matrix[i][j] = int (row[j]);
        }
    }

    bool isGood = true;

    for (int i = 0; i<n; i++) {
        for (int j = 0; j<n; j++) {
            if (matrix[i][j] != matrix[j][i]) isGood = false;
        }
    }

    isGood ? cout << "Yes" : cout << "No";   

    return 0;
}