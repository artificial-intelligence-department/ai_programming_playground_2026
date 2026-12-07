#include <iostream>
#include <cmath>

using namespace std;

int main() {
    const double x = 1.23, y = 0.79;
    // Критерій 3: дійсна з подвійною точністю змінна (забезпечує високу точність проміжних та фінальних обчислень)
    double b = 1 + tan(x/2)*tan(x/2);
    // Критерій 14: математичні операції та математичні функції (обчислення виразу за допомогою tan, abs, pow)
    double a = y + x/(y*y + abs((x*x)/(y+ pow(x, 2.0/3))));
    printf("b = %.5f\na = %.4f\n", b, a);
}