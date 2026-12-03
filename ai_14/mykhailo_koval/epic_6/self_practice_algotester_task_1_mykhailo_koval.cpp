#include <cstdio>

struct Basket {
    long long apples;
    long long price;
    long long min_price;
};

int main() {
    int n;
    scanf("%d", &n);

    Basket *arr = new Basket[n];

    for (int i = 0; i < n; i++) {
        scanf("%lld", &arr[i].apples);
    }

    long long b;
    scanf("%lld", &b);

    for (int i = 0; i < n; i++) {
        scanf("%lld", &arr[i].price);
        arr[i].min_price = arr[i].price;
    }

    long long best_total = -1;

    for (int k = 0; k < n; k++) {
        long long current_total = k * b;

        for (int i = 0; i < n; i++) {
            int pos = (i + k) % n;

            if (arr[pos].price < arr[i].min_price) {
                arr[i].min_price = arr[pos].price;
            }

            current_total += arr[i].apples * arr[i].min_price;
        }

        if (best_total == -1 || current_total < best_total) {
            best_total = current_total;
        }
    }

    printf("%lld\n", best_total);

    delete[] arr;
    return 0;
}