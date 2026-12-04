#include <iostream>
using namespace std;

char g[1000][1001];

int main() {
    int n, m;
    cin >> n >> m;
    for (int i = 0; i < n; i++) cin >> g[i];

    for (int j = 0; j < m; j++) {
        int bottom = n - 1; // найнижча вільна клітинка в поточному сегменті
        for (int i = n - 1; i >= 0; i--) {
            if (g[i][j] == 'X') {
                bottom = i - 1; // новий сегмент починається над каменем
            } else if (g[i][j] == 'S') {
                g[i][j] = 'O';
                g[bottom][j] = 'S';
                bottom--;
            }
        }
    }

    for (int i = 0; i < n; i++) cout << g[i] << "\n";
    return 0;
}