#include <iostream>
using namespace std;

int main() {
    long long n;
    int m;
    cin >> n >> m;

    long long factorial = 1;
    long long answer = 0;

    long long limit = n;
    if (m == 1) {
        cout << 0 << '\n';
        return 0;
    }
    // Для k >= m факторіал кратний m, тому зменшуємо межу циклу.
    if (limit >= m) {
        limit = m - 1;
    }

    // Цикл for обчислює наступний факторіал і додає його за модулем m.
    for (long long k = 1; k <= limit; ++k) {
        factorial = (factorial * k) % m;
        answer = (answer + factorial) % m;
    }

    cout << answer << '\n';
    return 0;
}
