
#include <iostream>
using namespace std;
int main () {
double y =0;
    //використано цикл for
    for(double x = 1; x<=8; x+=0.5){
        for(double a=2 ; a<=10 ; a+=1 ){
        //використано умовні оператори та розгалуження
        if(a>x) y=a*a+x;
        else if(a==x) y=a*a;
        else if(a<x) y=a*a-x;
        }
    }
cout<<"Результат: "<<y;

return 0;
}