#include <iostream>
using namespace std;

// Вимога 12: в коді використано рекурсивну функцію 
int sumDigits(int n) {
    if (n == 0) {
        return 0;
    }
    return n % 10 + sumDigits(n / 10);
}
// Вимога 11: в коді використано оператори break і continue
bool isLucky(int n) {
    // Вимога 8: в коді використаний do while цикл
    do {
        int digit = n % 10;
        if (digit != 4 && digit != 7) {
            break;
        }
        n /= 10;
    } while (n > 0);
    return n == 0;
}
int main() {
    int n;
    cin >> n;

    int answer = 0;

    for (int i = 1; i <= n; i++) {
        int sum = sumDigits(i);
        if (!isLucky(sum)) {
            continue;
        }
        answer++;
    }
    cout << answer;
    return 0;
}