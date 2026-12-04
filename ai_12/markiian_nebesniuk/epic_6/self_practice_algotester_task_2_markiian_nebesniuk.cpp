// 0756 Яблука
#include <iostream>

using namespace std;

const int MAX_N = 2005;

// Інформація про одну корзину: кількість яблук, ціна в ній і мін. доступна ціна
struct Basket {
    long long apples;
    long long price;
    long long minPrice;
};

Basket baskets[MAX_N];

int main() {
    int n;
    cin >> n;

    for (int i = 0; i < n; i++) {
        cin >> baskets[i].apples;
    }

    long long b;
    cin >> b;

    for (int i = 0; i < n; i++) {
        cin >> baskets[i].price;
        baskets[i].minPrice = baskets[i].price;
    }

    // Початкова відповідь без перформансів
    long long best = 0;
    for (int i = 0; i < n; i++) {
        best += baskets[i].apples * baskets[i].minPrice;
    }

    // Перебираємо кількість перформансів k від 1 до n - 1
    for (int k = 1; k < n; k++) {
        long long total = k * b;
        for (int i = 0; i < n; i++) {
            int pos = (i + k) % n;
            if (baskets[pos].price < baskets[i].minPrice) {
                baskets[i].minPrice = baskets[pos].price;
            }
            total += baskets[i].apples * baskets[i].minPrice;
        }
        if (total < best) {
            best = total;
        }
    }

    cout << best << endl;
    return 0;
}