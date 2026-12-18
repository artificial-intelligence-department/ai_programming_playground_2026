/*
    Lab 1, Task 2, варіант 19
    Соколовський Дмитро
    ШІ-12
*/
#include <iostream>
using namespace std;

int main()
{
    // Вводимо два цілі числа
    int n , m;
    cout << "Введіть n: ";
    cin >> n;
    cout << "Введіть m: ";
    cin >> m;

    int res1 = --m - ++n;
    bool res2 = m * n < n++;
    bool res3 = n-- > m++;

    // Виводимо результати
    cout << endl <<  "1) --m - ++n: " << res1 << endl;
    cout << "2) m * n < n++: " << res2 << endl;
    cout << "3) n-- > m++: " << res3 << endl << endl;
    return 0;
}