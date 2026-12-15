#include <iostream>

using namespace std;

int nsd(int a, int b, int &cur, int &max) {
    if (cur > a ||  cur > b) return max;
    if (a%cur == 0 && b%cur == 0) max = cur;
    return (a, b, cur++, max);
}

int main() {
    int n;
    cin >> n;
    int a[n];
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }
    int cur = 1, max = 0;
    int c = 6, b = 12;
    cout << nsd(c, b, cur, max);
}