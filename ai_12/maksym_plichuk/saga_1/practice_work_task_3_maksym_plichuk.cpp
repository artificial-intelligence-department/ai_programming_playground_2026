#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

int main (){
    //Умова 1 Обчислення об'єму циліндра
    double r, h, v;

    cout << "Обчислення об'єму циліндра." << endl;
    cout << "Введіть початкові дані:" << endl;
    
    cout << "Радіус основи (см) > ";
    cin >> r;
    
    cout << "Висота циліндра (см) > ";
    cin >> h;

    v = M_PI * r * r * h;

    cout << "Об'єм " << setprecision(2) << fixed << v << " см.куб." << endl;


    //Умова 2  Обчислення опору електричний ланцюгу складається з трьох послідовно сполучених резисторів.

    double resistanceArr[3];    //6. в коді використаний одновимірний масив -- для зберігання значень опору
    int counter = 0;
    double totalResistance = 0;
    while (counter < 3) //9. в коді використаний while цикл -- для введеня трьох значень опору
    {
        cout << "\nВведіть опір " << counter + 1 << " резистора: ";
        cin >> resistanceArr[counter];
        totalResistance += resistanceArr[counter];
        counter++;
    }
    cout << "Опір трьох резисторів разом: " << totalResistance << endl;
    return 0;
}