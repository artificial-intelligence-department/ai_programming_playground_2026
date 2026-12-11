// Варіант 19

#include <stdio.h>
#include <cmath>

// Вимога 12: Використання рекурсивної функції (Для покрокового заповнення таблиці значень)
// Вимога 13: Використання параметрів та аргументів функції (Для передачі масиву, рядка, меж та кроку)
// Вимога 2: Використання дійсної змінної (Для зберігання меж табулювання та кроку float)
void fillTable(double table[][2], int row, float x, float end, float step)
{
    if (x > end)
        return;

    table[row][0] = x;
    table[row][1] = std::fabs(x);

    fillTable(table, row + 1, x + step, end, step);
}

int main()
{
    const int ROWS = 17, COLS = 2; // Вимога 4: Використання цілочисельної константи (Для уникнення магічних чисел)
    double table[ROWS][COLS]; // Вимога 7: Використання двовимірного масиву (Для збереження пар значень x та y)

    fillTable(table, 0, -4.0f, 4.0f, 0.5f);

    printf("Таблиця значень y = |x|:\n");
    printf("-------------------\n");
    printf("|   x    |   y    |\n");
    printf("-------------------\n");

    for (int i = 0; i < ROWS; i++)
        printf("| %6.1f | %6.1f |\n", table[i][0], table[i][1]);

    printf("-------------------\n");
    return 0;
}