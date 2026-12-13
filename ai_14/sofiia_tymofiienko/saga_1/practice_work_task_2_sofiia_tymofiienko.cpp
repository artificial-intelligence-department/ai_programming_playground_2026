#include <iostream>
#include <cmath>
using namespace std;
int main(){
double h=0.31;
int a=2;
int b=3;
int c=7;
double y;
    for (double x=0; x<=5; x+=h){
        if (x<2){
            y=pow(a, b-x)+c;
        }
        if (x>=2 && x<= 4){
            y=pow(b, c-x)+a;
        }else if(x>4){
        y=pow(c, a-x)+b;
    }    cout<<y<<endl;

    }
    return 0;
}
