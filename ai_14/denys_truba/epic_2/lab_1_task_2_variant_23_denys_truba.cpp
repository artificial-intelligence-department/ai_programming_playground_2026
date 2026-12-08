#include <iostream>

using namespace std;

int main() {
    int n_init = 0;
    int m_init = 0;

    cout << "Введіть значення n: ";
    cin >> n_init;
    cout << "Введіть значення m: ";
    cin >> m_init;

    // 1) n---m  (компілятор інтерпретує як (n--) - m)
    int n = n_init;
    int m = m_init;
    int res1 = n-- - m;
    cout << "1) n---m = " << res1 << " (після виконання: n = " << n << ", m = " << m << ")" << endl;

    // 2) m--<n  (компілятор інтерпретує як (m--) < n)
    n = n_init;
    m = m_init;
    bool res2 = m-- < n;
    cout << "2) m--<n = " << res2 << " (після виконання: n = " << n << ", m = " << m << ")" << endl;

    // 3) n++>m  (компілятор інтерпретує як (n++) > m)
    n = n_init;
    m = m_init;
    bool res3 = n++ > m;
    cout << "3) n++>m = " << res3 << " (після виконання: n = " << n << ", m = " << m << ")" << endl;

    return 0;
}