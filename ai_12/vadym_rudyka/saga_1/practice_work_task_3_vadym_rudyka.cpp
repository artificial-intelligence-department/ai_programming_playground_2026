#include <iostream>
#include <iomanip>

using namespace std;

int main(){
    cout << "Обчислення площі поверхні паралелепіпеда." << endl;

    float length, width, height, S; // дійсні змінні float, розміри і площа (критерій 2)

    cout << "Введіть початкові дані:" << endl;

    cout << "Довжина (см) > ";
    cin >> length;
    while (cin.fail() || length <= 0){
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Помилка: введіть число більше за 0 > ";
        cin >> length;
    }

    cout << "Ширина (см) > ";
    cin >> width;
    while (cin.fail() || width <= 0){
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Помилка: введіть число більше за 0 > ";
        cin >> width;
    }

    cout << "Висота (см) > ";
    cin >> height;
    while (cin.fail() || height <= 0){
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Помилка: введіть число більше за 0 > ";
        cin >> height;
    }

    S = 2*(length*width + length*height + width*height);

    cout << fixed << setprecision(2);
    cout << "Площа поверхні: " << S << " кв.см." << endl;

    cout << endl;


    
    double km;
    const double versta = 1066.8;

    cout << "Перерахунок відстані з кілометрів у версти." << endl;
    cout << "Введіть кілометри > ";
    cin >> km;
    while (cin.fail() || km < 0) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Помилка: введіть число не менше 0 > ";
        cin >> km;
    }
    cout << "Ця відстань у верстах: " << km*1000/versta << " верст" << endl;

    return 0;
}