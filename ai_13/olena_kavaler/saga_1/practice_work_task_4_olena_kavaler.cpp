
#include <iostream>
using namespace std;

int main() {
    // Вимога 4: цілочисельна константа, бо найбільший степінь (10) не змінюється під час роботи програми
    const int MAX_POWER = 10;
    cout << "Таблиця степенів двійки" << endl;
    cout << "n\t2^n" << endl;
    int power = 1;
    for (int n = 0; n <= MAX_POWER; n++) {
        cout << n << "\t" << power << endl;
        power = power * 2;
    }
    return 0;
}