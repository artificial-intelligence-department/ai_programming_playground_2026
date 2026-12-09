/*
Назва: Завдання 7, Algotester 3 - Зрада
Автор: Бичковський Володимир
Група: ШІ-11
*/

#include <iostream>

using namespace std;

// Своя структура даних для збереження меж проміжку ведучого
struct Interval {
    long long left;
    long long right;
};

// Функція з параметрами для пошуку найбільшого спільного дільника
long long gcd(long long a, long long b) {
    while (b != 0) {
        long long temp = a % b;
        a = b;
        b = temp;
    }
    return a;
}

int main() {
    Interval zenik, marichka;
    cin >> zenik.left >> zenik.right >> marichka.left >> marichka.right;

    int n;
    cin >> n;

    long long totalPairs = (zenik.right - zenik.left + 1) * (marichka.right - marichka.left + 1);

    for (int i = 0; i < n; i++) {
        long long target;
        cin >> target;

        long long winPairs = 0;

        // Перебір дільників числа для пошуку виграшних комбінацій
        for (long long k = 1; k * k <= target; k++) {
            if (target % k == 0) {
                long long m = target / k;

                if (zenik.left <= k && k <= zenik.right && marichka.left <= m && m <= marichka.right) {
                    winPairs++;
                }

                if (k != m && zenik.left <= m && m <= zenik.right && marichka.left <= k && k <= marichka.right) {
                    winPairs++;
                }
            }
        }

        long long divisor = gcd(winPairs, totalPairs);
        cout << (winPairs / divisor) << "/" << (totalPairs / divisor) << "\n";
    }

    return 0;
}