#include <iostream>
using namespace std;
struct Store {char name[30]; int* prices; };
int main() {
    int s, p;
    cin >> s >> p;
    if (cin.fail() || s < 1 || s > 100) {
        cout << "Неправильні дані!" << endl;
        return 0;
    }
    if (cin.fail() || p < 1 || p > 100) {
        cout << "Неправильні дані!" << endl;
        return 0;
    }
    int* prices = new int[p];
    Store* stores = new Store[s];
    for (int i = 0; i < s; i++) {
        cin >> stores[i].name;
        for (int j = 0; j < p; j++) {
            cin >> stores[i].prices[j];
        }
    }

    // В циклі додати всі числа з масиву цін паралельно шукаючи максимальне і мінімальне. Потім вкінці відняти від максимального мінімальне
    return 0;
}