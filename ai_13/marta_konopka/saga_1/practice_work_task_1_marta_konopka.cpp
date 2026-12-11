#include <iostream>
#include<cmath>

using namespace std;

int main(){

    double a = 1.5;
    double b = 15.5;
    double x = -2.9;
    
    // Вимога 14: використано математичні операції та математичні функції для обчислення математичних виразів 
    double y = pow(cos(pow(x, 3)), 2) - x / sqrt(pow(a, 2) + pow(b, 2));
    double P = sqrt(pow(x, 2) + b) - pow(b, 2) * pow(sin(x+a), 3) / (x * y);
    
    cout << y << endl;
    cout << P << endl;

    return 0;
}
