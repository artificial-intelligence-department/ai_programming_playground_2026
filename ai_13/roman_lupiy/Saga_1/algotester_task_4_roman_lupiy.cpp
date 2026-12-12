#include <iostream>
using namespace std;

int main() {
    // Критерій 4: цілочисельна константа, верхня межа координат, початкове значення мінімуму
    const int MAX_COORD = 1000000000;

    int n;
    cin >> n;
    int minX = MAX_COORD, maxX = 0;
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        if (x < minX) minX = x;
        if (x > maxX) maxX = x;
    }
    cout << maxX - minX << endl;
    return 0;
}
