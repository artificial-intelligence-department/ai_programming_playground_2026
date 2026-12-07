#include <iostream>

using namespace std;

int main()
{
    int l = 0; 
    int r = 0; 
    int x = 1;

    cin >> l >> r; 

    while (x <= l)
    {
        x *= 10;
    }

    if (x <= r) cout << x << endl; //Пункт 5 - умовний оператор - для вибору лексикографічно меншого рядка
    else cout << l << endl;

    return 0;
}