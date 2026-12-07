#include <iostream>
#include <cmath>
using namespace std;

const float h=0.5;

double SUM(float x){
    double sum=fabs(x)+pow(x,3);
    return sum;
}

double W(float x){
    double a=pow((2+x),2);
    double q=sin(a)/(2+x);
    double F=SUM(x);
    double result=F*q;
    return result;
}
int main(){
//вимога 10 - використаний цикл for (проходимось по x від 1 до 4 з кроком 0.5)
    for (double x=1.0; x<=4.0; x+=h){
        cout<<"x= "<<x<<'\t'<<"z= "<<SUM(x)<<"\ty= "<<W(x)<<endl;
    }
    return 0;
}