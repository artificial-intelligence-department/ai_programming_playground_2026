/*Algotester Lab 5 V 3
Sofiia Chovhan*/


#include <iostream>
#include <cmath>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M, x, y;
    cin >> N >> M;
    cin >> x >> y;

    int maxX, maxY;

    if (x - 1 > N - x)
        maxX = x - 1;
    else
        maxX = N - x;

    if (y - 1 > M - y)
        maxY = y - 1;
    else
        maxY = M - y;

    int peak = maxX + maxY;

    for (int i = 1; i <= N; i++) {
        for (int j = 1; j <= M; j++) {
            int height = peak - abs(i - x) - abs(j - y);

            cout << height;

            if (j < M)
                cout << " ";
        }

        cout << '\n';
    }

    return 0;
}