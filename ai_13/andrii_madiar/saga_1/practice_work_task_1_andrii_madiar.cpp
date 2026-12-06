#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;
const double m = 0.7, x = 1.77, a = 0.5, b = 1.08;
int main(){
    //критерій 2 і 3(дійсна змінна + з подвійною точністю), бо потрібні дії з дробовими числами
    //критерій 14 математичні операції та функції, ну бо є складні дії як експонента чи синус
    double z1 = sin(x) / sqrt(1 + pow(m, 3) * pow(sin(x), 2));
    double z2 = m * x * log(m * x);
    double Z = z1 - z2;
    double s1 = (1 / exp(a * x)) * sqrt(x + 1);
    double s2 = exp(b * x) * sqrt(fabs(x - 3));
    double S = s1 + s2;
    //критерій 15 оператор виведення
    cout << fixed << setprecision(6) << Z << "\n" << S << "\n";
    return 0;
}