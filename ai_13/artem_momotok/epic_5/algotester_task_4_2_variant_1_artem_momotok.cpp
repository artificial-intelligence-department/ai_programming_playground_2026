/*
    Algotester Lab 4_2v1, Момоток Артем, ШІ-13
*/
#include <iostream>

using namespace std;

// Сортування
void sortArr(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

void printArr(int arr[], int k) {
    cout << k << "\n";
    for (int i = 0; i < k; i++) {
        if (i > 0) cout << " ";
        cout << arr[i];
    }
    cout << "\n";
}

int main() {
    int A[100], B[100];
    int R[200];
    int N, M;

    cin >> N;
    for (int i = 0; i < N; i++) cin >> A[i];
    cin >> M;
    for (int i = 0; i < M; i++) cin >> B[i];

    sortArr(A, N);
    sortArr(B, M);

    int i = 0, j = 0, k = 0;

    // Різниця A \ B
    while (i < N) {
        if (j >= M || A[i] < B[j]) R[k++] = A[i++];
        else if (A[i] == B[j]) { i++; j++; }
        else j++;
    }
    printArr(R, k);

    // Різниця B \ A
    i = j = k = 0;
    while (j < M) {
        if (i >= N || B[j] < A[i]) R[k++] = B[j++];
        else if (A[i] == B[j]) { i++; j++; }
        else i++;
    }
    printArr(R, k);

    // Перетин
    i = j = k = 0;
    while (i < N && j < M) {
        if (A[i] < B[j]) i++;
        else if (A[i] > B[j]) j++;
        else { R[k++] = A[i]; i++; j++; }
    }
    printArr(R, k);

    // Об'єднання
    i = j = k = 0;
    while (i < N && j < M) {
        if (A[i] < B[j]) R[k++] = A[i++];
        else if (A[i] > B[j]) R[k++] = B[j++];
        else { R[k++] = A[i]; i++; j++; }
    }
    while (i < N) R[k++] = A[i++];
    while (j < M) R[k++] = B[j++];
    printArr(R, k);

    // Симетрична різниця
    i = j = k = 0;
    while (i < N && j < M) {
        if (A[i] < B[j]) R[k++] = A[i++];
        else if (A[i] > B[j]) R[k++] = B[j++];
        else { i++; j++; }
    }
    while (i < N) R[k++] = A[i++];
    while (j < M) R[k++] = B[j++];
    printArr(R, k);

    return 0;
}