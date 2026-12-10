// N2v5
#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

float yCalculate(float x){
    // 5 - умовні оператори та розгалуження - для обробки параметрично заданого виразу
    if (abs(x)<=3){
        return pow(sin(x+0.4), 2)/(4*pow(x, 2));
    } else if(abs(x)>3){
        return pow(x, 4) + 2*pow(x, 2)*cos(x);
    }
    cout << "Помилка обчислення\n";
    return -1;
}

int main(){
    // 2 - дійні змінні - для обчислень з плаваючою комою(4 знаки після коми, висока точність не критична)
    const float step = 1;
    const float LEFT = -5;
    const float RIGHT = 5;

    cout << fixed << setprecision(4);
    for (float i = LEFT; i<=RIGHT; i+=step){
        cout << "h = " << i << "; ";
        if (i == 0) {
            cout << "ділення на 0\n";
            // 11 - continue - для обробки кейсу ділення на 0
            continue;
        };
        cout << "y = "<<  yCalculate(i) << "\n";
    }
    
    return 0;
}