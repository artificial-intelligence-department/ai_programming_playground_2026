#include <cstdio>
#include <cmath>

using namespace std;

int main()
{
    double x, y, z;
    const double hx = 0.2;
    
    // 10.  Цикл for для переробу значень b від 2 до 8 з кроком 2
    for(int b = 2; b <= 8; b+=2)
    {
        for(int i = 0; i <= 5; i++)
        {
            x = 1 + i * hx;
            z = sqrt(4 * b + x*x) / 2;
            y = exp(x/2) * pow(b, x) * (cos(z) + sin(z));

            printf("b = %d  x = %.2lf  z = %.2lf  y = %.2lf\n", b, x, z, y);
        }
        printf("\n");
    }


    return 0;
}