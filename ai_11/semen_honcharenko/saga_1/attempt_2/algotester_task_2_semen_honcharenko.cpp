/*
    Розрахункова робота. Алготестер завдання 1. Літня школа
    Гончаренко Семен
    ШІ-11
*/
#include <iostream>
using namespace std;

int main() {
    int n;
    int k;

    cin >> n;
    cin >> k;

    if (n > 3*k or n < k) {
        cout << "Impossible\n";
        return 0;
    }

    int remain = n - k;
    for (int i = 0; i < k; ++i) {
        if (i > 0) {
            cout << " ";
        }
        int extra = 2;
        if (remain < 2) {
            extra = remain;
        }
        cout << 1 + extra;
        remain -= extra;
    }
    cout << "\n";
    return 0;
}