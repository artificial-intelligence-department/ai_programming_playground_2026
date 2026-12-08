/*
    Algotester Lab 6v2, Момоток Артем, ШІ-13
*/
#include <iostream>
#include <string>
using namespace std;

const int  PAWN_DR = 1;      
const bool SWAP_XY = false; 

int absv(int a) { return a < 0 ? -a : a; }

bool attacks(char p, int dr, int dc) {
    int ar = absv(dr), ac = absv(dc);
    switch (p) {
        case 'P': return dr == PAWN_DR && ac == 1;
        case 'R': return dr == 0 || dc == 0;
        case 'N': return (ar == 1 && ac == 2) || (ar == 2 && ac == 1);
        case 'B': return ar == ac;
        case 'K': return ar <= 1 && ac <= 1;
        case 'Q': return dr == 0 || dc == 0 || ar == ac;
    }
    return false;
}

int main() {
    string board[8];
    for (int i = 0; i < 8; i++) cin >> board[i];

    int q;
    cin >> q;
    while (q--) {
        int x, y;
        cin >> x >> y;
        if (SWAP_XY) { int t = x; x = y; y = t; }
        x--; y--;

        if (board[x][y] != 'O') {
            cout << "X\n";
            continue;
        }

        string res;
        for (int i = 0; i < 8; i++)
            for (int j = 0; j < 8; j++) {
                char p = board[i][j];
                if (p == 'O') continue;
                if (attacks(p, x - i, y - j)) res += p;
            }

        // сортування (бульбашка)
        for (size_t i = 0; i < res.size(); i++)
            for (size_t j = 0; j + 1 < res.size() - i; j++)
                if (res[j] > res[j + 1]) {
                    char t = res[j];
                    res[j] = res[j + 1];
                    res[j + 1] = t;
                }

        // унікальні літери
        string uniq;
        for (size_t i = 0; i < res.size(); i++)
            if (i == 0 || res[i] != res[i - 1]) uniq += res[i];

        cout << (uniq.empty() ? "O" : uniq) << "\n";
    }
    return 0;
}