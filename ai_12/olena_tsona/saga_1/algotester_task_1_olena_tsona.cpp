#include <iostream>
using namespace std;

// 4. В коді використана цілочисельна константа: максимальна кількість корзин з умови задачі
const int MAXN = 2000;

// 16. В коді використано свою структуру даних: корзина зберігає кількість яблук і ціну одного яблука
struct Basket {
    long long apples;
    long long price;
};

// 13. В коді використано параметри та аргументи функції: bk, n, b параметри, аргументи (basket, n, b)
long long minCost(Basket bk[], int n, long long b) {

    long long best[MAXN];
    long long answer = 0;

    for (int i = 0; i < n; i++) {
        best[i] = bk[i].price;
        answer += bk[i].apples * best[i];
    }

    int k = 0;

    // 8. В коді використаний цикл do while: перестановку k = 1 потрібно розглянути завжди
    do {
        k++;

        // 11. В коді використано оператори break і continue: 
        // break виходить з циклу, continue нижче пропускає крок, на якому жодна ціна не подешевшала
        if (k * b >= answer) {
            break;
        }

        bool changed = false;

        for (int i = 0; i < n; i++) {
            long long p = bk[(i + k) % n].price;
            if (p < best[i]) {
                best[i] = p;
                changed = true;
            }
        }

        if (!changed) {
            continue;
        }

        long long cost = k * b;
        for (int i = 0; i < n; i++) {
            cost += bk[i].apples * best[i];
        }

        if (cost < answer) {
            answer = cost;
        }

    } while (k < n - 1);

    return answer;
}

int main() {
    int n;
    long long b;
    Basket basket[MAXN];

    cin >> n;
    for (int i = 0; i < n; i++) {
        cin >> basket[i].apples;
    }
    cin >> b;
    for (int i = 0; i < n; i++) {
        cin >> basket[i].price;
    }

    cout << minCost(basket, n, b) << endl;

    return 0;
}