#include <iostream>
#include <cmath>
using namespace std;

int main(){
    // Критерій 3: дійсна з подвійною точністю змінна, точні формули
    double m=0.7;
    double x=1.77;
    double a=0.5;
    double b=1.08;
    double Z, S;

    // Критерій 14: математичні операції та математичні функції, обчислення Z і S
    Z=(sin(x) / sqrt( 1 + pow(m,3) * pow(sin(x) ,2 ))) - m * x * log(m * x);

    S=exp(-a*x) * sqrt(x+1)  +  exp(b*x) * sqrt(fabs(x-3));
    cout<<"Z = "<<Z<<"\nS = "<<S<<"\n";
}