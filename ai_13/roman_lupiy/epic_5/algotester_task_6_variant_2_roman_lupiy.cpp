
// Lab 6v2 - які фігури атакують клітинку (фігури не блокують одна одну)
#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;
 
int main() {
    string board[8];                       // board[r][c], r - рядок, c - стовпець (0..7)
    for (int i = 0; i < 8; ++i) cin >> board[i];
 
    int q;
    cin >> q;
    const string order = "BKNPQR";         // літери фігур в алфавітному порядку
 
    while (q--) {
        int x, y;
        cin >> x >> y;
        int tr = x - 1, tc = y - 1;        // x - номер рядка, y - номер стовпця
 
        // якщо на клітинці стоїть фігура - виводимо X
        if (board[tr][tc] != 'O') {
            cout << "X\n";
            continue;
        }
 
        bool hitBy[256] = {false};         // чи атакує клітинку хоча б одна фігура цього типу
        for (int r = 0; r < 8; ++r) {
            for (int c = 0; c < 8; ++c) {
                char f = board[r][c];
                if (f == 'O') continue;
                int dr = tr - r, dc = tc - c;      // зсув від фігури до клітинки
                int adr = abs(dr), adc = abs(dc);
                bool rook   = (dr == 0 || dc == 0);
                bool bishop = (adr == adc);
                bool hit = false;
                switch (f) {
                    case 'P': hit = (dr == 1 && adc == 1); break;          // пішак б'є вниз по діагоналі
                    case 'R': hit = rook; break;
                    case 'B': hit = bishop; break;
                    case 'Q': hit = rook || bishop; break;
                    case 'N': hit = (adr == 1 && adc == 2) || (adr == 2 && adc == 1); break;
                    case 'K': hit = (adr <= 1 && adc <= 1); break;
                }
                if (hit) hitBy[(unsigned char)f] = true;
            }
        }
 
        string res;
        for (size_t k = 0; k < order.size(); ++k)       // кожна літера один раз, за абеткою
            if (hitBy[(unsigned char)order[k]])
                res += order[k];
        cout << (res.empty() ? "O" : res) << "\n";
    }
    return 0;
}