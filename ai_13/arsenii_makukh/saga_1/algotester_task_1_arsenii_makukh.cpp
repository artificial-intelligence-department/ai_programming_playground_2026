// Політ на Марс

#include <iostream>
#include <iomanip>

using namespace std;

int main() {
    const int DIST = 225000000;    // 4. const int: цілочисельна константа - відстань до Марса (км)

    int v;

    if (!(cin >> v) || v < 1 || v > 1000000000) {   // 5, 15. оператор введення + умовний оператор: перевірка обмежень 1 <= v <= 10^9
        return 1;
    }

    float t = float(DIST) / v;  // 2, 14. float: дійсна змінна для часу польоту; математична операція ділення

    cout << fixed << setprecision(6) << t << endl;  // 15. форматоване виведення з 6 знаками після коми

    return 0;
}
