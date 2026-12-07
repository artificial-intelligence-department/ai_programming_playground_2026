
#include <iostream>
using namespace std;

const int MAX_SIZE = 1000;
const int MAX_ID = 1000000;

// Вимога 16: своя структура даних, щоб зберігати межі і кількість клітинок кожної області разом
struct Region {
    bool used;
    int minRow, maxRow;
    int minCol, maxCol;
    int cells;
};

// Вимога 7: двовимірний масив, бо карта країни – це таблиця n на m
int grid[MAX_SIZE][MAX_SIZE];
Region regions[MAX_ID + 1];

int main() {
    int n, m;
    cin >> n >> m;
    if (n < 1 || n > MAX_SIZE || m < 1 || m > MAX_SIZE) {
        cout << "Некоректні вхідні дані" << endl;
        return 0;
    }
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> grid[i][j];
            if (grid[i][j] < 1 || grid[i][j] > MAX_ID) {
                cout << "Некоректні вхідні дані" << endl;
                return 0;
            }
        }
    }
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            Region *r = &regions[grid[i][j]];
            if (!r->used) {
                r->used = true;
                r->minRow = i;
                r->maxRow = i;
                r->minCol = j;
                r->maxCol = j;
                r->cells = 0;
            }
            if (i < r->minRow) r->minRow = i;
            if (i > r->maxRow) r->maxRow = i;
            if (j < r->minCol) r->minCol = j;
            if (j > r->maxCol) r->maxCol = j;
            r->cells++;
        }
    }
    int answer = 0;
    for (int id = 1; id <= MAX_ID; id++) {
        if (regions[id].used) {
            int height = regions[id].maxRow - regions[id].minRow + 1;
            int width = regions[id].maxCol - regions[id].minCol + 1;
            if (height * width != regions[id].cells) {
                answer++;
            }
        }
    }
    cout << answer << endl;
    return 0;
}