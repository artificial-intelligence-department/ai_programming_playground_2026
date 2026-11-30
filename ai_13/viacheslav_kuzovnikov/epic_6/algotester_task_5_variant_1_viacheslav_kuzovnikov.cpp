/*
Lab 5
Кузовніков В'ячеслав
ШІ-13
Варіант 1
*/

#include <iostream>

using namespace std;

int main() {
    unsigned long long a;
    int n;

    if (!(cin >> a >> n)) return 0;

    for (int i = 0; i < n; i++) {
        int r, c;
        cin >> r >> c;

        // Переводимо в 0-індексацію (0..7)
        r--;
        c--;

        // Маска для всього рядка r та всього стовпця c
        unsigned long long row_mask = 0xFFULL << (r * 8);
        unsigned long long col_mask = 0x0101010101010101ULL << c;

        // Об'єднуємо маски через OR (|) і інвертуємо стан дошки через XOR (^)
        a ^= (row_mask | col_mask);
    }

    cout << a << "\n";

    return 0;
}