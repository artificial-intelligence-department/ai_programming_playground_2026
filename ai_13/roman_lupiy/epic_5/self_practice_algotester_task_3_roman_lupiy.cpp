// Self Practice Task 3 - «Примітивна довга арифметика»
#include <iostream>
#include <string>

using namespace std;

int main() {
    long long x = 0, n = 0, k = 0;
    cin >> x >> n >> k;

    string digits;                     // цифри відповіді у зворотному порядку
    long long carry = 0;
    long long columns = n + k - 1;     // кількість стовпчиків без урахування переносу

    for (long long p = 0; p < columns || carry > 0; ++p) {
        long long sum = carry;
        if (p < columns) {
            long long from = p - n + 1;    // перший доданок, що має цифру в стовпчику p
            if (from < 0) from = 0;
            long long to = p;              // останній такий доданок
            if (to > k - 1) to = k - 1;
            if (to >= from) sum += x * (to - from + 1);
        }
        digits += char('0' + sum % 10);
        carry = sum / 10;
    }

    // цифри зібрано від одиниць, тому виводимо у зворотному порядку
    for (long long i = (long long)digits.size() - 1; i >= 0; --i)
        cout << digits[i];
    cout << '\n';
    return 0;
}