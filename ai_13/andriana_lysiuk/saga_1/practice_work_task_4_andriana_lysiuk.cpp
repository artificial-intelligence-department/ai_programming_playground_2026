#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

int main(){
    for(double x = -4.0; x <= 4.0; x = x + 0.5){
        //вимога 14: математична функція abs() для обчислення модуля числа x
        double y = abs(x);
        cout << "x = " << setw(4) << x << "    y = " << setw(4) << y << endl;
    }
    return 0;
}