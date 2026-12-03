/*
    Реплікація 1 частина, Нагірний Назарій, ШІ-13
*/
#include <iostream>

using namespace std;

int heap[100005];
int sz = 0;

int main() {
    int n, p;
    cin >> n >> p;

    sz = 1;
    heap[1] = p;

    for (int i = 0; i < n; i++) {
        char op;
        cin >> op;

        int swaps = 0;

        if (op == '+') {
            int a;
            cin >> a;
            sz++;
            heap[sz] = a;

            int v = sz;
            while (v > 1 && heap[v] > heap[v / 2]) {
                int tmp = heap[v];
                heap[v] = heap[v / 2];
                heap[v / 2] = tmp;
                v /= 2;
                swaps++;
            }
        } else {
            heap[1] = heap[sz];
            sz--;

            int v = 1;
            while (v * 2 <= sz) {
                int best = v * 2;
                if (v * 2 + 1 <= sz && heap[v * 2 + 1] > heap[best]) {
                    best = v * 2 + 1;
                }
                if (heap[v] < heap[best]) {
                    int tmp = heap[v];
                    heap[v] = heap[best];
                    heap[best] = tmp;
                    v = best;
                    swaps++;
                } else {
                    break;
                }
            }
        }

        cout << swaps << " " << heap[1] << "\n";
    }

    return 0;
}