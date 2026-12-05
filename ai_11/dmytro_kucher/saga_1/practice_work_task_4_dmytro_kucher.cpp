/*
Saga 1. Програмний Код №4 Варіант №8
Автор: Кучер Дмитро
Група: ШІ-11
*/

#include <iostream>
using namespace std;

int main () {

    int n;
    cout << "\nВведіть n: ";
    cin >> n;

    double result = 0;

    for (int i = 1; i<=n; i++) {
        result += 1.0/i;
    }

    cout << "Результат: " << result << "\n\n";

    return 0;
}