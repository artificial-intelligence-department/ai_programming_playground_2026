/*
    Lab 2, Task 1, варіант 21
    Соколовський Дмитро
    ШІ-12
*/
#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

int main()
{
    double sum = 0;
    double factorial = 0;
    for(double n = 1; n <= 13; n++)
    {
        factorial += log(n);
        double a = factorial / pow(n , 2);
        sum += a; 
    }

    cout << fixed << setprecision(6);
    cout << sum << endl << endl;
    return 0;
}