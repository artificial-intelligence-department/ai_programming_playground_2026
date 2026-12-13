#include <iostream>

using namespace std;

// 13. Використано параметри функції (current_n, m, k)
// 12.  коді використано рекурсивну функцію щоб порахувати кількість застосувань магії
long long magic(long long current_n, long long m, long long k) {
    if (current_n >= m) {
        return 0;
    }
    return 1 + magic(current_n * k, m, k);
}

int main() {
    long long n, m, k;
    cin >> n >> m >> k;

    if (n >= m) {
        cout << 0 << "\n";
    } else if (k <= 1 || n <= 0) {
        cout << -1 << "\n";
    } else {
        cout << magic(n, m, k) << "\n";
    }

    return 0;
}