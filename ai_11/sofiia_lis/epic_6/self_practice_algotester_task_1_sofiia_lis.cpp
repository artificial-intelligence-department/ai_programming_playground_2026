/*
Епік 6. Algotester self-practice task 1 "Підрахунок голосів"
Авторка: Софія Ліс
Група: ші-11
*/

#include <iostream>

using namespace std;

struct Urn {
    long long ballots;
};

int main() {
    int n, m;
    long long k;
    cin >> n >> m >> k;

    Urn* urns = new Urn[m];

    for (int i = 0; i < m; i++) {
        cin >> urns[i].ballots;
    }

    // Даю члену комісії урни підряд, поки сума не перевищить k
    int needed = 1;
    long long current = 0;

    for (int i = 0; i < m; i++) {
        if (current + urns[i].ballots > k) {
            needed++;
            current = urns[i].ballots;
        } else {
            current += urns[i].ballots;
        }
    }

    if (needed > n) {
        cout << -1 << '\n';
    } else {
        cout << n - needed << '\n';
    }

    delete[] urns;

    return 0;
}
