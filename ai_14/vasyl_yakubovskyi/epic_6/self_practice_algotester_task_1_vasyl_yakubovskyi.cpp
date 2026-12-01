#include <iostream>

using namespace std;

struct Basket {
    long long apples;
    long long price;
    long long minprice;
};

int main() {
    int n = 0;
    if (!(cin >> n)) return 0;

    Basket *baskets = new Basket[n];
    for (int i = 0; i < n; i++) {
        cin >> baskets[i].apples;
    }

    long long b = 0;
    if (!(cin >> b)) {
        delete[] baskets;
        return 0;
    }

    for (int i = 0; i < n; i++) {
        cin >> baskets[i].price;
        baskets[i].minprice = baskets[i].price;
    }

    long long min_total_cost = -1; 

    // Перебираємо кількість перформансів k від 0 до n - 1
    for (int k = 0; k < n; k++) {
        long long current_cost = k * b; // вартість самих k перформансів

        for (int i = 0; i < n; i++) {
           //перевіряємо вартість у новій позиції
            if (k > 0) {
                int target_idx = (i + k) % n;
                if (baskets[target_idx].price < baskets[i].minprice) {
                    baskets[i].minprice = baskets[target_idx].price;
                }
            }
            // Додаємо вартість покупки i-ї купки яблук за її найкращою ціною
            current_cost += baskets[i].apples * baskets[i].minprice;
        }

        // Оновлюємо глобальний мінімум витрат
        if (min_total_cost == -1 || current_cost < min_total_cost) {
            min_total_cost = current_cost;
        }
    }

    cout << min_total_cost << endl;

    delete[] baskets;
    return 0;
}