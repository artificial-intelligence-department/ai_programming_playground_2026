#include <iostream>

using namespace std;

int main() {
    unsigned long long board;
    int n;
    cin >> board >> n;

    for (int i = 0; i < n; i++) {
        int r, c;
        cin >> r >> c;
        r--;
        c--;

        unsigned long long mask = 0;
        mask |= 0xFFULL << (r * 8);
        for (int row = 0; row < 8; row++) {
            mask |= 1ULL << (row * 8 + c);
        }

        board ^= mask;
    }

    cout << board << endl;
    return 0;
}
