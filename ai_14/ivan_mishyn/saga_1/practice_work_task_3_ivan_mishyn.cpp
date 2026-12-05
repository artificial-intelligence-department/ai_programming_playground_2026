#include <iostream>
#include <iomanip>
using namespace std;

int main(){
    const double PI = 3.14159265358979323846;
    double r,h;
    // Критерій 15: оператори виведення та введення даних, консоль
    cout<<"Радіус підстави (см) > ";
    cin>>r;
    cout<<"Висота циліндра (см) > ";
    cin>>h;
    double result = 2 * PI * r * (r + h);
    cout<<fixed<<"Площа поверхні циліндра: "<<setprecision(2)<< result<<" кв.см.\n\n";


    double r1,r2;   
    cout<<"Введіть опори двох резисторів: ";
    cin>>r1>>r2;
    if(r1 + r2 == 0){
        cout<<"Помилка: сума опорів дорівнює нулю\n";
    }
    else{
        double rq = r1*r2/(r1+r2);
        cout<<"Опір буде "<<rq<<" ом\n";
    }
    return 0;
}
