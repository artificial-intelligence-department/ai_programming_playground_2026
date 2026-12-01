/*
Реплікація
Кузовніков В'ячеслав
ШІ-13
*/

#include <iostream>

using namespace std;

int heap[100005];
int sz = 0;

// Додавання нового гена (+ a_i) та просіювання вгору
int addGene(int val) {
    heap[++sz] = val;
    int swaps = 0;
    int curr = sz;

    while (curr > 1 && heap[curr] > heap[curr / 2]) {
        int tmp = heap[curr];
        heap[curr] = heap[curr / 2];
        heap[curr / 2] = tmp;

        curr /= 2;
        swaps++;
    }
    return swaps;
}

// Видалення кореневого гена (-) та просіювання вниз
int removeRoot() {
    heap[1] = heap[sz--];
    int swaps = 0;
    int curr = 1;

    while (2 * curr <= sz) {
        int left = 2 * curr;
        int right = 2 * curr + 1;
        int largest = curr;

        if (heap[left] > heap[largest]) {
            largest = left;
        }
        if (right <= sz && heap[right] > heap[largest]) {
            largest = right;
        }

        if (largest == curr) {
            break;
        }

        int tmp = heap[curr];
        heap[curr] = heap[largest];
        heap[largest] = tmp;

        curr = largest;
        swaps++;
    }
    return swaps;
}

int main() {
    // Прискорення вводу/виводу для великої кількості запитів (до 10^5)
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, p;
    if (!(cin >> n >> p)) return 0;

    // Початковий кореневий ген
    heap[++sz] = p;

    for (int i = 0; i < n; i++) {
        char op;
        cin >> op;

        if (op == '+') {
            int a;
            cin >> a;
            int swaps = addGene(a);
            cout << swaps << " " << heap[1] << "\n";
        } else if (op == '-') {
            int swaps = removeRoot();
            cout << swaps << " " << heap[1] << "\n";
        }
    }

    return 0;
}