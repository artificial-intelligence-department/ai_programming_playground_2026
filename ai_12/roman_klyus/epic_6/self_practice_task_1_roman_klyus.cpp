#include <iostream>
using namespace std;

struct Basket {
    long long apples;
    long long price;
    long long cheapest;
};

int main() {
    int n;
    cin >> n;
    Basket *baskets = new Basket[n];
    for (int i {0}; i < n; i++) cin >> baskets[i].apples;

    long long b;
    cin >> b;
    for (int i {0}; i < n; i++) {
        cin >> baskets[i].price;
        baskets[i].cheapest = baskets[i].price;
    }

    long long best_total = -1;
    for (int shifts {0}; shifts < n; shifts++) {
        long long total = shifts * b;
        for (int i {0}; i < n; i++) {
            long long price = baskets[(i + shifts) % n].price;
            if (price < baskets[i].cheapest) baskets[i].cheapest = price;
            total += baskets[i].apples * baskets[i].cheapest;
        }
        if (best_total == -1 || total < best_total) best_total = total;
    }

    cout << best_total << endl;
    delete[] baskets;
}