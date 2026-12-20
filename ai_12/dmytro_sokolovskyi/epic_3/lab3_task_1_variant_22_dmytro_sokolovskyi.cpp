/*
    Lab 3, Task 1, варіант 22
    Соколовський Дмитро
    ШІ-12
*/
#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

int main()
{
    const double a = 0.1;
    const double b = 1;
    const int k = 10;
    const int n = 35;
    const double e = 0.0001;
    const double step = (b - a) / k;
    
    for(int i = 0; i <= k; i++)
    {
        double x = a + i * step;
        double sum_n = 1;
        double uN = 1;
        for(int j = 1; j <= n; j++)
        {
            uN *= -pow(x , 2) / ((2 * j - 1) * (2 * j));
            sum_n += (2 * pow(j , 2) + 1) * uN;
        }
        double sum_e = 1;
        double uE = 1;
        double term = 1;
        int n_e = 0;
        while(fabs(term) >= e)
        {
            n_e++;
            uE *= -pow(x , 2) / ((2 * n_e - 1) * (2 * n_e));
            term = (2 * pow(n_e , 2) + 1) * uE;
            sum_e += term;
        }
        double y = (1 - pow(x , 2) / 2) * cos(x) - (x / 2) * sin(x);
        cout << " x = " << x << "     Сума N = "<< sum_n << "     Сума e = "<< sum_e << "     y(x) = "<< y << endl << endl; 
    }
    return 0;
}