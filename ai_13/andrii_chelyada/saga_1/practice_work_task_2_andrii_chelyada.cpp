//variant 10
#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

int main(){
    double a = 2;
    double b = 3;
    double c = 7;
    double h = 0.31;

    //Вимога 10: використаний цикл for - проходимо x від 0 до 5 з кроком h
    for(double x = 0; x <= 5; x += h){
        cout << fixed << setprecision(3) << "x = " << x << " ";
        //Вимога 5: використані умовні оператори та розгалуження - формула залежить від x
        if(x < 2){
            double y1 = pow(a, (b - x)) + c;
            cout << "y = " << y1 << endl;
        }
        else if(x >= 2 && x <= 4){
            double y2 = pow(b, (c - x)) + a;
            cout << "y = " << y2 << endl;
        }
        else if(x > 4){
            double y3 = pow(c, (a-x)) + b;
            cout << "y = " << y3 << endl;
        }
    }

    return 0;
}
