#include <iostream>
using namespace std;

int main() {
    int count;
    if (!(cin >> count)) return 0;
    int* positions = new int[count];
    for (int i = 0; i < count; ++i) cin >> positions[i];
    int left;
    cin >> left;
    int right = left;
    int raised = 0;
    for (int i = 0; i < count; ++i) {
        const int start = positions[i];
        // Підйом поширюється на новий акумулятор, що перекриває піднятий проміжок.
        if (start <= right && start + 1 >= left) {
            ++raised;
            if (start < left) left = start;
            if (start + 1 > right) right = start + 1;
        }
    }
    cout << raised << '\n';
    delete[] positions;
}
