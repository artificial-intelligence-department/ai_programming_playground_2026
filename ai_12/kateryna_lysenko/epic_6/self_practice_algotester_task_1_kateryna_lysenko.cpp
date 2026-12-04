/*
Задача: Яблука
Катерина Лисенко
Група ШІ-12
*/
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {

    int n;
    if (!(cin >> n)) return 0;

    vector<long long> a(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    long long b;
    cin >> b;

    vector<long long> c(n);
    for (int i = 0; i < n; i++) {
        cin >> c[i];
    }

    // min_c[i] зберігає мінімальну ціну для i-ї початкової купи яблук
    // після k перформансів
    vector<long long> min_c = c;
    long long ans = -1;

    for (int k = 0; k < n; k++) {
        long long current_cost = k * b;
        for (int i = 0; i < n; i++) {
            if (k > 0) {
                // Після k-го зсуву i-та купа потрапляє в корзину (i + k) % n
                min_c[i] = min(min_c[i], c[(i + k) % n]);
            }
            current_cost += a[i] * min_c[i];
        }

        if (ans == -1 || current_cost < ans) {
            ans = current_cost;
        }
    }

    cout << ans << "\n";

    return 0;
}