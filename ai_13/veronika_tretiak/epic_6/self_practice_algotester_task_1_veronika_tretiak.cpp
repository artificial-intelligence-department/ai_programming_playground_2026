/*
Задача: Гра в боулінг
*/
#include <iostream>
using namespace std;

void quickSort(long long a[], int left, int right) {
    int i = left;
    int j = right;

    long long pivot = a[left + (right - left) / 2];

    while (i <= j) {
        while (a[i] < pivot) {
            i++;
        }

        while (a[j] > pivot) {
            j--;
        }

        if (i <= j) {
            long long temp = a[i];
            a[i] = a[j];
            a[j] = temp;

            i++;
            j--;
        }
    }

    if (left < j) {
        quickSort(a, left, j);
    }

    if (i < right) {
        quickSort(a, i, right);
    }
}

int main() {
    int n;
    cin >> n;

    long long* a = new long long[n];

    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    quickSort(a, 0, n - 1);

    long long count = 0;

    for (int k = 2; k < n; k++) {
        int i = 0;
        int j = k - 1;

        while (i < j) {
            long long sum = a[i] + a[j];

            if (sum < a[k]) {
                i++;
            }
            else if (sum > a[k]) {
                j--;
            }
            else {
                if (a[i] == a[j]) {
                    long long amount = j - i + 1;
                    count += amount * (amount - 1) / 2;
                    break;
                }

                long long leftCount = 1;
                long long rightCount = 1;

                while (i + 1 < j && a[i] == a[i + 1]) {
                    leftCount++;
                    i++;
                }

                while (j - 1 > i && a[j] == a[j - 1]) {
                    rightCount++;
                    j--;
                }

                count += leftCount * rightCount;

                i++;
                j--;
            }
        }
    }

    cout << count << '\n';

    delete[] a;

    return 0;
}

