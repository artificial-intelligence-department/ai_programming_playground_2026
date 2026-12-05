#include <iostream>
#include <cmath>
using namespace std;

int main(){
    float a,b,c; // дійсна змінна float: сторони трикутника
    double p,ha,hb,hc; // дійсна змінна double: півпериметр і висоти з подвійною точністю
    cin>>a>>b>>c; // введення та виведення даних
    p=(a+b+c)/2;
    ha=2*sqrt( p*(p-a)*(p-b)*(p-c) )/a; // математичні операції та функція sqrt для формули висоти
    hb=2*sqrt( p*(p-a)*(p-b)*(p-c) )/b;
    hc=2*sqrt( p*(p-a)*(p-b)*(p-c) )/c;

    cout<<"ha="<<ha<<"\nhb="<<hb<<"\nhc="<<hc<<endl;

    return 0;
}