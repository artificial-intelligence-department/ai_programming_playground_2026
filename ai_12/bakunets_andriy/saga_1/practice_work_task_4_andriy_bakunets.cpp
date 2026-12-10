#include <iostream>

using namespace std;

int main() {

    long long n = 0;
    long long sum = 0;
    long long count = 0;

    bool valid = false;

    do {                                                    // Критерій 8 - в коді використаний do while цикл, щоб ввід був до моменту правильного вводу
        valid = true;

        cout << "Введіть кількість n цілих позитивних парних чисел суму яких ви хочете порахувати: ";

        if (!(cin >> n) || n <= 0) {
            cout << "Помилка! Введіть ціле додатне число." << endl;
            cin.clear();
            cin.ignore(10000, '\n');
            valid = false;
        }
    } while (!valid);

    for (long long i = 1; count < n; i++) {
        if (i % 2 == 0) {
            sum = sum + i;
            count++;
        }
    }

    cout << "Сума перших " << n << " цілих позитивних парних чисел дорівнює: " << sum << endl;

    return 0;
}