#include <iostream>

using namespace std;

struct Shop {
    char name[21];
    long long value;
};

int main() {
    int n; cin >> n;
    
    if (cin.fail() || n < 1 || n > 100) {
        cin.clear();
        cin.ignore(256, '\n');
        cout << "Помилка: некоректний ввід.\n";
        return 0;
    }

    int p; cin >> p;
    if (cin.fail() || p < 1 || p > 100) {
        cin.clear();
        cin.ignore(256, '\n');
        cout << "Помилка: некоректний ввід.\n";
        return 0;
    }

    Shop arr[100];

    char name[21];
    for (int i = 0; i < n; ++i) {
        cin >> name;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(256, '\n');
            cout << "Помилка: некоректний ввід.\n";
            return 0;
        }
        long long s = 0;
        for (int j = 0; j < p; ++j) {
            long long k; cin >> k;
            if (cin.fail() || k < 1 || k > 1000000) {
                cin.clear();
                cin.ignore(256, '\n');
                cout << "Помилка: некоректний ввід.\n";
                return 0;
            }
            s += k;
        }
        int j = 0;
        for (j = 0; j < 20; ++j) {
            if (name[j] == '\0') { break; }
            arr[i].name[j] = name[j];
        }
        arr[i].name[j] = '\0';
        arr[i].value = s;
    }

    for (int i = 0; i < n-1; ++i) {
        for (int j = 0; j < n-1; ++j) {
            if (arr[j].value <= arr[j+1].value) {
                break;
            } else {
                Shop t = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = t;
            }
        }
    }

    for (int i = 0; i < n; ++i) {
        cout << arr[i].name << ' ' << arr[i].value << '\n';
    }
    cout << arr[n-1].value - arr[0].value << '\n';

    return 0;
}