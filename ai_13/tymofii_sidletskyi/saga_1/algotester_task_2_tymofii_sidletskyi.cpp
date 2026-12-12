#include <iostream>
using namespace::std;

int main () {
    int n;
    int max = 0;
    int min = 1000000000;
    cin >> n;
    int *x = new int[n];
    for (int i = 0; i < n; i++) {
        cin >> x[i];
    }
    for (int i = 0; i < n; i++) {
        // Критерій 5 умовні оператори та розгалуження - для знаходження максимального та мінімального значення
        if (x[i] > max) {
            max = x[i];
        } 
        if (x[i] < min) {
            min = x[i];
        }
    }
    cout << max - min;
    delete[] x;
    return 0;
}