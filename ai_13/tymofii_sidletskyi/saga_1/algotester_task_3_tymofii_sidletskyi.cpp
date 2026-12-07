#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

int main() {
    int n;
    cin >> n;

    string s;
    cin >> s;

    int k = 0, v = 0;
    int winK = 0, winV = 0;
    int i = 0;
    // Критерій 8 цикл do while - для знаходження рахунку гри
    do {
        if (s[i] == 'K') k++;
        else v++;
        if ((k >= 11 || v >= 11) && abs(k - v) >= 2) {
            if (k > v) winK++;
            else winV++;
            k = 0;
            v = 0;
        }
        i++;
    } while (i < n);

    cout << winK << ":" << winV << '\n';

    if (k != 0 || v != 0) cout << k << ":" << v << '\n';

    return 0;
}