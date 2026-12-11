// Algotester Lab 5v2 - землетрус у печері
// Пісок (S) падає вниз у межах свого стовпчика, каміння (X) його зупиняє.
#include <iostream>

using namespace std;

const int MAXN = 1000;

char cave[MAXN][MAXN + 2];

// Обробка одного стовпчика: рухаємось знизу вгору і тримаємо
// позицію free - найнижчу клітинку, куди може впасти наступна піщинка.
void dropSand(int n, int col) {
    int free = n - 1;
    for (int r = n - 1; r >= 0; r--) {
        if (cave[r][col] == 'X') {
            free = r - 1;               // каміння: нижче нього пісок не пройде
        } else if (cave[r][col] == 'S') {
            cave[r][col] = 'O';
            cave[free][col] = 'S';
            free--;
        }
    }
}

int main() {

    int n, m;
    cin >> n >> m;
    for (int i = 0; i < n; i++) {
        cin >> cave[i];
    }
    for (int j = 0; j < m; j++) {
        dropSand(n, j);
    }
    for (int i = 0; i < n; i++) {
        cout << cave[i] << "\n";
    }
    return 0;
}