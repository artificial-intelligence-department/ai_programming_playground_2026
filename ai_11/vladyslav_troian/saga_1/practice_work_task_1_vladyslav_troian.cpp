#include <iostream>
#include <cmath>
using namespace std;

int main()
{
    // Використав тип даних double для дійсних з подвійною точністю для точних розрахунків
    double m = 2.1;
    double t = 1.02;
    double c = -1;
    const double stepin = 1.0/3.0; // константа, щоб випадково не змінити значення змінної
    double P;
    double K;
    // Використав математичні функції для обчислення виразів
    P = pow(m*tan(t) + fabs(c*sin(t)), stepin);
    K = pow(cos(t), 2) - m/pow(fabs(m*m - t*t), stepin);
    // Використав оператор cout для виведення інформації
    cout << "P = " << P << endl << "K = " << K << endl;
    return 0;
}   
