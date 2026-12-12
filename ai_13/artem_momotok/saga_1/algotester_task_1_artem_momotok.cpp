// Дракон і кросворд
#include <iostream>
using namespace std;

// Вимога: цілочисельна константа. Задає максимальну кількість рядків і стовпців кросворда згідно з обмеженням n, m ≤ 100.
const int MAX = 100;

int main() {
    int n, m;
    cin >> n >> m;

    // Вимога: двовимірний масив. Зберігає таблицю букв кросворда та дозволяє звертатися до клітинок за номером рядка і стовпця.
    char grid[MAX][MAX];
    int rowCount[MAX][26] = {};
    int colCount[MAX][26] = {};

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> grid[i][j];
            rowCount[i][grid[i][j] - 'a']++;
            colCount[j][grid[i][j] - 'a']++;
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            int letter = grid[i][j] - 'a';
            if (rowCount[i][letter] == 1 && colCount[j][letter] == 1) {
                cout << grid[i][j];
            }
        }
    }
    cout << endl;
    return 0;
}