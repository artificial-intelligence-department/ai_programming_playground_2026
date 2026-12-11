#include <iostream>

using namespace std;

int a[1005];
int g[3][1005];
int cnt[3];

void insertionSort(int arr[], int size, bool spadania) {
    for (int i = 1; i < size; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && (spadania ? arr[j] < key : arr[j] > key)) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

int removeDuplicates(int arr[], int size) {
    if (size == 0) return 0;
    int m = 1;
    for (int i = 1; i < size; i++) {
        if (arr[i] != arr[m - 1]) arr[m++] = arr[i];
    }
    return m;
}

int main() {
    int N;
    cin >> N;

    for (int i = 1; i <= N; i++) cin >> a[i];

    for (int i = 1; i <= N; i++) {
        int r = a[i] % 3;
        g[r][cnt[r]++] = a[i];
    }

    insertionSort(g[0], cnt[0], false);
    insertionSort(g[1], cnt[1], true);
    insertionSort(g[2], cnt[2], false);

    for (int k = 0; k < 3; k++) cnt[k] = removeDuplicates(g[k], cnt[k]);

    cout << cnt[0] + cnt[1] + cnt[2] << "\n";
    for (int k = 0; k < 3; k++)
        for (int i = 0; i < cnt[k]; i++)
            cout << g[k][i] << " ";
    cout << "\n";

    return 0;
}