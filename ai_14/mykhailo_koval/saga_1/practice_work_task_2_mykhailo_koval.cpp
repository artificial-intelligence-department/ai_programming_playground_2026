#include <iostream>
#include <cmath>

using namespace std;

int main(){
    double a = 2.4;
    double z = 0;

    for(double x = -3; x <= 3; x += 0.5){ //10.в коді використаний for цикл щоб перебрати всі значення х
        double z_num = pow(a, x) * log(fabs(x + pow(2, 3))); //3.в коді використана як мінімум одна дійсна з подвійною точністю змінна
        double z_denom = x + 1.0;
        
        if(z_denom == 0){
            cout << "Точка не входить в ОДЗ" << '\n';
            continue; //11.в коді використано оператор continue щоб не рахувати значення функції при діленні на 0
        }

        z = z_num / z_denom;
        
        cout << "Значення функції z в точці " << x << " = " << z << '\n'; 
    }

    return 0;
}