#include <iostream>
using namespace std;

// рекурсія: нулі в кінці n! дає кількість множників 5
long long countFives(long long n) {
    if (n < 5) {
        return 0;
    }
    long long rest = countFives(n / 5);
    long long result = n / 5 + rest;
    return result;
}

int main() {
    long long n = 0;
    cin >> n;
    long long zeros = countFives(n);
    cout << zeros << endl;
    return 0;
}
