#include <iostream>
using namespace std;

int mult(int x)
{
    return x*x;
}

// використав рекурсивну функцію для знаходження непарних чисел
void rec(int n)
{
    static int count = 0;
    if (count == 5){
        return;
    } else if (n % 2 != 0){
        cout << n << "^2 = " << mult(n) << endl;
        count++;
    }
    rec(++n);
}

int main()
{
    int num = 0; // цілочисельне число з якого починаю перевірку
    rec(num);
    return 0;
}   