#include <iostream>
#include <iomanip>

using namespace std;

const double X_START = -4.0;
const double X_END = 4.0;
const double STEP = 0.5;

//Вимога: цілочисельні константи - кількість рядків таблиці (від -4 до 4 з кроком 0.5 -> 17 значень) і стовпців (x та y)
const int ROWS = 17;
const int COLS = 2;

double calcY(double x);
void fillTable(double table[][COLS], int rows);
void printTable(double table[][COLS], int row, int rows);

int main()
{
    //Вимога: двовимірний масив - у кожному рядку зберігаємо пару (x, y)
    double table[ROWS][COLS];
    fillTable(table, ROWS);

    cout << "Таблиця значень функції y = 2x^2 - 5x + 8" << endl;
    cout << "на проміжку від " << X_START << " до " << X_END << " з кроком " << STEP << endl;
    cout << "-----------------" << endl;
    cout << setw(6) << "x" << " |" << setw(8) << "y" << endl;
    cout << "-----------------" << endl;
    cout << fixed << setprecision(2);
    printTable(table, 0, ROWS);
    cout << "-----------------" << endl;

    return 0;
}

double calcY(double x)
{
    return 2 * x * x - 5 * x + 8;
}

//Вимога: параметри та аргументи функції - функція отримує масив і кількість рядків
void fillTable(double table[][COLS], int rows)
{
    for(int i = 0; i < rows; i++)
    {
        double x = X_START + i * STEP;
        table[i][0] = x;
        table[i][1] = calcY(x);
    }
    return;
}

//Вимога: рекурсивна функція - виводить поточний рядок і викликає себе для наступного, база рекурсії: row == rows
void printTable(double table[][COLS], int row, int rows)
{
    if(row == rows) return;
    cout << setw(6) << table[row][0] << " |" << setw(8) << table[row][1] << endl;
    printTable(table, row + 1, rows);
    return;
}
