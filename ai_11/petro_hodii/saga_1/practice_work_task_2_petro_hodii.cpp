#include <iostream>
#include <iomanip>
#include <cmath>

using namespace std;

int main(){
    const double h_x = 0.5;
    double lowerBound = 1., upperBound = 4.;//Використовую дійсну змінну для задання верхньої і нижньої меж

    cout << "x   | result" << endl;

    for(double x = lowerBound; x <= upperBound; x += h_x){//використовую цикл for для обчислення знячення виразу для деяких x
        double z;
        if(x > 0){//Використовую оператор розгалуження для обробки |x|
            z = x + pow(x,3);
        }
        else{
            z = -x + pow(x,3);
        }
        double y = x + 2;
        double t = pow(sin(y),2);
        t /= y;
        t *= z;

        cout << left << setw(4) << x << "| " << fixed << setprecision(5) << t << endl;
    }

    return 0;
}