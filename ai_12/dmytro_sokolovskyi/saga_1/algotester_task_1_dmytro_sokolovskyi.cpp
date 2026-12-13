#include <iostream>
using namespace std;

int main() {
    int n;
    long long k, a[100005]; // Критерій 6: одновимірний масив для гостроти зубів
    cin >> n >> k;

    // Критерій 10: цикл for для зчитування масиву
    for (int i = 0; i < n; i++) cin >> a[i];

    int cur = 0, ans = 0;
    for (int i = 0; i < n; i++) {
        if (a[i] < k) {
            cur = 0;
            continue; // Критерій 11: оператор continue (пропускаємо невідповідний зуб)
        }
        cur++;
        if (cur > ans) ans = cur;
        if (ans == n) break; // Критерій 11: оператор break (досягнуто максимум)
    }

    cout << ans << "\n";
    return 0;
}