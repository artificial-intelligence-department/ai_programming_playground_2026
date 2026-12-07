/*
 * Епік 6 - Self Practice (Algotester: Без шісток)
 * Підрахунок кількості чисел на відрізку [a, b], які не містять цифри 6
 * (зведення до 9-кової системи числення з використанням структур, без STL).
 *
 * Автор: Туревич Олександр
 * Група: ШІ-12
 */

#include <iostream>

using namespace std;

struct TicketRange {
    long long left;
    long long right;
};

struct NumberDigits {
    int digits[25];
    int len;
};

NumberDigits splitToDigits(long long n) {
    NumberDigits num;
    num.len = 0;

    if (n == 0) {
        num.digits[0] = 0;
        num.len = 1;
        return num;
    }

    while (n > 0) {
        num.digits[num.len] = (int)(n % 10);
        n = n / 10;
        num.len++;
    }

    return num;
}

// Повертає кількість чисел на відрізку [0, n], у яких немає цифри 6
long long countWithoutSix(long long n) {
    NumberDigits num = splitToDigits(n);

    // Першу шістку зліва замінюємо на 5, а всі цифри правіше на 9
    for (int i = num.len - 1; i >= 0; i--) {
        if (num.digits[i] == 6) {
            num.digits[i] = 5;
            for (int j = i - 1; j >= 0; j--) {
                num.digits[j] = 9;
            }
            break;
        }
    }

    // Переводимо число з 9-кової системи в 10-кову
    long long res = 0;
    for (int i = num.len - 1; i >= 0; i--) {
        int d = num.digits[i];
        if (d > 6) {
            d = d - 1;
        }
        res = res * 9 + d;
    }

    return res + 1;
}

long long countValidTickets(const TicketRange& range) {
    return countWithoutSix(range.right) - countWithoutSix(range.left - 1);
}

int main() {
    TicketRange range;
    cin >> range.left >> range.right;

    cout << countValidTickets(range) << endl;

    return 0;
}
