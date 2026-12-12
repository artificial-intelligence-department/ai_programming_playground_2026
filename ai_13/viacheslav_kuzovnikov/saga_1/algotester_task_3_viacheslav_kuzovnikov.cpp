/*
Львівський національний музичний університет
Кузовніков В'ячеслав
Ші-13
*/

#include <iostream>
#include <iomanip>

using namespace std;

int main() {

    long long a, b;

    if (!(cin >> a >> b)) {
        return 0;
    }

    double harmonic_sum = 0.0;
    long long total_people = a + b;

    // Цикл for: обчислення суми дробів 1/k для кожної щасливої людини від 1 до a
    for (long long k = 1; k <= a; ++k) {
        harmonic_sum += 1.0 / k;
    }

    double expected_hours = total_people * harmonic_sum;

    cout << fixed << setprecision(6) << expected_hours << endl;

    return 0;
}