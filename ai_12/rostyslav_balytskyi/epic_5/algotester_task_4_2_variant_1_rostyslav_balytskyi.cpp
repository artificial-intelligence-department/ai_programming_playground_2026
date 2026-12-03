#include <iostream>

using namespace std;

void sortArray(int arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < size; j++) {
            if (arr[j] < arr[minIdx]) {
                minIdx = j;
            }
        }
        int temp = arr[i];
        arr[i] = arr[minIdx];
        arr[minIdx] = temp;
    }
}

// Вивід у форматі задачі
void printSet(int arr[], int size) {
    cout << size << endl;
    for (int i = 0; i < size; i++) {
        cout << arr[i];
        if (i < size - 1) {
            cout << " ";
        }
    }
    cout << endl;
}

int main() {
    int n;
    cin >> n;
    int a[100];
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    int m;
    cin >> m;
    int b[100];
    for (int i = 0; i < m; i++) {
        cin >> b[i];
    }

    // Лише сортуємо масиви (дублікати не видаляємо)
    sortArray(a, n);
    sortArray(b, m);

    // 1. Різниця N - M
    int diffNM[100];
    int sizeDiffNM = 0;
    int i = 0, j = 0;
    while (i < n && j < m) {
        if (a[i] < b[j]) {
            diffNM[sizeDiffNM++] = a[i++];
        } else if (b[j] < a[i]) {
            j++;
        } else {
            i++;
            j++;
        }
    }
    while (i < n) {
        diffNM[sizeDiffNM++] = a[i++];
    }
    printSet(diffNM, sizeDiffNM);

    // 2. Різниця M - N
    int diffMN[100];
    int sizeDiffMN = 0;
    i = 0;
    j = 0;
    while (i < n && j < m) {
        if (b[j] < a[i]) {
            diffMN[sizeDiffMN++] = b[j++];
        } else if (a[i] < b[j]) {
            i++;
        } else {
            i++;
            j++;
        }
    }
    while (j < m) {
        diffMN[sizeDiffMN++] = b[j++];
    }
    printSet(diffMN, sizeDiffMN);

    // 3. Перетин
    int inter[100];
    int sizeInter = 0;
    i = 0;
    j = 0;
    while (i < n && j < m) {
        if (a[i] < b[j]) {
            i++;
        } else if (b[j] < a[i]) {
            j++;
        } else {
            inter[sizeInter++] = a[i];
            i++;
            j++;
        }
    }
    printSet(inter, sizeInter);

    // 4. Об'єднання
    int uni[200];
    int sizeUni = 0;
    i = 0;
    j = 0;
    while (i < n && j < m) {
        if (a[i] < b[j]) {
            uni[sizeUni++] = a[i++];
        } else if (b[j] < a[i]) {
            uni[sizeUni++] = b[j++];
        } else {
            uni[sizeUni++] = a[i];
            i++;
            j++;
        }
    }
    while (i < n) {
        uni[sizeUni++] = a[i++];
    }
    while (j < m) {
        uni[sizeUni++] = b[j++];
    }
    printSet(uni, sizeUni);

    // 5. Симетрична різниця
    int symDiff[200];
    int sizeSymDiff = 0;
    i = 0;
    j = 0;
    while (i < n && j < m) {
        if (a[i] < b[j]) {
            symDiff[sizeSymDiff++] = a[i++];
        } else if (b[j] < a[i]) {
            symDiff[sizeSymDiff++] = b[j++];
        } else {
            i++;
            j++;
        }
    }
    while (i < n) {
        symDiff[sizeSymDiff++] = a[i++];
    }
    while (j < m) {
        symDiff[sizeSymDiff++] = b[j++];
    }
    printSet(symDiff, sizeSymDiff);

    return 0;
}
