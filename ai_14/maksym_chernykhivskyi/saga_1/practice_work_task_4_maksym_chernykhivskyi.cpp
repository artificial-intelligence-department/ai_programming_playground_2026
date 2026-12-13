#include <iostream>

using namespace std;

// Критерій 12: рекурсивна функція - сума цифр = остання цифра + сума решти цифр числа
int sumDigits(long long n) {
    if (n == 0) {
        return 0;
    }
    return n % 10 + sumDigits(n / 10);
}

int main() {
    long long input_number = 0;
    cout << "Введіть число: ";
    cin >> input_number;

    long long number = 0;
    if (input_number < 0) {
        number = -1 * input_number;
    } else {
        number = input_number;
    }
    int sum = 0;
    long long number_cpy = number;

    // Критерій 8: цикл do while - виконується хоча б раз, тому 0 обробляється коректно
    do {
        int digit = number % 10;
        sum += digit;
    
        number /= 10;
    } while (number != 0);

    cout << "Сума цифр введеного числа (цикл): " << sum << endl;
    cout << "Сума цифр введеного числа (рекурсія): " << sumDigits(number_cpy) << endl;
    return 0;
}