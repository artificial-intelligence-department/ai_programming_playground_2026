/*
Алготестер, варіант 3
Нечай Артем
ШІ-12
*/
#include <iostream>

using namespace std;

int peak_x;
int peak_y;

int getDist(int y, int x) {
    int dx = x - peak_x; if (dx < 0) dx = -dx;
    int dy = y - peak_y; if (dy < 0) dy = -dy;
    return dx + dy;
}

int main() {
    int size_x, size_y;
    cin >> size_y >> size_x;

    cin >> peak_y >> peak_x;
    --peak_y; --peak_x;

    int most_distant = 0;
    int check;
    check = getDist(0, 0); if (check > most_distant) most_distant = check;
    check = getDist(0, size_x-1); if (check > most_distant) most_distant = check;
    check = getDist(size_y-1, 0); if (check > most_distant) most_distant = check;
    check = getDist(size_y-1, size_x-1); if (check > most_distant) most_distant = check;

    for (int y = 0; y < size_y; ++y) {
        for (int x = 0; x < size_x; ++x) {
            cout << most_distant - getDist(y, x) << " ";
        }
        cout << endl;
    }

    return 0;
}