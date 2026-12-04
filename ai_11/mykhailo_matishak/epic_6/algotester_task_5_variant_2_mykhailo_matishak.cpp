/*Algotester Lab 5, варіант 2. Задача: пісок у печері після землетрусу
Автор: Матішак Михайло
Група: ШІ-11*/
#include <iostream>
using namespace std;

char cave[1000][1001];

int main() {
    int n, m;
    cin >> n >> m;

    for (int i = 0; i < n; i++) {
        cin >> cave[i];
    }

    for (int j = 0; j < m; j++) {
        int pos = n - 1;

        for (int i = n - 1; i >= 0; i--) {
            if (cave[i][j] == 'X') {
                pos = i - 1;
            } else if (cave[i][j] == 'S') {
                cave[i][j] = 'O';
                cave[pos][j] = 'S';
                pos--;
            }
        }
    }

    for (int i = 0; i < n; i++) {
        cout << cave[i] << "\n";
    }

    return 0;
}
