#include <iostream>
#include <cmath>
using namespace std;

int main()
{
    int b = 2;
    double result1;
    double result2;

    // Критерій 10: використання циклів for для перебору значень змінних a та x.
    for (int a = 1; a <= 5; a++)
    {
        for (double x = 1; x <= 3.000001; x += 0.1)
        {
            result1 = sin(abs(a * x + pow(b, a)));
            result2 = cos(abs(a * x - pow(b, a)));

            // Критерій 5: використання умовних операторів if для вибору формули залежно від значення x.
            if (x < b)
            {
                cout << "a = " << a << ", x = " << x << ", Result = " << result1 << endl;
            }
            if (x >= b)
            {
                cout << "a = " << a << ", x = " << x << ", Result = " << result2 << endl;
            }
        }
    }
    return 0;
}