/*
Algotester task 6
Перерва Олександр
ШІ-11
*/
#include <iostream>
#include <cmath>

using namespace std;

int main() {
    const int N = 8;
    char board[N][N];
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            if (!(cin >> board[i][j])) {
                return 0;
            }
        }
    }
    int Q;
    if (!(cin >> Q)) {
        return 0;
    }
    char piece[6] = {'B', 'K', 'N', 'P', 'Q', 'R'};
    for (int q = 0; q < Q; ++q) {
        int x, y;
        if (!(cin>>x>>y)) {
            return 0;
        }
        int x2 = x - 1;
        int y2 = y - 1;
        if (x2 < 0 || x2 >= N || y2 < 0 || y2 >= N) {
            cout<<'O'<<'\n';
            continue;
        }
        if (board[x2][y2] != 'O') {
            cout<<'X'<<'\n';
            continue;
        }
        bool found[6] = {false, false, false, false, false, false};
        for (int i = 0; i < N; ++i) {
            for (int j = 0; j < N; ++j) {
                if (i == x2 && j == y2) {
                    continue;
                }
                char p = board[i][j];
                if (p == 'O') {
                    continue;
                }
                int x2_0 = x2 - i;
                int y2_0 = y2 - j;
                int adr = abs(x2_0);
                int adc = abs(y2_0);
                bool check = false;
                if (p == 'P') {
                    check = (x2_0 == 1 && adc == 1);
                } else if (p == 'K') {
                    check = (adr <= 1 && adc <= 1);
                } else if (p == 'N') {
                    check = ((adr == 2 && adc == 1) || (adr == 1 && adc == 2));
                } else if (p == 'R') {
                    check = (x2_0 == 0 || y2_0 == 0);
                } else if (p == 'B') {
                    check = (adr == adc);
                } else if (p == 'Q') {
                    check = (x2_0 == 0 || y2_0 == 0 || adr == adc);
                }
                if (check) {
                    for (int k = 0; k < 6; ++k) {
                        if (piece[k] == p) {
                            found[k] = true;
                            break;
                        }
                    }
                }
            }
        }
        bool is = false;
        for (int k = 0; k < 6; ++k) {
            if (found[k]) {
                cout<<piece[k];
                is = true;
            }
        }
        if (!is) {
            cout<<'O';
        }
        cout<<'\n';
    }
}
