/*
Гори акамуляторів
Кузовніков В'ячеслав
Ші -13
*/

#include <iostream>

using namespace std;

const int MAXN = 100005;
const int MAXE = 200010; // по 2 записи на кожен акумулятор

int x[MAXN];            // ліва координата i-го акумулятора
int head[MAXN];         // індекс верхнього елемента списку для колонки c
int bat_id[MAXE];       // номер акумулятора у вузлі списку
int nxt[MAXE];          // наступний (нижчий) елемент у списку колонки
int edge_cnt = 0;

bool visited[MAXN];     // чи вже піднятий акумулятор
int q[MAXN];            // черга для BFS

// Додаємо акумулятор id на верхівку колонки col
void addToColumn(int col, int id) {
    bat_id[edge_cnt] = id;
    nxt[edge_cnt] = head[col];
    head[col] = edge_cnt++;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    for (int i = 0; i < MAXN; i++) {
        head[i] = -1;
    }

    for (int i = 1; i <= n; i++) {
        cin >> x[i];
        // Акумулятори падають по черзі, тому кожен наступний у колонці вищий за попередні
        addToColumn(x[i], i);
        addToColumn(x[i] + 1, i);
    }

    int p;
    cin >> p;

    int q_head = 0, q_tail = 0;

    // Підняття платформи p штовхає вгору всі акумулятори в колонці p
    while (head[p] != -1) {
        int b = bat_id[head[p]];
        head[p] = nxt[head[p]];
        if (!visited[b]) {
            visited[b] = true;
            q[q_tail++] = b;
        }
    }

    int ans = 0;

    // Кожен піднятий акумулятор u штовхає вгору все, що лежить вище за нього в колонках x[u] та x[u] + 1
    while (q_head < q_tail) {
        int u = q[q_head++];
        ans++;

        int cols[2] = {x[u], x[u] + 1};
        for (int k = 0; k < 2; k++) {
            int c = cols[k];
            while (head[c] != -1 && bat_id[head[c]] >= u) {
                int b = bat_id[head[c]];
                head[c] = nxt[head[c]];
                if (!visited[b]) {
                    visited[b] = true;
                    q[q_tail++] = b;
                }
            }
        }
    }

    cout << ans << "\n";

    return 0;
}