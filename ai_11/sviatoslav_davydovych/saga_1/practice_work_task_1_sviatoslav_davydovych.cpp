// N1v7
#include <iostream>
#include <cmath>

using namespace std;

double E = 2.71828182845904523536;

int main(){
    // 3 - дійсні змінні з подвійною точністю - для мінімізації похибки в обчисленнях
    const double a = 15.5, b = 3.4, x = 0.61;
    double S, c;

    // 14 - математичні операції/функції - для обчислення тангенса і піднесення до степеня
    double tg = pow(tan(pow(x + b, 2)), 2);
    double sqrt = pow(x + b, 0.5);
    
    c = b*(pow(x, 2))/pow(E, a*x);
    S = (pow(x, 3)*tg + a)*c/sqrt;

    cout << "S = " << S << "\n";
    
    return 0;
}