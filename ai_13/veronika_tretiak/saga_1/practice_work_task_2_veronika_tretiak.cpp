#include <iostream>
#include <cmath>

using namespace std;

int main(){
    const double A = -2.5;
    const double B = 2;
    const double Hx = 0.5;
    //Пункт №10 - використаний цикл for для обходу заданого проміжку функції
    for(double i = A; i <= B; i += Hx){
    //Пункт №2 - використана дійсна змінна для обчислення z(частина для обчислення фінального результату y)
    double z = abs(i) + pow(i, 2);
    //Пункт №5 - використаний умовний оператор if/else для врахування невизначенності функції
    if(i == -2){
         cout << "x: " << i << endl;
        cout << " | Функція не визначена" << endl;
    }
    else{
        double y = z * pow(sin(2 + i), 2)/(2 + i);
        cout << "x: " << i << endl;
        cout << " | z: " << z << endl;
        cout << " | y: " << y << endl;
    }

    }
    return 0;

}