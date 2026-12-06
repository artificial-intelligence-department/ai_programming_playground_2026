#include <iostream>
using namespace std;

int main()
{
    int n, m, k;

    cin >> n >> m >> k;

    int res = 0; // 1. Цілочисельна змінна для збереження результату
    
    if(n >= m) res = 0;
    else if(k == 1) res = -1;
    else
    {
        while(n < m)
        {
            n = n * k;
            res++;
        }
    }

    cout << res;

    return 0;
}

