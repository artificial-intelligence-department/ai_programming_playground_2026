#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

// Критерій 4: цілочисельна константа задає показник степеня функції.
const int POWER = 2;

double f(double x) {
    return pow(x, POWER);
}

int main() {
    // Критерій 2: дійсні змінні float зберігають введені межі інтегрування.
    float a, b;
    int n;

    cout << "Обчислення інтеграла функції f(x) = x^2 методом трапецій.\n";

    cout << "Введіть нижню межу інтегрування: ";
    cin >> a;

    cout << "Введіть верхню межу інтегрування: ";
    cin >> b;

    cout << "Введіть кількість трапецій: ";
    cin >> n;

    if (!cin || n <= 0) {
        cout << "Помилка: введіть числові межі та додатну цілу кількість трапецій.\n";
        return 1;
    }

    double left = a, right = b;
    double h = (right - left) / n;
    double sum = (f(left) + f(right)) / 2.0;

    for (int i = 1; i < n; i++) {
        double x = left + i * h;
        sum += f(x);
    }

    double integral = h * sum;

    cout << fixed << setprecision(6);
    cout << "Наближене значення інтеграла: " << integral << '\n';

    return 0;
}