#include <iostream>

using namespace std;

int main()
{
    int n = 0;
    int res = 0;

    cin >> n;

    do { //Пункт 8 - цикл do while - для підрахунку нулів
        n /= 5;
        res += n;
    } while (n > 0);

    cout << res << endl;

    return 0;
}