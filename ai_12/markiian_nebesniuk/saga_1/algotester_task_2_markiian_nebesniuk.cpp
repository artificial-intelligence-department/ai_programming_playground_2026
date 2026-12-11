// 0051 - Прямокутна країна

#include <iostream>

using namespace std;

// Критерій 6: одновимірні масиви для збереження кількості клітинок та меж кожної області
int cnt[1000001];
int minRow[1000001];
int maxRow[1000001];
int minCol[1000001];
int maxCol[1000001];

int main() {
    int n, m;
    cin >> n >> m;

    int maxId = 0;
    int uniqueCount = 0;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            int c;
            cin >> c;
            if (cnt[c] == 0) {
                minRow[c] = maxRow[c] = i;
                minCol[c] = maxCol[c] = j;
                uniqueCount++;
            } else {
                if (i < minRow[c]) minRow[c] = i;
                if (i > maxRow[c]) maxRow[c] = i;
                if (j < minCol[c]) minCol[c] = j;
                if (j > maxCol[c]) maxCol[c] = j;
            }
            cnt[c]++;
            if (c > maxId) maxId = c;
        }
    }

    int bad = 0;
    int checked = 0;

    for (int c = 1; c <= maxId; c++) {
        // Критерій 11: оператори continue (пропуск неіснуючих областей) і break (вихід, коли всі області перевірено)
        if (cnt[c] == 0) {
            continue;
        }
        long long area = (long long)(maxRow[c] - minRow[c] + 1) * (maxCol[c] - minCol[c] + 1);
        if (cnt[c] != area) {
            bad++;
        }
        checked++;
        if (checked == uniqueCount) {
            break;
        }
    }

    cout << bad << endl;

    return 0;
}