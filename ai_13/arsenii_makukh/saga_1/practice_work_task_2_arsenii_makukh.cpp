// variant 24

#include <iostream>
#include <cmath>

using namespace std;

int main() {
    double y;
    int count = 0;    // 1. int: лічильник кількості від'ємних значень функції

    for (double x = 0.3; x <= 5; x += 0.1) {    // 10. for: перебір x від 0.3 до 5 з кроком 0.1
        y = cos(pow(x, 2)) * exp(-x); // 14. математичні функції cos, pow, exp

        if (y < 0) {    // 5. умовний оператор: перевірка, чи значення функції від'ємне
            count++;
        }
    }

    cout << "Кількість разів: " << count << endl;

    return 0;
}
