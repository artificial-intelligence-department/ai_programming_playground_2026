#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

const int N = 100;

void printArray(int a[], int n) {
    for (int i = 0; i < n; i++) {
        cout << a[i] << " ";
    }
    cout << endl;
}

int main() {
    srand(time(nullptr));

    int a[N];
    int n;

    do {
        cout << "Введіть розмір масиву (1.." << N / 2 << "): ";
        cin >> n;
    } while (n < 1 || n > N / 2);

    // 1) масив випадковими числами 
    for (int i = 0; i < n; i++) {
        a[i] = rand() % 201 - 100;
    }

    // 2) Друкування
    cout << "Початковий масив:" << endl;
    printArray(a, n);

    // 3) Видаляємо елементи, індекси яких кратні 3
    int k = 0;
    for (int i = 0; i < n; i++) {
        if (i % 3 != 0) {
            a[k++] = a[i];
        }
    }
    n = k;

    // 4) Після кожного від'ємного елемента вставляємо |M[i-1] + 1|
    for (int i = 0; i < n; i++) {
        if (a[i] < 0 && i > 0) {
            int value = abs(a[i - 1] + 1);
            for (int j = n; j > i + 1; j--) {
                a[j] = a[j - 1];
            }
            a[i + 1] = value;
            n++;
            i++; // пропускаємо щойно вставлений елемент
        }
    }

    // 5) результат
    cout << "Отриманий масив:" << endl;
    printArray(a, n);

    return 0;
}