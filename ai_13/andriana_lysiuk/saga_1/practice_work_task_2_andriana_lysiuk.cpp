#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

int main(){
    float hx = 0.5;

    for(float x = -3.0; x <= 3.0; x += hx){
        //вимога 5: розгалуження if-else для перевірки ділення на нуль при x = -1
        if(x == -1.0){
            cout << "x = " << setw(4) << x << "  ділення на 0, функція невизначена" << endl;
        } else {
            float z = (cos(x) - 1.0) / (x + 1.0);
            cout << "x = " << setw(4) << x << "  z = " << z << endl;
        }
    }
    return 0;
}