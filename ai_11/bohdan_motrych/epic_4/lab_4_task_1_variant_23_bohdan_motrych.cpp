#include <iostream>
using namespace std;

int main() {
    int a[100], n, k;

    cout << "Ввведіть розмір масиву n: ";
    cin >> n;

    cout << "Введіть елементи масиву a: ";
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    cout << "Введіть елемент k: ";
    cin >> k;

    cout << "Відображення масиву вліво по кільцю: ";
    for (int i = 0; i < n; i++) {
        cout << a[(k - i % n + n) % n] << " ";
    }
    cout << endl;

    int maxVal = a[0];
    for (int i = 1; i < n; i++) {
        if (a[i] > maxVal) maxVal = a[i];
    }

    int newN = 0;
    for (int i = 0; i < n; i++) {
        if (a[i] != maxVal) {
            a[newN++] = a[i];
        }
    }
    n = newN;

    cout << "Відображення масиву вправо по кільцю: ";
    if (n > 0) {
        for (int i = 0; i < n; i++) {
            cout << a[(k + i) % n] << " ";
        }
    }
    cout << endl;

    return 0;
}