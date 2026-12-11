// Algotester Lab 4v3, власне сортування. Сергій Юрченко, ШІ-13.
#include <cstdio>
using namespace std;
bool comesBefore(long long a, long long b) {
    int groupA = a % 3;
    int groupB = b % 3;
    if (groupA != groupB) return groupA < groupB;
    if (groupA == 1) {
        return a > b;
    } else {
        return a < b;
    }
}

// Сортує напіввідкритий відрізок [left, right).
void mergeSort(long long *values, long long *buffer, size_t left,
               size_t right) {
    if (right - left < 2) return;
    size_t middle = left + (right - left) / 2;
    mergeSort(values, buffer, left, middle);
    mergeSort(values, buffer, middle, right);
    // Зливаємо дві вже відсортовані половини.
    size_t i = left, j = middle, k = left;
    while (i < middle && j < right) {
        if (comesBefore(values[j], values[i])) {
            buffer[k++] = values[j++];
        } else {
            buffer[k++] = values[i++];
        }
    }
    while (i < middle) buffer[k++] = values[i++];
    while (j < right) buffer[k++] = values[j++];
    for (k = left; k < right; ++k) values[k] = buffer[k];
}

int main() {
    size_t n;
    if (scanf("%zu", &n) != 1) return 0;
    long long *values = new long long[n];
    long long *buffer = new long long[n];
    for (size_t i = 0; i < n; ++i) scanf("%lld", &values[i]);

    mergeSort(values, buffer, 0, n);
    delete[] buffer;
    // Унікальні числа записуємо в початок того самого масиву.
    size_t uniqueCount = 0;
    for (size_t i = 0; i < n; ++i) {
        if (uniqueCount == 0 || values[i] != values[uniqueCount - 1]) {
            values[uniqueCount++] = values[i];
        }
    }

    printf("%zu\n", uniqueCount);
    for (size_t i = 0; i < uniqueCount; ++i) {
        if (i > 0) putchar(' ');
        printf("%lld", values[i]);
    }
    putchar('\n');
    delete[] values;
}
