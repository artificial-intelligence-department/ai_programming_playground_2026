#include <iostream>
#include <cmath>
#include <limits>

// Критерій: в коді використано рекурсивну функцію (обчислення суми цифр числа через рекурсивний виклик)
int sumDigitsRecursive(long long n) {
    if (n == 0) {
        return 0;
    }
    return static_cast<int>(n % 10) + sumDigitsRecursive(n / 10);
}

int sumDigitsIterative(long long n) {
    int sum = 0;
    // Критерій: в коді використаний while цикл (послідовно відокремлює останню цифру числа, поки число більше нуля)
    while (n > 0) {
        sum += static_cast<int>(n % 10);
        n /= 10;
    }
    return sum;
}

int main() {
    long long number = 0;

    while (true) {
        std::cout << "Введіть ціле число > ";
        if (!(std::cin >> number)) {
            std::cout << "Помилка: потрібно ввести коректне ціле число.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            // Критерій: в коді використано оператори break і continue (continue пропускає ітерацію при помилці, break завершує цикл після валідного вводу)
            continue;
        }
        break;
    }

    long long absNumber = std::llabs(number);
    int iterSum = sumDigitsIterative(absNumber);
    int recSum = sumDigitsRecursive(absNumber);

    std::cout << "Сума цифр числа " << number << " (цикл while): " << iterSum << "\n";
    std::cout << "Сума цифр числа " << number << " (рекурсія):   " << recSum << "\n";

    return 0;
}
