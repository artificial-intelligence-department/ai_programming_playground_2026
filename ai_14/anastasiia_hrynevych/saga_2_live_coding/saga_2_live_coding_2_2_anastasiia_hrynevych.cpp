#include <iostream>

using namespace std;

int main() {
    int n, l;
    while (!(cin >> n >> l) || n < 0 || l < 0 || n > 2000) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Некоректний ввід. Спробуйте ще раз";
    }
    cin.ignore(10000,'\n');
    int t[n];
    for (int i = 0; i < n; i++) {
        while (!(cin >> t[i]) || t[i] < 0 || t[i] > 10000) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Некоректний ввід. Спробуйте ще раз";
        }
    }
    int best_l = 0, best_start = 0, best_sum = 0, current_sum = 0;
    for (int i = 0; i < n; i++) {
        current_sum = 0;
        for (int j = i; j < n; j++) {
            current_sum += t[j];
            if (current_sum > l) break;
            int len = j - i + 1;
            if (len > best_l) {
                best_l = len;
                best_start = i + 1;
                best_sum = current_sum;
            }
        }
    }

    cout<< best_l << ' ' << best_start << '\n';
    cout << best_sum << '\n';
    return 0;
}