#include <iostream>

using namespace std;

// 16. В коді використано свою структуру даних для збереження номера компанії та довжини її офісу
struct Office {
    int id;
    int length;
};

void mergeSort(Office build[], Office temp[], int left, int right) {
    if (left >= right) return;

    int mid = left + (right - left) / 2;
    // 12. В коді використано рекурсивну функцію для реалізації merge sort
    mergeSort(build, temp, left, mid);
    mergeSort(build, temp, mid + 1, right);

    int i = left;
    int j = mid + 1;
    int k = left;

    while (i <= mid && j <= right) {
        if (build[i].length <= build[j].length) {
            temp[k++] = build[i++];
        } else {
            temp[k++] = build[j++];
        }
    }

    while (i <= mid) {
        temp[k++] = build[i++];
    }

    while (j <= right) {
        temp[k++] = build[j++];
    }

    for (int idx = left; idx <= right; idx++) {
        build[idx] = temp[idx];
    }
}

int main() {
    // 4. В коді використана цілочисельна константа для задання максимального розміру масиву
    const int MAX_L = 100005;

    // 6. В коді використано одновимірний масив структур для зберігання даних компанії
    Office build[MAX_L];
    Office temp[MAX_L];

    int n;
    cin >> n;
    for (int i = 0; i < n; i++) {
        cin >> build[i].length;
        build[i].id = i + 1;
    }

    mergeSort(build, temp, 0, n - 1);

    for (int i = 0; i < n; i++) {
        cout << build[i].id << " ";
    }

    return 0;

}