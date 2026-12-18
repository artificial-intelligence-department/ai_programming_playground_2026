#include <iostream>
#include <cmath>
using namespace std;

int main(){
    double a = 2.4, z;

    // Критерій 10: цикл for для перебору значень x із заданим кроком.
    for (double x = -3; x <= 3; x += 0.5){
        // Критерій 5: розгалуження для уникнення ділення на нуль.
        if (x == -1){
            cout << "x = " << x << "; z не визначено" << endl;
        }
        else{
            z = pow(a, x) * log(abs(x + pow(2, 3))) / (x + 1);
            cout << "x = " << x << "; z = " << z << endl;
        }
    }

    return 0;
}