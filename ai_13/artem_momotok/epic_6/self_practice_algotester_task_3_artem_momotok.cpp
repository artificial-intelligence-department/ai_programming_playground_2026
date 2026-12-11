/*
Примітивна довга арифметика, Момоток Артем, ШІ-13
*/
#include <iostream>
using namespace std;

int main() {
    int x;
    long long n, k;
    cin >> x >> n >> k;

    long long m = (n < k) ? n : k;      // менше з n і k
    long long len = n + k + 20;
    char* d = new char[len];

    long long carry = 0;
    long long pos = 0;

    // розряди добутку R(n) * R(k) множимо на x з переносом, від молодшого
    for (long long i = 0; i <= n + k - 2; i++) {
        long long c = i + 1;
        if (c > m) c = m;
        long long t = n + k - 1 - i;
        if (c > t) c = t;

        long long v = c * x + carry;
        d[pos++] = (char)(v % 10);
        carry = v / 10;
    }
    while (carry > 0) {
        d[pos++] = (char)(carry % 10);
        carry /= 10;
    }

    char* out = new char[pos + 1];
    for (long long i = 0; i < pos; i++) out[i] = (char)('0' + d[pos - 1 - i]);
    out[pos] = '\0';

    cout << out << '\n';

    delete[] d;
    delete[] out;
    return 0;
}