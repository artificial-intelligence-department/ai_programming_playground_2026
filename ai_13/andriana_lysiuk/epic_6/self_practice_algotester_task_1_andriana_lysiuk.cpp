/*
Реплікація
*/

#include <iostream>
using namespace std;

struct MaxHeap {
    int *data;
    int size;
};

void heapInit(MaxHeap &h, int capacity) {
    h.data = new int[capacity + 2];
    h.size = 0;
}

void heapFree(MaxHeap &h) {
    delete[] h.data;
    h.data = NULL;
    h.size = 0;
}

int heapPush(MaxHeap &h, int val) {
    h.size++;
    h.data[h.size] = val;
    int i = h.size;
    int swaps = 0;

    while (i > 1 && h.data[i] > h.data[i / 2]) {
        int tmp = h.data[i];
        h.data[i] = h.data[i / 2];
        h.data[i / 2] = tmp;
        i /= 2;
        swaps++;
    }
    return swaps;
}

int heapPop(MaxHeap &h) {
    h.data[1] = h.data[h.size];
    h.size--;
    int i = 1;
    int swaps = 0;

    while (2 * i <= h.size) {
        int best = 2 * i;
        if (best + 1 <= h.size && h.data[best + 1] > h.data[best]) {
            best++;
        }
        if (h.data[i] >= h.data[best]) break;

        int tmp = h.data[i];
        h.data[i] = h.data[best];
        h.data[best] = tmp;
        i = best;
        swaps++;
    }
    return swaps;
}

int main() {
    int n, p;
    if (!(cin >> n >> p)) return 0;

    MaxHeap h;
    heapInit(h, n + 1);
    heapPush(h, p);

    for (int step = 0; step < n; step++) {
        char op;
        cin >> op;
        int swaps = 0;
        if (op == '+') {
            int a;
            cin >> a;
            swaps = heapPush(h, a);
        } else {
            swaps = heapPop(h);
        }
        cout << swaps << " " << h.data[1] << '\n';
    }

    heapFree(h);
    return 0;
}