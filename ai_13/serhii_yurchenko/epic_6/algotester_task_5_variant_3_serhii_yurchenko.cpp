#include <cstdlib>
#include <iostream>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int rows, cols, x, y;
    if (!(cin >> rows >> cols >> x >> y)) return 0;
    int down = x - 1;
    if (rows - x > down) down = rows - x;
    int across = y - 1;
    if (cols - y > across) across = cols - y;
    const int peak = down + across;
    for (int row = 1; row <= rows; ++row) {
        for (int col = 1; col <= cols; ++col) {
            if (col > 1) cout << ' ';
            cout << peak - abs(row - x) - abs(col - y);
        }
        cout << '\n';
    }
}
