// Лабораторна робота № 5, варіант 16
// Онишко Даніель, ШІ-14
#include <iostream>
#include <iomanip>

using namespace std;

const int MAX = 20;

void readMatrix(int matrix[][MAX], int n) {
    cout << "Введіть матрицю " << n << " x " << n << " (по рядках):\n";
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cin >> matrix[i][j];
}

void printMatrix(const int matrix[][MAX], int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            // елементи бічної діагоналі виділяємо квадратними дужками
            if (i + j == n - 1)
                cout << setw(5) << "[" << matrix[i][j] << "]";
            else
                cout << setw(6) << matrix[i][j] << " ";
        }
        cout << '\n';
    }
}

// Шукає в стовпці col рядок із найменшим елементом, більшим за lowerBound.
// Повертає -1, якщо такого елемента немає.
int findNextGreater(const int matrix[][MAX], int n, int col,
                    bool hasBound, int lowerBound) {
    int bestRow = -1;
    for (int row = 0; row < n; row++) {
        int value = matrix[row][col];
        if (hasBound && value <= lowerBound)
            continue;
        if (bestRow == -1 || value < matrix[bestRow][col])
            bestRow = row;
    }
    return bestRow;
}

// Пробує розставити елементи. Якщо вдається - переставляє їх у матриці
bool arrangeSideDiagonal(int matrix[][MAX], int n) {
    bool hasPrevious = false;
    int previous = 0;

    for (int i = 0; i < n; i++) {
        int col = n - 1 - i;            // стовпець, що перетинає діагональ у рядку i
        int row = findNextGreater(matrix, n, col, hasPrevious, previous);
        if (row == -1)
            return false;

        // ставимо знайдений елемент на діагональ обміном у межах стовпця
        int temp = matrix[i][col];
        matrix[i][col] = matrix[row][col];
        matrix[row][col] = temp;

        previous = matrix[i][col];
        hasPrevious = true;
    }
    return true;
}

int main() {
    int matrix[MAX][MAX];
    int n;

    cout << "Введіть N (1.." << MAX << "): ";
    if (!(cin >> n) || n < 1 || n > MAX) {
        cout << "Некоректний розмір матриці\n";
        return 1;
    }

    readMatrix(matrix, n);
    if (!cin) {
        cout << "Елементи матриці мають бути цілими числами\n";
        return 1;
    }

    cout << "\nПочаткова матриця (бічна діагональ у дужках):\n";
    printMatrix(matrix, n);

    if (arrangeSideDiagonal(matrix, n)) {
        cout << "\nТак, можна. Матриця після перестановок у стовпцях:\n";
        printMatrix(matrix, n);
    } else {
        cout << "\nНі, розташувати елементи на бічній діагоналі за зростанням неможливо\n";
    }
    return 0;
}