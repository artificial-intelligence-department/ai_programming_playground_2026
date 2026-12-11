
#include <iostream>
#include <cmath>
using namespace std;
int main () {
    //використано дійсні змінні з подвійною точністю
    double a=0.7;
    double b =0.05;
    double x = 0.5;
    double R,S;
    //використано математичні операції та математичні функції
    R=((pow(x,3)*(x+1))/pow(b,2))-pow(sin(x*(x+a)),2);
    S=sqrt(x*b/a)+pow(cos(pow((x+b),3)),2);
    cout<<"R: "<<R<<endl;
    cout<<"S: "<<S;
    
return 0;
}