#include <iomanip>
#include <iostream>

using namespace std;

double calculate(int x, int y) {
    // Параметри x і y визначають гілку формули. Викликати лише для x != 5.
    const double shift = x - 5;
    const double shiftCubed = shift * shift * shift;
    if (x > y) {
        return x * x / shiftCubed;
    }
    const double numerator = x - 2;
    return numerator * numerator * numerator / (y * shiftCubed * shift);
}

int main() {
    const int xLast = 10;
    const int xStep = 2;
    const int yLast = 3;
    const int yFirst = -4;

    cout << " x |  y | z\n";
    cout << fixed << setprecision(6);

    // Цілі лічильники й заданий крок дають x = 1, 3, 5, 7, 9 та y = −4…3.
    for (int x = 1; x <= xLast; x += xStep) {
        for (int y = yFirst; y <= yLast; ++y) {
            cout << setw(2) << x << " | " << setw(2) << y << " | ";
            if (x == 5) {
                cout << "не визначено\n";
                continue; // Пропускаємо ділення на нуль, але зберігаємо рядок таблиці.
            }
            // При x <= y маємо y >= x >= 1, тому додатковий множник y ненульовий.
            cout << calculate(x, y) << '\n';
        }
    }
}
