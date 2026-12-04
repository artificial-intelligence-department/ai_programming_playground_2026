/*
Задача: Марічка вмикає лампи
*/
#include <iostream>
#include <iomanip>
using namespace std;

int main() {
    long long m, n;
    cin >> m >> n;

    long double answer = (long double)(m + 1) / (m - n + 1);

    cout << fixed << setprecision(15) << answer << '\n';

    return 0;
}