#include <iostream>
#include <cstdio>
#include <cmath>

using namespace std;

int main()
{
    double a = 0.5, b = 2.9, x = 0.3; // 3. Використана дійсна змінна з подвійною точністю для обчислень
    double U, F;

    // 14. Використані математичні операції та функції для обчислення значень U та F
    double u1 = pow(a, 3);
    double u2 = exp(-x) * cos(b * x);
    double u3 = b * x;
    double u4 = exp(-x) * sin(b * x);
    double u5 = u1 + u2;
    double u6 = u3 - u4 + 1;

    U = u5 / u6;
    
    double f1 = exp(2 * x) * log(a + x);
    double f2 = pow(b, 3 * x) * log(abs(x - b));

    F = f1 - f2;

    // 15. Використаний оператор виведення для виведення результатів обчислення 
    printf("U = %.4lf\n", U);
    printf("F = %.4lf\n", F);

    return 0;
}