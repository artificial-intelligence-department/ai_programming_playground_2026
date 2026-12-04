/*
algotester lab 5
variant 1
Лисюк Андріана
ШІ-13
*/

#include <iostream>

using namespace std;

int main() {
    unsigned long long a;
    int n;
    if (!(cin >> a >> n)) return 0;
    for (int i = 0; i < n; i++) {
        int r, c;
        cin >> r >> c;
        r--;
        c--;
        unsigned long long mask = 0;
        for (int j = 0; j < 8; j++) {
            mask |= (1ULL << (r * 8 + j));
            mask |= (1ULL << (j * 8 + c));
        }
        a ^= mask;
    }
    cout << a << endl;
    return 0;
}