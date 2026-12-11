/*
Назва: Lab 4 - Task 1-2
Автор: Макух Арсеній
Група: ШІ-13
*/

#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

const int MAX = 100;

int main() {
    int M[MAX * 2];
    int n;

    cout << "Введіть кількість елементів (1-100): ";
    cin >> n;

    if (cin.fail() || n < 1 || n > 100) {
        cout << "Помилка введення!" << endl;
        return 1;
    }

    srand(time(0));

    for (int i = 0; i < n; i++) {
        M[i] = rand() % 21 - 10;
    }

    cout << "Початковий масив: ";
    for (int i = 0; i < n; i++) {
        cout << M[i] << " ";
    }
    cout << endl;

    for (int i = 0; i < n; i++) {
        if (M[i] == 0) {
            for (int j = i; j < n - 1; j++) {
                M[j] = M[j + 1];
            }
            n--;
            break;
        }
    }

    int original[MAX];
    int oldN = n;

    for (int i = 0; i < oldN; i++) {
        original[i] = M[i];
    }

    int k = 0;

    for (int i = 0; i < oldN; i++) {
        M[k] = original[i];
        k++;

        if (original[i] % 2 == 0 && i > 0) {
            M[k] = original[i - 1] + 2;
            k++;
        }
    }

    n = k;

    cout << "Кінцевий масив: ";

    for (int i = 0; i < n; i++) {
        cout << M[i] << " ";
    }
    cout << endl;

    return 0;
}
