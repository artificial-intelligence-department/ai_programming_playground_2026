#include <iostream>

using namespace std;

int main()
{
    long long a, b, c;
    // Критерій 15: ввід та вивід даних
    cin >> a >> b >> c;

    // Критерій 5: розгалуження if else
    if (a + b > c)
        cout << "YES" << endl;
    else
        cout << "NO" << endl;

    return 0;
}
