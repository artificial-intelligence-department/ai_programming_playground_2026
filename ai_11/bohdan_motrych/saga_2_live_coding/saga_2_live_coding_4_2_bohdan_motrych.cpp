#include <iostream>
#include <cmath>
using namespace std;

int main() {
    int n;
    long long p;
    long long x[1002];
    long long value[1002];
    int address[1002];

    cin >> n >> p;
    for (int i = 0; i < n; i++) {
        cin >> x[i];
    }

    for (int i = 0; i < n; i++) {
        long long min = 1000001;
        for (int j = 0; j < n; j++) {
            if (((i == 0) ? abs(p - x[j]) : abs(value[i - 1] - x[j])) < min) {
                (i == 0) ? (min = abs(p - x[j])) : (min = abs(value[i - 1] - x[j]));
                address[i] = j + 1;
                value[i] = min;
            }
        }
        if (min == value[i]) {
            x[address[i] - 1] = -1000001;
        }
    }

    long long sum;
    for (int i = 0; i < n; i++) {
        sum += value[i];
    }

    for (int i = 0; i < n; i++) {
        cout << address[i] << " ";
    }
    cout << endl << sum << endl;

    return 0;
}