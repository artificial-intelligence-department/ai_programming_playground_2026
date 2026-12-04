#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

const int N = 100;  


void print(int a[], int n) {
    for (int i = 0; i < n; i++)
        cout << a[i] << " ";
    cout << endl;
}

int main() {
    srand(time(0));

    int a[N];
    int n;

    cout << "Введіть довжину масиву (від 10 до " << N - 3 << "): ";
    cin >> n;

    
    for (int i = 0; i < n; i++)
        a[i] = rand() % 41 - 20;

    cout << "Початковий масив:" << endl;
    print(a, n);

    for (int i = 0; i < n / 2; i++) {
        int temp = a[i];
        a[i] = a[n - 1 - i];
        a[n - 1 - i] = temp;
    }

    if (n % 2 == 1) {
        int mid = n / 2;
        for (int i = mid; i < n - 1; i++)
            a[i] = a[i + 1];     
        n--;
    }

    for (int i = n - 1; i >= 0; i--)
        a[i + 3] = a[i];
    n += 3;

    for (int i = 0; i < 3; i++)
        a[i] = a[i + 10] - 2;

    cout << "Кінцевий масив:" << endl;
    print(a, n);

    return 0;
}