/*
Назва: Завдання 4, Варіант 23
Автор: Бичковський Володимир
Група: ШІ-11
*/

#include <iostream>
#include <iomanip>

using namespace std;

// Функція для обчислення значення підінтегрального виразу
double f(double x) {
    return 5.0 * x * x - x + 2.0;
}

// Рекурсивна функція для обчислення суми значень у серединах відрізків
double integrateRectangles(double a, double h, int n, int i = 0) {
    // Базова умова виходу з рекурсії після опрацювання всіх розбиттів
    if (i >= n) {
        return 0.0;
    }

    double x = a + h * (i + 0.5);
    // Рекурсивний виклик для додавання наступного прямокутника
    return f(x) + integrateRectangles(a, h, n, i + 1);
}

int main() {
    double a, b;
    int n;

    cout << "Обчислення інтеграла функції f(x) = 5x^2 - x + 2 методом прямокутників." << endl;
    cout << "Введіть нижню межу a > ";
    cin >> a;
    cout << "Введіть верхню межу b > ";
    cin >> b;

    // Цикл do while для валідації кількості кроків інтегрування
    do {
        cout << "Введіть кількість розбиттів n від 1 до 5000 > ";
        cin >> n;

        if (n <= 0 || n > 5000) {
            cout << "Помилка: введіть ціле число в межах від 1 до 5000." << endl;
        }
    } while (n <= 0 || n > 5000);

    double h = (b - a) / n;
    double integral = integrateRectangles(a, h, n) * h;

    // Виведення обчисленого інтеграла із заданою точністю
    cout << fixed << setprecision(4);
    cout << "Наближене значення інтеграла: " << integral << endl;

    return 0;
}