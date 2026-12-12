#include <iostream>
using namespace std;

struct Item {
    int node;
    long long d;
};

const int N = 100005;
const int M = 200005;
const long long INF = 1000000000000000000LL;

int head[N];
int nxt[M];
int to[M];
int len[M];
long long dist[N];
Item heap[M + 5];
int heapSize = 0;

void push(Item it) {
    int i = heapSize;
    heapSize++;
    heap[i] = it;
    while (i > 0) {
        int p = (i - 1) / 2;
        if (heap[p].d <= heap[i].d) {
            break;
        }
        Item t = heap[p];
        heap[p] = heap[i];
        heap[i] = t;
        i = p;
    }
}

Item pop() {
    Item top = heap[0];
    heapSize--;
    heap[0] = heap[heapSize];
    int i = 0;
    while (true) {
        int l = 2 * i + 1;
        int r = l + 1;
        int s = i;
        if (l < heapSize && heap[l].d < heap[s].d) {
            s = l;
        }
        if (r < heapSize && heap[r].d < heap[s].d) {
            s = r;
        }
        if (s == i) {
            break;
        }
        Item t = heap[s];
        heap[s] = heap[i];
        heap[i] = t;
        i = s;
    }
    return top;
}

int main() {
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        head[i] = -1;
        dist[i] = INF;
    }
    int cnt = 0;
    for (int i = 0; i < m; i++) {
        int a, b, c;
        cin >> a >> b >> c;
        to[cnt] = b;
        len[cnt] = c;
        nxt[cnt] = head[a];
        head[a] = cnt;
        cnt++;
        to[cnt] = a;
        len[cnt] = c;
        nxt[cnt] = head[b];
        head[b] = cnt;
        cnt++;
    }
    dist[1] = 0;
    Item start;
    start.node = 1;
    start.d = 0;
    push(start);
    while (heapSize > 0) {
        Item cur = pop();
        if (cur.d > dist[cur.node]) {
            continue;
        }
        for (int e = head[cur.node]; e != -1; e = nxt[e]) {
            long long nd = cur.d + len[e];
            if (nd < dist[to[e]]) {
                dist[to[e]] = nd;
                Item it;
                it.node = to[e];
                it.d = nd;
                push(it);
            }
        }
    }
    long long sum = 0;
    for (int i = 1; i <= n; i++) {
        sum += dist[i];
    }
    cout << sum << endl;
    return 0;
}
