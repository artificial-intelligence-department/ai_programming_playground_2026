#include <iostream>
#include <cstdlib>

using namespace std;

int main() {
#ifdef _WIN32
    system("chcp 65001 > nul");
#endif
    int n;
    // Do while цикл: перепитуємо кількість, доки користувач не введе додатне число
    do {
        cout << "Введіть кількість парних чисел n (n > 0) > ";
        cin >> n;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            n = 0;
        }
    } while (n <= 0);

    long long sum = 0;
    int i = 1;
    // While цикл: додаємо парні числа 2, 4, 6, ... поки не наберемо n доданків
    while (i <= n) {
        sum += 2 * i;
        i++;
    }

    cout << "Сума перших " << n << " додатних парних чисел: " << sum << endl;
    return 0;
}