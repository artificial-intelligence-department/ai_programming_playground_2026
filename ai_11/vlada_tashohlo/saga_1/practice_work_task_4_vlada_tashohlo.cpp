#include <iomanip>
#include <iostream>
#include <limits>

int main() {
    double number;
    double sum = 0.0;
    int count = 0;  // Цілочисельний лічильник додатних чисел.
    using namespace std;

    cout << "Введіть додатні числа (введіть 0 або від’ємне число для завершення):\n";

    // Цикл while зчитує числа до ознаки завершення.
    while (true) {
        if (!(cin >> number)) {
            if (cin.eof() || cin.bad()) break;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Помилка: введіть число. Спробуйте ще раз:\n";
            continue;  // Повторюємо введення після помилки.
        }

        if (number <= 0.0) {
            break;  // Нуль або від’ємне число завершують цикл.
        }

        sum += number;
        ++count;
    }

    if (count == 0) {
        cout << "Не введено жодного додатного числа.\n";
        return 0;
    }

    cout << fixed << setprecision(2)
         << "Сума: " << sum << '\n'
         << "Середнє арифметичне: " << sum / count << '\n';
    return 0;
}
