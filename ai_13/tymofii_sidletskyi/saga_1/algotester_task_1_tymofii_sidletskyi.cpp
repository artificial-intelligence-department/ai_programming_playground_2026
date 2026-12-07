#include <iostream>
using namespace::std;

int main () {
    long long n,k, count = 0;
    long long count1 = 0;
    // Критерій 15 оператори введення та виведення даних - для запиту даних
    cin >> n >> k;
    long long *a = new long long[n];
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }
    for (int i = 0; i < n; i++) {
        if (a[i] >= k) {
            count++;
        }
        if (a[i] < k) {
            if (count > count1) {
                count1 = count;
            }
            count = 0;
        }
    }
    if (count > count1) count1 = count;
    cout << count1;
    delete[] a;
    return 0;
}