#include <iostream>

using namespace std;

int main(){
    cout << "Обчислення площі поверхні паралелепіпеда." << endl;

    float length, width, height, S; // дійсні змінні float, розміри і площа (критерій 2)

    cout << "Введіть початкові дані: > " << endl << "Довжина (см) > ";
    cin >> length;
    cout << "Ширина (см) > ";
    cin >> width;
    cout << "Висота (см) > ";
    cin >> height;

    S = 2*(length*width + length*height + width*height);

    cout << "Площа поверхні: " << S << " кв.см." << endl;


    
    double km;
    const double versta = 1066.8;

    cout << "Перерахунок відстані з кілометрів у версти." << endl;
    cout << "Введіть кілометри > ";
    cin >> km;
    cout << "Ця відстань у верстах: " << km*1000/versta << " верст";
    
    return 0;
}