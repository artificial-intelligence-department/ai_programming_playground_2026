#include <iostream>
using namespace std;

int main() {
    // Вимога 4: в коді використана як мінімум одна цілочисельна константа
    const int MAX = 100;

    int n;
    cin >> n;
    int a[MAX];

    // Вимога 17: в коді використано вказівники
    int *p = a;
    for (int i = 0; i < n; i++) {
        cin >> *(p + i);
    }

    int total = 0;
    for (int i = 0; i < n; i++) {
        total += *(p + i);
    }

    int left = 0;
    bool found = false;
    for (int i = 0; i < n - 1; i++) {
        left += *(p + i);
        if (left == total - left) {
            found = true;
            break;
        }
    }

    if (found) {
        cout << "TAK";
    } else {
        cout << "NI";
    }
    return 0;
}