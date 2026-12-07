/*
Назва: Завдання 6, Algotester 2 - Дракон і кросворд
Автор: Бичковський Володимир
Група: ШІ-11
*/

#include <iostream>

using namespace std;

int main() {
    int n, m;
    cin >> n >> m;

    // Вказівники та двовимірний масив для зберігання символів таблиці кросворду
    char** grid = new char*[n];
    for (int i = 0; i < n; i++) {
        grid[i] = new char[m];
    }

    // Двовимірні масиви для підрахунку кількості кожної букви в рядках і стовпцях
    int rowCount[100][26] = {0};
    int colCount[100][26] = {0};

    // Вкладені цикли for для зчитування таблиці та підрахунку входжень букв
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> grid[i][j];
            int letterIndex = grid[i][j] - 'a';
            rowCount[i][letterIndex]++;
            colCount[j][letterIndex]++;
        }
    }

    // Умовний оператор if для виведення букв без повторів у рядку та стовпці
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            int letterIndex = grid[i][j] - 'a';
            if (rowCount[i][letterIndex] == 1 && colCount[j][letterIndex] == 1) {
                cout << grid[i][j];
            }
        }
    }
    cout << "\n";

    // Звільнення динамічної пам'яті двовимірного масиву через вказівники
    for (int i = 0; i < n; i++) {
        delete[] grid[i];
    }
    delete[] grid;

    return 0;
}