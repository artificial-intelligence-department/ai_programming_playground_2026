#include <iostream>
#include <iomanip>

using namespace std;

// Критерій: рекурсивна функція - послідовний вивід рядків таблиці значень функції
void printTableRecursive(double table[][2], int index, int count) {
    if (index >= count) {
        return;
    }
    cout << "| " << setw(7) << fixed << setprecision(1) << table[index][0]
         << " | " << setw(8) << setprecision(2) << table[index][1] << " |" << endl;
    printTableRecursive(table, index + 1, count);
}

int main() {
    // Критерій: двовимірний масив - зберігання пар значень (x, y) для таблиці функції
    double table[17][2];

    double x = -4.0;
    double xEnd = 4.0;
    double step = 0.5;
    int count = 0;

    // Критерій: while цикл - ітеративне обчислення значень функції y = 2x^2 - 5x - 8 на [-4; 4]
    while (x <= xEnd + 1e-9 && count < 17) {
        table[count][0] = x;
        table[count][1] = 2.0 * x * x - 5.0 * x - 8.0;
        x += step;
        count++;
    }

    cout << "Таблиця значень функції y = 2x^2 - 5x - 8 на [-4; 4] з кроком 0.5:" << endl;
    cout << "+---------+----------+" << endl;
    cout << "|    x    |    y     |" << endl;
    cout << "+---------+----------+" << endl;
    printTableRecursive(table, 0, count);
    cout << "+---------+----------+" << endl;

    return 0;
}
