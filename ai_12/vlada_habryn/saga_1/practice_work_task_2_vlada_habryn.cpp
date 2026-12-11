#include <iostream>
#include <cmath>
using namespace std;

int main(){
    double x = -3;
    double y = 1.1;
    double a = 5.3;
    double h = 0.5;
    double result;
    // Критерій 10: цикл for для перебору значень x із заданим кроком
    for (; x<=3; x+=h){
        // Критерій 5: умовні оператори для вибору формули та перевірки ділення на нуль
        if( pow(x,2)+pow(y,2) <= pow(a,2)){
            if ( x == 0 ){
                cout<<"x = "<<x<<", Division by zero"<< endl;
                continue;
            }
            result = x / (15* pow(x,2));
        }
        else {
            result = pow(x,2) + exp(x);
        }
        cout<< "x = "<< x <<", y = "<< result<<endl;
    }
    return 0;
}
