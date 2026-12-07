#include <iostream>
#include <cmath>
using namespace::std;
// Критерій 16 власна структура даних - для групування змінних виразу
// Критерій 2 дійсна змінна - для збереження змінних виразу
struct variables {
    float x = 1;
    float y = 1;
};
// Критерій 13 параметри та аргументи функцій - для обрахування виразу
// Критерій 14 математичні функції та операції - для обрахування виразу
// Критерій 17 вказівники - для передачі змінних у функцію
void calculation (double *a, double *b, variables v) {
    *a = (sqrt(fabs(v.x - 1)) - sqrt(v.y)) / (1 + pow(v.x, 2) / 2 + pow(v.y, 2) / 4); // критерій 14 для виконання завдання
    *b = cos(exp(v.x + 3)) / sin(exp(v.x + 3));
}

int main () {
    double a,b; // критерій 3 double - для запису результатів
    variables v;
    calculation(&a, &b, v);
    cout << a << endl << b << endl;
    return 0;
}