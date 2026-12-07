#include <iostream>
#include <iomanip>
#include <cmath>

using namespace std;

int main(){
    double a,b,c;
    cout << "Обчислення об'єму паралелепіпеда." << endl << "Введіть початкові дані:" << endl;
    cout << "Довжина (см): "; 
    if(!(cin >> a)){cout << "Помилка. Некоректний ввід."; return 1;} //Використовую оператор введення для отримання значення довжини від користувача
    cout << "Ширина(см): "; 
    if(!(cin >> b)){cout << "Помилка. Некоректний ввід."; return 1;}
    cout << "Висота(см): "; 
    if(!(cin >> c)){cout << "Помилка. Некоректний ввід."; return 1;}

    double volume = a*b*c;

    cout << "Об'єм: " << fixed << setprecision(2) <<  volume << "куб.см." << endl << endl;

    const double mult = 405.9;
    double weight;

    cout << "Перерахунок ваги з фунтів в кілограми." << endl;
    cout << "Вага у фунтах: ";
    if(!(cin >> weight)){cout << "Помилка. Некоректний ввід."; return 1;}

    double res = weight*mult/1000.;

    cout << "Вага у кілограмах: " << fixed << setprecision(3) << res << "кг." << endl;

    return 0;
}