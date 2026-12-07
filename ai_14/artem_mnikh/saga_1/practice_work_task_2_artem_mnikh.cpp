                                                                                        #include <iostream>
#include <cmath>

using namespace std;

int main() {
    // 1. Використав цілочисельну змінну для підрахунку кількості негативних значень функції
    int count = 0;

    double x = 0.3;
    double hx = 0.1;

    // 9. Використав цикл while, щоб поступово пройти всі значення x від 0.3 до 5 з кроком 0.1
    while (x <= 5.0001) {
        double p1 = cos(pow(x, 2));
        double p2 = exp(-x);
        double y = p1 * p2;

        // 5. Використав умовний оператор if, щоб перевірити, чи вийшло значення y від'ємним
        if (y < 0) {
            count++;
        }

        x += hx;
    }

    cout << "Кількість негативних значень: " << count << endl;

    return 0;
}