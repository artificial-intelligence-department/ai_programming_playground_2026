/*Saga 1 Al Task 7 Сортування
Sofiia Chovhan AI-14 */
#include <iostream>
using namespace std;

//використано рекурсивну функцію, вказівники
void mergeSort(int* a, int left, int right) {
    if (left >= right) {
        return;
    }

    int mid = (left + right) / 2;

    mergeSort(a, left, mid);
    mergeSort(a, mid + 1, right);

    //використано параметри, динамічна памʼять
    int* temp = new int[right - left + 1];

    int i = left;
    int j = mid + 1;
    int k = 0;

    while (i <= mid && j <= right) {
        if (a[i] <= a[j]) {
            temp[k++] = a[i++];
        } else {
            temp[k++] = a[j++];
        }
    }

    while (i <= mid) {
        temp[k++] = a[i++];
    }

    while (j <= right) {
        temp[k++] = a[j++];
    }

    for (int t = 0; t < k; t++) {
        a[left + t] = temp[t];
    }

    delete[] temp;
}

int main() {
    int a[10000];
    int n = 0;

    while (cin >> a[n]) {
        n++;

        if (n == 10000) {
            break;
        }
    }

    mergeSort(a, 0, n - 1);

    for (int i = 0; i < n; i++) {
        cout << a[i] << " ";
    }

    return 0;
}