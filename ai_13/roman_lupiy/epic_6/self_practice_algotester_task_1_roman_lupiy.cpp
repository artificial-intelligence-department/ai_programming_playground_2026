#include <iostream>
using namespace std;

int extractMax(int* arr, int& n) {
    arr[1] = arr[n];
    n--;
    int curr = 1;
    int shifts = 0;

    while (curr * 2 <= n) {
        int largest = curr * 2;
        if (largest + 1 <= n && arr[largest + 1] > arr[largest]) {
            largest++;
        }
        if (arr[curr] >= arr[largest]) {
            break;
        }
        int tmp = arr[curr];
        arr[curr] = arr[largest];
        arr[largest] = tmp;
        curr = largest;
        shifts++;
    }
    return shifts;
}

int main() {
    int ops, firstVal;
    if (!(cin >> ops >> firstVal)) return 0;

    int* heap = new int[ops + 2];
    int size = 1;
    heap[1] = firstVal;

    for (int i = 0; i < ops; i++) {
        char cmd;
        cin >> cmd;
        int shifts = 0;

        if (cmd == '+') {
            int val;
            cin >> val;
            size++;
            heap[size] = val;
        } else if (cmd == '-') {
            shifts = extractMax(heap, size);
        }

        cout << shifts << " " << heap[1] << "\n";
    }

    delete[] heap;
    return 0;
}