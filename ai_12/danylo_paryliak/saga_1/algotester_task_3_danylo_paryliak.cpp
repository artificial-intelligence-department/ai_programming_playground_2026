#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int n;
    // [Критерій 15] Оператори введення та виведення даних: зчитують вхідні значення з потоку.
    cin >> n;

    vector<long long> coords(n);
    for (int i = 0; i < n; i++) {
        cin >> coords[i];
    }

    long long min_coord = *min_element(coords.begin(), coords.end());
    long long max_coord = *max_element(coords.begin(), coords.end());

    cout << (max_coord - min_coord) << '\n';

    return 0;
}