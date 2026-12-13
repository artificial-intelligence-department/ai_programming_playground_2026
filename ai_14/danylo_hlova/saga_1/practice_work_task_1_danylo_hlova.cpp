#include <iostream>
#include <cmath>
using namespace std;

int main(){
    //Критерій 3: в коді використана як мінімум одна дійсний з подвійною точністю змінна
    double a=-0.5;

    double b=1.7;
    double t=0.44;

    //Критерій 14: в коді використано математичні операції та математичні функції
    double y= exp(-b*t)*sin(a*t+b)-sqrt(abs(b*t+a));
    
    double s = b*sin(a*pow(t,2)*cos(2*t))-1;
    cout<< "y = "<<y<<'\n'<<"s = "<<s<<'\n';
    return 0;
}