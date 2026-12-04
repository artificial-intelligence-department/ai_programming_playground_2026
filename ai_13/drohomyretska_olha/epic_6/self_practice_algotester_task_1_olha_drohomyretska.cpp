#include <iostream>
using namespace std;

struct Route {
    int a, b, k;
};

int countSafeStations(const Route& route) {
    // Враховуємо вплив заправок за кінцем маршруту.
    int limit = route.b + route.k;
    int* primes = new int[limit + 1];

    for (int i = 0; i <= limit; ++i)
        primes[i] = 1;

    primes[0] = primes[1] = 0;

    // Решето Ератосфена: викреслюємо складені числа.
    for (int p = 2; p * p <= limit; ++p) {
        if (primes[p]) {
            for (int j = p * p; j <= limit; j += p)
                primes[j] = 0;
        }
    }

    // Перетворюємо позначки на кількість простих чисел від 0 до i.
    for (int i = 1; i <= limit; ++i)
        primes[i] += primes[i - 1];

    int answer = 0;

    for (int station = route.a; station <= route.b; ++station) {
        int left = station - route.k;
        if (left < 0) left = 0;

        int right = station + route.k;
        int bad = primes[right];

        if (left > 0)
            bad -= primes[left - 1];

        if (bad == 0)
            ++answer;
    }

    delete[] primes;
    return answer;
}

int main() {
    Route route;
    cin >> route.a >> route.b >> route.k;

    cout << countSafeStations(route) << '\n';
    return 0;
}