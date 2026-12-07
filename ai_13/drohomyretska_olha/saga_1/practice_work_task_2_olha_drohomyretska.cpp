#include <iostream>
#include <cmath>
using namespace std;

int main () {
    int const A = 1;
    int const B = 2;
    double const hX = 0.1; 
    double const hY = 0.2;
    //Критерія 10 - вкладені цикли for для перебору x та y.
    for (int i = 0; i <= 10; i++) {
        double x = 1 + i * hX;
        for (int j = 0; j <= 5; j++) {
            double y = 1 + j * hY;
            double z;
            //Критерій 5 - розгалуження обирає формулу за значенням суми х та y.
            if (x + y <= 1) {
                z = pow(A, x) + pow(B, y);
            } else {
                z = A * pow(x, 2) + log(B * x * y);
            }
            cout << "x = " << x << ", y = " << y << ", z = " << z << endl;
        }
    }
    return 0;
}