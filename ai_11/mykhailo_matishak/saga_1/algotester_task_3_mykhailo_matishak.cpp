#include <iostream>

using namespace std;

int main()
{
    long long n;
    cin >> n;

    long long zeros = 0;
    long long p = 5;
    // Критерій 9: цикл while
    while (p <= n)
    {
        zeros += n / p;
        p *= 5;
    }

    cout << zeros << endl;

    return 0;
}
