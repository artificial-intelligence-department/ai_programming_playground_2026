//Яблука

#include <iostream>
using namespace std;

int main() {
    int n;
    cin >> n;

    long long apples[2000];
    long long price[2000];
    long long bestPrice[2000];

    for (int i = 0; i < n; ++i) {
        cin >> apples[i];
    }

    long long b;
    cin >> b;

    long long answer = 0;

    for (int i = 0; i < n; ++i) {
        cin >> price[i];
        bestPrice[i] = price[i];
        answer += apples[i] * price[i];
    }

    for (int k = 1; k < n; ++k) {
        long long total = k * b;

        for (int i = 0; i < n; ++i) {
            int position = (i + k) % n;

            if (price[position] < bestPrice[i]) {
                bestPrice[i] = price[position];
            }

            total += apples[i] * bestPrice[i];
        }

        if (total < answer) {
            answer = total;
        }
    }

    cout << answer << '\n';
}