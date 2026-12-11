#include <iostream>
#include <cmath>
#include <cstdio>

using namespace std;

// в коді використано параметри та аргументи функції, тому що в задачі задано функцію
double y(double x, int a, int b = 2)
{
    // в коді використані умовні оператори та розгалуження, бо функція розгалужується
    if (x < b)
    {
        // в коді використано математичні операції та математичні функції, бо в функції є математичні операції
        return sin(abs(a * x + pow(b, a)));
    }
    else
    {
        return cos(abs(a * x - pow(b, a)));
    }
}

void printBorder(int cols)
{
    printf("+------+");
    for (int i = 0; i < cols; i++)
    {
        printf("-----------+");
    }
    printf("\n");
}

int main()
{
    // в коді використана як мінімум одна цілочисельна константа, бо початкове значення ціле
    const int x = 1;
    // в коді використана як мінімум одна цілочисельна змінна, бо початкове значення ціле
    int a = 1;

    const int rowsA = 5;
    const int colsX = 21;

    // в коді використаний двовимірний масив, бо змінюються дві змінні
    // в коді використано вказівники для динамічного двохвимірного масиву
    double** c = new double*[rowsA];
    for (int i = 0; i < rowsA; i++)
    {
        c[i] = new double[colsX];
    }

    // в коді використаний for цикл для роботи з двохвимірним масивом
    for (int i = 0; i < rowsA; i++)
    {
        for (int j = 0; j < colsX; j++)
        {
            c[i][j] = y(x + 0.1 * j, a + i);
        }
    }

    printBorder(rowsA);
    printf("|  x   |");
    for (int i = 0; i < rowsA; i++)
    {
        printf("   a = %-2d  |", a + i);
    }
    printf("\n");
    printBorder(rowsA);

    for (int j = 0; j < colsX; j++)
    {
        printf("| %4.1f |", x + 0.1 * j);
        for (int i = 0; i < rowsA; i++)
        {
            printf("  %7.4f  |", c[i][j]);
        }
        printf("\n");
    }
    printBorder(rowsA);
    for (int i = 0; i < rowsA; i++)
    {
        delete[] c[i];
    }
    delete[] c;
}