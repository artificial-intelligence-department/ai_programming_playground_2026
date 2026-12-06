#include <iostream>
#include <cmath>

using namespace std;

int main()
{
    long long N;
    cin >> N;
    N = abs(N);

    int s = 0;

    while(N > 0) // 9. Цикл while для обробки цифр числа
    {
        s = s + N % 10;
        N = N / 10;
    }

    cout << s;

    return 0;
}