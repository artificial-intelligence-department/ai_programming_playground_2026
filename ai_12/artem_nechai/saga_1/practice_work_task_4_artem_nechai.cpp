#include <iostream>
#include <iomanip>

using namespace std;

// Критерій 16. в коді використано свою структуру даних
// Ціль застосування: зручне читання циклу в main
struct Number {
    int value, valueSquared;
    Number(int v) : value(v), valueSquared(v * v) {}
};

// Критерій 15. в коді використано оператори виведення та введення даних
// Ціль застосування: зручне читання циклу в main
ostream& operator<<(ostream& os, Number number) {
    os << "| " << right << setw(5) << number.value << " | " << setw(7) << number.valueSquared << " |\n";
    return os;
}

int main() {
    const int NUMBER_COUNT = 10;
    const int NUMBER_START = 1;
    const int NUMBER_END = NUMBER_START + NUMBER_COUNT;

    cout << "+-------+---------+\n| Число | Квадрат |\n+-------+---------+\n";
    // Критерій 10. в коді використаний for цикл
    for (int i = NUMBER_START; i < NUMBER_END; ++i) {
        cout << Number(i) << "+-------+---------+\n";
    }

    return 0;
}