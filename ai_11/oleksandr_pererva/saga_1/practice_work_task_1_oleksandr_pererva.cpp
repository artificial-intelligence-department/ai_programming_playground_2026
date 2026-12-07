#include <iostream>
#include <cmath>

using namespace std;

int main(){
    const double x = 0.25;
    const double y = 0.79;
    const double z = 0.81; 
    // Критерій 3 - Використано double для точності розрахунків
    double P;
    double Q;
    // Критерій 14 - Використано математичні операції та функції для обчислення за формулами
    P = (1 + pow(sin(x + 1), 2)) / (2 + fabs(x - 2 * pow(x, 3) / (1 + pow(x, 2) * pow(y, 3)))) + pow(x, 4);
    Q = pow(cos(atan(1 / z)), 2);
    cout<<"P="<<P<<endl;
    cout<<"Q="<<Q<<endl;
}