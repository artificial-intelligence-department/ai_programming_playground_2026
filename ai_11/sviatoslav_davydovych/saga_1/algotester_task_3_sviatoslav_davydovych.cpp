#include <iostream>

using namespace std;

// 17 - використані вказівники - як посилання на оригінальний та новий масив в реалізації merge_sort 
void merge_sort(int* a, int* tmp, int left, int right) {
    if (left >= right) return;

    int mid = left + (right - left) / 2;
    merge_sort(a, tmp, left, mid);
    merge_sort(a, tmp, mid + 1, right);

    int i = left;
    int j = mid + 1;
    int k = left;

    while (i <= mid && j <= right) {
        if (a[i] <= a[j]) {
            tmp[k++] = a[i++];
        } else {
            tmp[k++] = a[j++];
        }
    }

    while (i <= mid) tmp[k++] = a[i++];
    while (j <= right) tmp[k++] = a[j++];

    for (int p = left; p <= right; ++p) {
        a[p] = tmp[p];
    }
}

int main() {
    int n;
    cin >> n;

    // 1 - цілочисельна змінна - зберігає розмір динамічного масиву
    int total = 2 * n;
    // 6 - одновимірні масиви - для збереження координат та подальшого сортування
    int* x = new int[total];
    int* tmp = new int[total];

    for (int i = 0; i < total; ++i) {
        cin >> x[i];
    }

    merge_sort(x, tmp, 0, total - 1);

    for (int i = 0; i < total; i += 2) {
        cout << x[i] << ' ' << x[i + 1] << '\n';
    }

    delete[] tmp;
    delete[] x;

    return 0;
}