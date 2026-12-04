#include <iostream>

using namespace std;

int main() {
    int n_init, m_init;
    cout << "Введіть цілі числа n та m: ";
    cin >> n_init >> m_init;

    // 1) n++ - m
    int n = n_init, m = m_init;
    int res1 = n++ - m;
    cout << "1) n++ - m = " << res1 << " (n = " << n << ", m = " << m << ")" << endl;

    // 2) m-- > n
    n = n_init; m = m_init;
    bool res2 = m-- > n;
    cout << "2) m-- > n = " << res2 << " (n = " << n << ", m = " << m << ")" << endl;

    // 3) n-- > m
    n = n_init; m = m_init;
    bool res3 = n-- > m;
    cout << "3) n-- > m = " << res3 << " (n = " << n << ", m = " << m << ")" << endl;

    return 0;
}