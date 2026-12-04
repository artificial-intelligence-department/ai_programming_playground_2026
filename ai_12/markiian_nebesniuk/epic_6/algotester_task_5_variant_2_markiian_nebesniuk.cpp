#include <iostream>

using namespace std;

const int MAX_N = 1000;
char cave[MAX_N][MAX_N];

int main() {

    int n, m;
    cin >> n >> m;

    for (int i = 0; i < n; i++) {
        cin >> cave[i];
    }

    // Обробляємо кожен стовпець окремо знизу вгору
    for (int col = 0; col < m; col++) {
        int writeRow = n - 1;

        for (int row = n - 1; row >= 0; row--) {
            if (cave[row][col] == 'X') {
                // Камінь зупиняє падіння: нове дно одразу над ним
                writeRow = row - 1;
            } else if (cave[row][col] == 'S') {
                // Переміщуємо пісок на найнижчу вільну позицію
                if (row != writeRow) {
                    cave[writeRow][col] = 'S';
                    cave[row][col] = 'O';
                }
                writeRow--;
            }
        }
    }

    cout << endl;

    for (int i = 0; i < n; i++) {
        cout << cave[i] << endl;
    }

    return 0;
}