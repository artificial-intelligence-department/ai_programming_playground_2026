#include <iostream>
using namespace std;

struct Basket {
    long long apples;
    long long price;
    long long min_price;
};

int main() {
    int n;
    cin >> n;

    Basket baskets[2000];

    for (int i = 0; i < n; ++i) {
        cin >> baskets[i].apples;
    }

    long long b; //1 шоу
    cin >> b;

    for (int i = 0; i < n; ++i) {
        cin >> baskets[i].price;
        baskets[i].min_price = baskets[i].price;
    }

    long long res = 0;

    for (int i = 0; i < n; i++) {
        long long currPrice = i * b;

        for (int j = 0; j < n; j++) {
            int currBasket = (j + i) % n;
            
            if (baskets[currBasket].price < baskets[j].min_price) {
                baskets[j].min_price = baskets[currBasket].price;
            }

            currPrice += baskets[j].apples * baskets[j].min_price;
        }

        if (i == 0 || currPrice < res) {
            res = currPrice;
        }
    }

    cout << res << endl;;
    return 0;
}