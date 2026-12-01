#include <iostream>

using namespace std;

int main() {
    unsigned long long a;
    int n;

    cin >> a >> n;

    while (n--) {
        int R, C;
        cin >> R >> C;

        int r = R - 1;
        int c = C - 1;

        for (int k = 0; k < 8; k++) {
            int row_bit = r * 8 + k;
            a ^= (1ULL << row_bit);

            if (k != r) {
                int col_bit = k * 8 + c;
                a ^= (1ULL << col_bit);
            }
        }
    }

    cout << a << '\n';

    return 0;
}