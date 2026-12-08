#include <iostream>

using namespace std;

struct AppleGroup {
    long long count;
    long long best_price;
};

int main() {
    int n; cin >> n;

    AppleGroup appleGroups[2000];

    for (int i = 0; i < n; ++i) {
        long long v; cin >> v;
        appleGroups[i].count = v;
    }

    long long b; cin >> b;

    long long basket_prices[2000];
    for (int i = 0; i < n; ++i) {
        long long v; cin >> v;
        basket_prices[i] = v;
        appleGroups[i].best_price = v;
    }

    long long best_s = -1;
    // k - кількість шоу
    for (int k = 0; k < n; ++k) {
        for (int i = 0; i < n; ++i) {
            int ik = (i + k) % n;
            if (basket_prices[ik] < appleGroups[i].best_price)
                appleGroups[i].best_price = basket_prices[ik];
        }

        long long s = k * b;
        for (int i = 0; i < n; ++i)
            s += appleGroups[i].count * appleGroups[i].best_price;

        if (k == 0 || s < best_s) best_s = s;
    }

    cout << best_s;

    return 0;
}