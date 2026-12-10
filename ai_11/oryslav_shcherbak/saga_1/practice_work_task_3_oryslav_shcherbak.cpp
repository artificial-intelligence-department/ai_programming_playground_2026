#include <iostream>
using namespace std;

/*
Завдання 3, варіант 10
Група: ШІ-11
Автор: Щербак Орислав
*/

// Критерій 13: в коді використано параметри та аргументи функції	
double calculateCurrent(int U, int R) {
    return (double)U / R;
}
double calculateDifference(double a, double b, double c, double d) {
    return a * b - c * d;
}
int main() {
    // Критерій 1: в коді використана як мінімум одна цілочисельна змінна
    int U, R;
    double I;
    double a, b, c, d, S;
    cout << "Перша задача:" << endl;
    cout << "Обчислення сили струму в електричному ланцюзі." << endl;
    cout << "Введіть початкові дані:" << endl;
    cout << "Напруга (вольт) > ";
    cin >> U;
    cout << "Опір (Ом) > ";
    cin >> R;
    if (R <= 0) {
        cout << "Опір повинен бути додатним." << endl;
        return 1;
    }
    I = calculateCurrent(U, R);
    cout << "Сила струму: " << I << " Ампер." << endl;
    cout << "Друга задача: " << endl; 
    cout << "Обчислення різниці добутків (a*b) і (c*d).\n";
    cout << "Введіть a: ";
    cin >> a;
    cout << "Введіть b: ";
    cin >> b;
    cout << "Введіть c: ";
    cin >> c;
    cout << "Введіть d: ";
    cin >> d;
    S = calculateDifference(a, b, c, d);
    cout << "Різниця добутків: " << S << endl;
    return 0;
}