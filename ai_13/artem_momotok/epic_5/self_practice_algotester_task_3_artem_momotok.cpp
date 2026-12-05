/*
Фібонета, Момоток Артем, ШІ-13
*/
#include <iostream>
using namespace std;

int main() {

    long long n, a0, a1;
    cin >> n >> a0 >> a1;

    if (n == 0) {
        if (a0 > 0) cout << "+";
        else if (a0 < 0) cout << "-";
        else cout << "0";
        return 0;
    }

    if (n == 1) {
        if (a1 > 0) cout << "+";
        else if (a1 < 0) cout << "-";
        else cout << "0";
        return 0;
    }

    if (n > 47) n = 47;

    long long prev2 = a0;
    long long prev1 = a1;
    long long cur = 0;

    for (int i = 2; i <= n; i++) {
        cur = prev1 + prev2;
        prev2 = prev1;
        prev1 = cur;
    }

    if (cur > 0) cout << "+";
    else if (cur < 0) cout << "-";
    else cout << "0";
    return 0;
}