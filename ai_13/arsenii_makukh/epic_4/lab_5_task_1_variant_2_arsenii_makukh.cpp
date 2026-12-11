/*
Назва: Lab 5 - Variant 2
Автор: Макух Арсеній
Група: ШІ-13
*/

#include <iostream>
using namespace std;

const int MAX = 100;

void swapRows(int M[][MAX], int row1, int row2, int cols) {
    for (int j = 0; j < cols; j++) {
        int temp = M[row1][j];
        M[row1][j] = M[row2][j];
        M[row2][j] = temp;
    }
}

void sortByThirdColumn(int M[][MAX], int rows, int cols) {
    for (int i = 0; i < rows - 1; i++) {
        for (int j = i + 1; j < rows; j++) {
            if (M[i][2] > M[j][2]) {
                swapRows(M, i, j, cols);
            }
        }
    }
}

void printMatrix(int M[][MAX], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cout << M[i][j] << " ";
        }
        cout << endl;
    }
}

int main() {
    int M[MAX][MAX];
    int rows, cols;

    cout << "Введіть кількість рядків (1-100): ";
    if (!(cin >> rows) || rows < 1 || rows > MAX) {
        cout << "Помилка введення кількості рядків!" << endl;
        return 1;
    }

    cout << "Введіть кількість стовпців (3-100): ";
    if (!(cin >> cols) || cols < 3 || cols > MAX) {
        cout << "Помилка введення кількості стовпців!" << endl;
        return 1;
    }

    cout << "Введіть елементи матриці:" << endl;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (!(cin >> M[i][j])) {
                cout << "Помилка введення елемента!" << endl;
                return 1;
            }
        }
    }

    cout << "Початкова матриця:" << endl;
    printMatrix(M, rows, cols);

    sortByThirdColumn(M, rows, cols);

    cout << "Матриця після сортування за третім стовпцем:" << endl;
    printMatrix(M, rows, cols);

    return 0;
}
