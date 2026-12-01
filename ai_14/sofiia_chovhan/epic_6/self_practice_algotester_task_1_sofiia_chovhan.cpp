/*Self Practice Road and cities
Sofiia Chovhan AI 14*/
#include <iostream>
#include <utility>
using namespace std;

const int MAX = 100005;

int group[MAX];
int head[MAX];
int tail[MAX];
int nextCity[MAX];
int sz[MAX];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    for (int i = 1; i <= n; i++) {
        group[i] = i;
        head[i] = i;
        tail[i] = i;
        nextCity[i] = 0;
        sz[i] = 1;
    }

    int components = n;

    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;

        int x = group[a];
        int y = group[b];

        if (x != y) {
            if (sz[x] < sz[y])
                swap(x, y);

            int p = head[y];

            while (p != 0) {
                group[p] = x;
                p = nextCity[p];
            }

            nextCity[tail[x]] = head[y];
            tail[x] = tail[y];
            sz[x] += sz[y];

            components--;
        }

        cout << components << '\n';
    }

    return 0;
}