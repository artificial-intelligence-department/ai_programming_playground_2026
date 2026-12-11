/* 
Petro Stetsiuk 
AI-12 
Task - Симетрична матриця
*/
#include <iostream>
using namespace std;

char a[1000][1000];     // двовимірний масив для матриці

int main() {
    int n;
    cin >> n;

    // Зчитуємо матрицю по одному символу
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cin >> a[i][j];

    // Порівнюємо кожен елемент із симетричним відносно діагоналі
    for (int i = 0; i < n; i++)
        for (int j = 0; j < i; j++)
            if (a[i][j] != a[j][i]) {
                cout << "No" << endl;
                return 0;      
            }

    cout << "Yes" << endl;
}