#include <iostream>

using namespace std;

int main() {
    int n;
    cin >> n;

    const long long MOD = 1000000007;
    long long end0 = 1;
    long long end1 = 1;

    // 10 - цикл for - для динамічного підрахунку підрядків
    for (int i = 2; i <= n; ++i) {
        long long next0 = (end0 + end1) % MOD;
        long long next1 = end0;
        end0 = next0;
        end1 = next1;
    }

    cout << (end0 + end1) % MOD;

    return 0;
}