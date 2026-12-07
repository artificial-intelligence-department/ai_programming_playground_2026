#include <iostream>
#include <cmath>
using namespace std;

const int AMOUNTX = 6;
const int AMOUNTB = 4;

int main(){
    int b[AMOUNTB] = {2, 4, 6, 8};
    for(int k = 0; k < AMOUNTB; k++){
        cout << "b = " << b[k] << endl;
        for(int i = 0; i < AMOUNTX; i++){
            double x = 1 + i * 0.2;
            double underSqrt = 4 * b[k] + pow(x, 2);
            double z, y;

            if(underSqrt >= 0){ // вимога 5: розгалуження
                z = sqrt(underSqrt) / 2;
                y = exp(x / 2) * pow(b[k], x) * (cos(z) + sin(z));
                cout << "  x = " << x << "  z = " << z << "  y = " << y << endl;
            }
            else{
                cout << "  x = " << x << "  функція не визначена";
            }
        }
    }
    return 0;
}
