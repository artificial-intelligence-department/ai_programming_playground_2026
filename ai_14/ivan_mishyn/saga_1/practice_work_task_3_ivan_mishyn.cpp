#include <iostream>
#include <iomanip>
using namespace std;

int main(){
    const double PI = 3.14159265358979323846;
    double r,h;
    // Критерій 15: оператори виведення та введення даних, консоль
    cout<<"Радіус підстави (см) > ";
    if(!(cin>>r) || r <= 0){
        cout<<"Некоректний ввід\n";
        return 0;
    }
    cout<<"Висота циліндра (см) > ";
    if(!(cin>>h) || h <= 0){
        cout<<"Некоректний ввід\n";
        return 0;
    }
    double result = 2 * PI * r * (r + h);
    cout<<fixed<<"Площа поверхні циліндра: "<<setprecision(2)<< result<<" кв.см.\n\n";


    double r1,r2;   
    cout<<"Введіть опори двох резисторів: ";
    if(!(cin>>r1>>r2) || r1 <= 0 || r2 <= 0){
        cout<<"Некоректний ввід\n";
        return 0;
    }
    double rq = r1*r2/(r1+r2);
    cout<<"Опір буде "<<rq<<" ом\n";
    return 0;
}
