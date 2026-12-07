//variant 18
#include <iostream>
#include <cmath>
using namespace std;

int main(){
    const double xstart = -2.5;
    const double xend = 2.0;
    const double hx = 0.5;

    cout << "Таблиця значень функції y = z * sin((2 + x)^2) / (2 + x):" << endl;
    for (double x = xstart; x <= xend + 1e-9; x += hx){
        if (fabs(2.0 + x) < 1e-9){
            cout << "x = " << x << " -> ділення на нуль (функція не визначена)" << endl;
        } else {
            double z = fabs(x) + x * x;
            double y = z * pow(sin(2.0 + x), 2) / (2.0 + x);
            cout << "x = " << x << ", z = " << z << ", y = " << y << endl;
        }
    }
    return 0;
}