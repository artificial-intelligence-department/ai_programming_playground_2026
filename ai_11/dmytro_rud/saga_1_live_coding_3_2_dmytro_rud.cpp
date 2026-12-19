#include <iostream>

using namespace std;

int gcd(long long a, long long &b) {

    if (b != 0) {
        long long t = a % b;
        a = b;
        b = t;
    }
    if (b != 0) {
        a = gcd(a,b);
    }
    return a;
}

int main() {
    int n;
    long long a[100];
    if (!(cin >> n)) {
        cout << "error" << endl;
    }
    for (int i = 0; i < n; i++) {
        if (!(cin >> a[i])) {
            cout << "error" << endl;
        }
    }
    long long ncd[100] = {0};
    for (int i = 0; i < n;i++) {
        long long g[100];
        for (int j = 0;j < n; j++) {
            g[j] = gcd(a[i],a[j]);
        }
        for (int j = 0; j < n;j++) {
            if (ncd[i] == 0 || ncd[i] > g[j]) {
                ncd[i] == g[j];
            }
        }
    }
    long long min = 0;
    for (int i = 0; i < n; i++) {
        if (i == 0 || ncd[i] < min) {
            min = ncd[i];
        }
    }
    long long sum = 0;
    cout << min << endl;
    for (int i = 0; i < n;i++) {
        cout << a[i] / min << " ";
        sum += a[i] / min;
    }
    cout << "\n";
    cout << sum << "\n";

}