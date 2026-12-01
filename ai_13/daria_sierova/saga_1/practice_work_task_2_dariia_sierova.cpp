#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

int main(){
    //Вимога 4: використана цілочисельна константа (const int)
    const int h = 1;
    double x, y;

    //Вимога 10: використаний цикл for
    for(int x = -5; x <=5; x += h){
        //Вимога 5: використані умовні оператори та розгалуження (if-else)
        if(abs(x) <= 3){
            if(x == 0){
                cout << "x = " << x << " не визначено" << endl;
                continue;
            } 
            y = (pow(sin(x + 0.4), 2)) / (4 * pow(x, 2));
            
        } else {
            y = pow(x, 4) + 2 * pow(x, 2) * cos(x);
        }

        cout << "x = " << x << " y = " << y << endl;
    }

    return 0;
}