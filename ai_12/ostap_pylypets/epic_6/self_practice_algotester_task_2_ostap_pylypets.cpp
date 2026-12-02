//Яблука
#include <iostream>
using namespace std;

int main() {

    int n;
    cin >> n;

    int a[2000], c[2000], minPrice[2000];

    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    long long b;
    cin >> b;

    long long answer = 0;
    for (int i = 0; i < n; i++) {
        cin >> c[i];
        minPrice[i] = c[i];
        answer += 1LL * a[i] * c[i];
    }

    for (int k = 1; k < n; k++) {
        long long total = k * b;

        for (int i = 0; i < n; i++) {
            int newPrice = c[(i + k) % n];

            if (newPrice < minPrice[i]) {
                minPrice[i] = newPrice;
            }

            total += 1LL * a[i] * minPrice[i];
        }

        if (total < answer) {
            answer = total;
        }
    }

    cout << answer << '\n';
}