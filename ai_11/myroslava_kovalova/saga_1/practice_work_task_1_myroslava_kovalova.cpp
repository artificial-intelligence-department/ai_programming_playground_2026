#include <iostream>
#include <cmath>
using namespace std;
int main(){
    double a = 0.7, b = 0.05, x =0.43; // 3. в коді використана як мінімум одна дійсний з подвійною точністю змінна, для точності sin та cos
    double R = (pow(x,2)*(x+1))/b-pow(sin(x-a),2); // 14. в коді використано математичні операції та математичні функції, обрахунок R за формулою
    double S = sqrt((x*b)/a)+fabs(cos(pow(x+b,3)));
    cout<<"Початкові параметри: а = "<<a<<", b = "<<b<<", x = "<<x<<endl;
    cout<<"Результати обчислення R=x^2(x+1)/b - sin^2(x-a): "<<R<<endl;
    cout<<"Результати обчислення S = √(x*b/a) + |cos(x+b)^3|: "<<S<<endl;
    return 0;
}