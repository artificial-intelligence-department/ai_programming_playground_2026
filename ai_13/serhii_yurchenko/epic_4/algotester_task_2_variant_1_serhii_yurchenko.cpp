#include <climits>
#include <iostream>

using namespace std;

int main() {
    int count;
    if (!(cin >> count) || count < 1) return 0;

    int minimum = INT_MAX;
    int secondMinimum = minimum;
    int maximum = INT_MIN;
    int secondMaximum = maximum;

    for (int i = 0; i < count; ++i) {
        int value;
        if (!(cin >> value)) return 1;
        if (value <= minimum) {
            secondMinimum = minimum;
            minimum = value;
        } else if (value < secondMinimum) {
            secondMinimum = value;
        }
        if (value >= maximum) {
            secondMaximum = maximum;
            maximum = value;
        } else if (value > secondMaximum) {
            secondMaximum = value;
        }
    }

    if (count <= 2) {
        cout << 0 << '\n';
    } else {
        const auto withoutMaximum = static_cast<long long>(secondMaximum) - minimum;
        const auto withoutMinimum = static_cast<long long>(maximum) - secondMinimum;
        cout << (withoutMaximum < withoutMinimum ? withoutMaximum : withoutMinimum) << '\n';
    }
}
