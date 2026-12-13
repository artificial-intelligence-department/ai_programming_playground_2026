#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

double f(double x)
{
    return(pow(x , 2) + 2 * x);
}
double integral(double (*func)(double), double a , double b , int n) // рекурсивна функція: додає значення функції у внутрішніх точках
{
    double h = (b - a) / n;
    double sum = 0.5 * (func(a) + func(b));
    for(int i = 1;i <= n; i++)
    {
        double x = a + i * h;
        sum += func(x);
    }
    return sum * h;
}
int main()
{
    double a , b;
    int n;
    cout << "Введіть нижню межу інтегрування: ";
    cin >> a;
    cout << endl << "Введіть верхню межу інтегрування: ";   
    cin >> b;
    cout << endl << "Введіть кількість трапецій: ";
    cin >> n;
    
    double res = integral(f , a , b , n);
    cout << fixed << setprecision(4);
    cout << endl << "Наближене значення інтеграла: " << res << endl;
    return 0;
}