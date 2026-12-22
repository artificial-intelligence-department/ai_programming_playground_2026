#include <iostream>
using namespace std;

int main()
{
    const double eps = 0.0001;
    double a = 0.1;      // a1 = 10^(-1) * 0! = 0.1
    double sum = 0;
    int n = 1;

    // додаємо члени, доки a_n >= eps
    while (a >= eps)
    {
        sum += a;
        a = a * n / 10.0;   // a_{n+1} = a_n * n / 10
        n++;
    }

    cout << "Сума ряду з точністю eps = " << eps << endl;
    cout << "S = " << sum << endl;
    cout << "Кількість доданків: " << n - 1 << endl;
    return 0;
}