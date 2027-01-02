#include <iostream>
using namespace std;

int main() {
    int m, f;
    cout << "Input 2 numbers: ";
    while (!(cin >> m >> f)) {
        cout << "Invalid input! Try again: ";
        cin.clear();
        cin.ignore(10000, '\n');
    }
    while (m > 15 || m < 0 || f > 15 || f < 0) {
        cout << "Input 2 numbers (0-15): ";
    }

    int arr[4];
    int arr2[4];
    for (int i = 0; i < 4; ++i) {
        arr[i] = m % 2;
        arr2[i] = f % 2;
        m /= 2;
        f /= 2;
    }

    for (int i = 3; i >= 0; --i) {
        cout << arr[i];
    }
    cout << endl;

    int count = 0;
    bool q = true;
    for (int i = 3; i >= 0; --i) {
        if (arr[i] & arr2[i]) ++count;
        if (arr2[i] == 1 && !(arr[i] & arr2[i])) {
            q = false;
            break;
        }
    }
    cout << count << endl;

    if (q) cout << "YES" << endl;
    else cout << "NO" << endl;
    for (int i = 3; i >= 0; --i) {
        if (arr2[i] == 1 && !(arr[i] & arr2[i])) cout << 1;
        else cout << 0;
    }
    return 0;
}
