#include <cstdio>
#include <cmath>

using namespace std;

int main()
{
    double y = 0; //Пункт 3 - дійсна з подвійною точністю змінна - значення a, x, y
    double a = 1;
    double x = 0;
    const double HA = 0.5;
    const double HX = 0.2;
    const double B = 1.2;

    printf("+------+------+--------+\n");
    printf("| A    | X    | Y      |\n");
    printf("+------+------+--------+\n");
    while (a <= 2) //Пункт 9 - цикл while - проміжок значень a та x
    {
        x = 0;
        while (x <= 1)
        {
            y = (4*a*pow(x, 2) + 37*x + B)/(a - 0.5);
            printf("| %-5.1f| %-5.1f| %-7.2f|\n", a, x, y);
            x += HX;
        }
        a += HA;
    }
    printf("+------+------+--------+\n");

    return 0;
}