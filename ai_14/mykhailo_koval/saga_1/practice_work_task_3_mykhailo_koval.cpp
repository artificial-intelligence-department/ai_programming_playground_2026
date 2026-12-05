#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

const double PI = 3.14;

int main(){
    double r1;
    double r2;
    double res_r;
    double radius;
    double h;
    double s;

    cout << "Обчислення опору електричного ланцюга при паралельному з'єднанні елементів" << '\n';
    cout << "Ведіть початкові дані: \n";
    cout << "Величина першого опору(Ом): ";
    cin >> r1;
    if(r1 < 0){
        cout << "Опір не може бути від'ємним";
        return 1;
    }
    cout << "Величина другого опору(Ом): ";
    cin >> r2;
    if(r2 < 0){
        cout << "Опір не може бути від'ємним";
        return 1;
    }

    res_r = (r1 * r2) / (r1 + r2);
    cout << "Опір ланцюга: " << fixed << setprecision(2) << res_r << " Ом\n\n";

    cout << "Обчислення об'єму конуса" << '\n';
    cout << "Ведіть початкові дані: \n";
    cout << "Радіус: ";
    cin >> radius;
    if(radius < 0){
        cout << "Радіус не може бути від'ємним";
        return 1;
    }
    cout << "Висота: ";
    cin >> h;
    if(h < 0){
        cout << "Висота не може бути від'ємною";
        return 1;
    }
    
    s = (1.0/3.0) * PI * pow(radius, 2) * h;
    cout << "Об'єм конуса: " << fixed << setprecision(2) << s; 

    return 0;
}