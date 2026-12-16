// дракон і голод
#include <iostream>
#include <vector> // Для масиву a

using namespace std;

int main() {
    int n, m, s;
    cin >> n >> m >> s; // n — довжина, m — медіана, s — сума

    int mid = n / 2; // Індекс медіани у відсортованому масиві
    long long need = 1LL * (n - mid) * m; // Мінімальна сума для правого краю

    if (s < need) { // Суми не вистачає навіть на медіану та правий край
        cout << -1 << '\n';
        return 0;
    }

    vector<long long> a(n, 0); // Ліворуч від медіани ставимо нулі
    for (int i = mid; i < n; ++i) {
        a[i] = m; // З індексу mid і до кінця ставимо m
    }
    a[n - 1] += s - need; // Зайву суму докидаємо в останній елемент

    for (int i = 0; i < n; ++i) {
        cout << a[i] << (i + 1 == n ? '\n' : ' '); // Вивід через пробіл
    }

    return 0;
}