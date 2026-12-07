// Кульки , Андрій Шикоряк, ШІ-13
#include <iostream>

using namespace std;

void mergeSort(int* arr, int* tempArr, int left, int right) {
    if (left >= right) return;

    int mid = left + (right - left) / 2;
    mergeSort(arr, tempArr, left, mid);
    mergeSort(arr, tempArr, mid + 1, right);

    int i = left, j = mid + 1, k = left;
    while (i <= mid && j <= right) {
        if (arr[i] <= arr[j]) {
            tempArr[k++] = arr[i++];
        } else {
            tempArr[k++] = arr[j++];
        }
    }
    while (i <= mid) tempArr[k++] = arr[i++];
    while (j <= right) tempArr[k++] = arr[j++];

    for (int idx = left; idx <= right; idx++) {
        arr[idx] = tempArr[idx];
    }
}

int main() {
    const int MAX_N = 1000000;
    int n;
    if (!(cin >> n) || n <= 0 || n > MAX_N) {
        cout << "Помилка: некоректна кількість елементів (має бути від 1 до " << MAX_N << ")." << endl;
        return 1;
    }

    int* c = new int[n];
    for (int i = 0; i < n; i++) {
        if (!(cin >> c[i])) {
            cout << "Помилка: некоректний елемент масиву на позиції " << i + 1 << "." << endl;
            delete[] c;
            return 1;
        }
    }

    if (n == 1) {
        cout << 1 << endl;
        delete[] c;
        return 0;
    }

    int* winners = new int[n];
    int count = 0;
    for (int i = 0; i < n; i++) {
        if (i + 1 < n && c[i] == c[i + 1]) {
            winners[count++] = c[i];
        } else if (i + 2 < n && c[i] == c[i + 2]) {
            winners[count++] = c[i];
        }
    }

    delete[] c;

    if (count == 0) {
        cout << 0 << endl;
        delete[] winners;
        return 0;
    }

    int* tempArr = new int[count];
    mergeSort(winners, tempArr, 0, count - 1);
    delete[] tempArr;

    int uniqueColors = 1;
    for (int i = 1; i < count; i++) {
        if (winners[i] != winners[i - 1]) {
            uniqueColors++;
        }
    }

    cout << uniqueColors << endl;
    delete[] winners;

    return 0;
}
