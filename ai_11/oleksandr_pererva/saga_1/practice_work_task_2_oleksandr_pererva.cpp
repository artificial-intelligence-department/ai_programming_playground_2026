#include <iostream>
#include <cmath>

using namespace std;

int main(){
    const double hx = 0.5;
    const double a = 5.3;
    const double y = 1.1;
    double y_res;
    // Критерій 10 - використано цикл for для обчислення різних результатів для змінної x яка змінюється з кроком hx
    for(double x = -3; x <= 3; x+= hx){
        if((pow(x, 2) + pow(y, 2)) <= pow(a, 2)){
            if(x == 0){
                cout<<"x= "<<x<<" y_res= Ділення 0 на 0"<<endl;
                continue;
            }
            y_res = x / (15 * pow(x, 2));
        }
        else{
            y_res = pow(x, 2) + exp(x); 
        }
        cout<<"x= "<<x<<" y_res= "<<y_res<<endl;
    }
}