#include <iostream>

using namespace std;

int main() {
    int n; cin >> n;
    if (cin.fail() || n < 1 || n > 2000) {
        cin.clear();
        cin.ignore(256, '\n');
        cout << "Помилка: некоректний ввід.\n";
        return 0;
    }
    int b; cin >> b;
    if (cin.fail() || b < 1 || b > 2000000) {
        cin.clear();
        cin.ignore(256, '\n');
        cout << "Помилка: некоректний ввід.\n";
        return 0;
    }

    long long arr[2000];

    for (int i = 0; i < n; ++i) {
        long long v; cin >> v;
        if (cin.fail() || v < 1 || v > 1000000) {
            cin.clear();
            cin.ignore(256, '\n');
            cout << "Помилка: некоректний ввід.\n";
            return 0;
        }
        arr[i] = v;
    }

    int maxPrice = 0;
    int maxPairs = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = i; j < n; ++j) {
            if (i == j) { continue; }
            long long price = arr[i] + arr[j];
            if (price > b) { continue; }
            if (price == maxPrice) { ++maxPairs; }
            else if (price > maxPrice) { maxPrice = price; maxPairs = 1;}
        }
    }

    if (maxPrice == 0) {
        cout << "NO\n";
        return 0;
    }
    cout << maxPrice << '\n' << maxPairs << '\n';
    return 0;
}