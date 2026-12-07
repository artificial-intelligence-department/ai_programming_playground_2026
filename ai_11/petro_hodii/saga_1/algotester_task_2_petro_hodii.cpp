#include <iostream>

using namespace std;

int find_next(int x, int par[]) { //Використовую функцію з параметрами та аргументами для для знаходження root
    int root = x;
    while (par[root] != root) {
        root = par[root];
    }

    int curr = x;
    while (curr != root) {
        int nxt = par[curr];
        par[curr] = root;
        curr = nxt;
    }
    return root;
}

int main() {
    int n, m;
    cin >> n >> m;

    const int Size = 100001;

    int parent[Size + 2];
    int ans[Size + 1];
    int L[Size], R[Size], C[Size];

    for (int i = 1; i <= n + 1; ++i) {
        parent[i] = i;
        if (i <= n) {
            ans[i] = 0;
        }
    }

    for (int i = 0; i < m; ++i) {
        cin >> L[i] >> R[i] >> C[i];
    }

    for (int i = m - 1; i >= 0; --i) {
        int l = L[i];
        int r = R[i];
        int c = C[i];

        if (l > r) {
            continue; //Використовую оператор continue для пропускання виконання блоку коду в умові
        }

        int pos = find_next(l, parent);

        while (true) { //Використовую цикл while для ітеративної обробки масива даних
            if (pos > r) {
                break; //Використовую оператор break для переривання роботи циклу while
            }
            if (ans[pos] == 0) {
                ans[pos] = c;
                int next_free = find_next(pos + 1, parent);
                parent[pos] = next_free;
                pos = next_free;
                continue;
            }
            pos = find_next(pos + 1, parent);
        }
    }

    for (int i = 1; i <= n; ++i) {
        cout << ans[i] << endl;
    }

    return 0;
}