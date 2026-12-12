// variant 17
#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

int main(){
    //Вимога 3: використана дійсна змінна з подвійною точністю (double) - для вхідних даних і результатів
    double a = 3.2;
    double b = 17.5;
    double x = -4.8;

    //Вимога 14: використано математичні операції та функції (pow, tan, sin) - формула Y по частинах
    double action1 = pow(b , 3);
    double action2 = pow(tan(x), 2);
    double action3 = x / a;
    double action4 = a / pow(sin(action3), 2);

    double y = action1 * action2 - action4;

    //Вимога 15: використано оператор виведення (cout)
    cout << fixed << setprecision(3) << "Y = " << y << endl;

    double actionz = -sqrt(3);
    double actionz1 = (b * x) / a;
    double actionz2 = cos(actionz1);

    double z = a * exp(actionz) * actionz2;

    cout << fixed << setprecision(3) << "Z = " << z << endl;

    return 0;
}
