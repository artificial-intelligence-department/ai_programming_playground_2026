
#include <iostream>
using namespace std;

int main() {
    unsigned long long a;
    int n;

    cin >> a >> n;

    while (n--) {
        int r, c;
        cin >> r >> c;

        unsigned long long mask = 0;

        // Усі клітинки вибраного рядка
        mask |= (255ULL << ((r - 1) * 8));

        // Усі клітинки вибраного стовпця
        for (int i = 0; i < 8; i++) {
            mask |= (1ULL << (i * 8 + c - 1));
        }

        // Змінюємо стан кульок
        a ^= mask;
    }

    cout << a << '\n';

    return 0;
}