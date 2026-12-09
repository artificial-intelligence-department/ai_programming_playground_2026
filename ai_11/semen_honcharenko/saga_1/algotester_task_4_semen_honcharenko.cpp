/*
    Розрахункова робота. Алготестер завдання 1. Скільки заплатити?
    Гончаренко Семен
    ШІ-11
*/
#include <iostream>
#include <cmath>
using namespace std;

int main() {
    int a;
    int b;
    cin >> a >> b;
    if (fabs(a-b) < 2) {
        cout << "-1\n";
        return 0;
    }
    if (a>b) {
        cout << a-1 << "\n";
    }
    else {
        cout << b-1 << "\n";
    }

    return 0;
}