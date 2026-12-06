#include <iostream>
#include <cmath>
using namespace std;

int main() {
 double a;//критерій №3 дійсна змінна з подвійною точністю
 float y=0.79f;//критерій №2 дійсна змінна
 double x=1.23;
 double b;
a=y+x/(pow(y,3)+ abs(pow(x,2)/(y+cbrt(pow(x,2)))));//критерій №14 математичні операції та математичні функції(pow abs cbrt)
b=1+pow(tan(x/2),2);
cout<<a<<endl<<b;
    return 0;
}