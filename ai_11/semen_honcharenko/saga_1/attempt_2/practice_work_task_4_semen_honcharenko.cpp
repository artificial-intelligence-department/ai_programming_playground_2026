/*
    Розрахункова робота. Завдання 4. Варіант 14.
    Гончаренко Семен
    ШІ-11
*/
#include <iostream>
using namespace std;

// 13. в коді використано параметри та аргументи функції - count (скільки чисел уже введено) і sum (їх сума) передаються як аргументи
void readNext(int count, double sum) {
    if (count == 5) {
        return;
    }
    double number;
    cout << "Введіть число " << count + 1 << " > ";
    cin >> number;
    sum += number;
    cout << "Середнє арифметичне введених чисел: " << sum / (count + 1) << "\n";
    // 12. в коді використано рекурсивну функцію - readNext викликає сама себе для наступного числа, поки не введено п'ять чисел
    readNext(count + 1, sum);
}

int main() {
    readNext(0, 0);

    return 0;
}