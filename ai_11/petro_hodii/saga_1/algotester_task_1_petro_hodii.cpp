#include <iostream>
#include <string>

using namespace std;

int main() {
    int n, m;//Використовую цілочисельну змінну для збереження розміру матриці
    cin >> n >> m;

    const int MAXN = 1001;//Використовую цілочисельну константу для задання максимального розміру масива

    char matrix[MAXN][MAXN];//Використовую двовимірний масив для збереження матриці символів
    int row[MAXN][26] = {};
    int col[MAXN][26] = {};
    string ans = "";

    for (int i = 0; i < n; ++i) {
        char* p_row_ch = matrix[i];//Використовую вказівник для проходу по масиву
        for (int j = 0; j < m; ++j) {
            cin >> *(p_row_ch + j);
        }
    }

    for (int i = 0; i < n; ++i) {
        char* p_row_ch = matrix[i];
        int* p_row_cnt = row[i];
        for (int j = 0; j < m; ++j) {
            char ch = *(p_row_ch + j);
            int c = ch - 'a';
            p_row_cnt[c]++;
            col[j][c]++;
        }
    }

    for (int i = 0; i < n; ++i) {
        char* p_row_ch = matrix[i];
        int* p_row_cnt = row[i];
        for (int j = 0; j < m; ++j) {
            char ch = *(p_row_ch + j);
            int c = ch - 'a';
            if (p_row_cnt[c] == 1 && col[j][c] == 1) {
                ans += ch;
            }
        }
    }

    cout << ans << endl;
    return 0;
}