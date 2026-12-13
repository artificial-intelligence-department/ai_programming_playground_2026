#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

double cylinder(double r , double h) // параметри та аргументи функції: r і h передаються у функцію як аргументи
{
    const double PI = 3.141592653589793238;
    double V = PI * pow(r , 2) * h; // обчислення об'єму циліндра за формулою V = π * r^2 * h
    return V;
}
double opir(double r1 , double r2 , double r3)
{
    double R = r1 + r2 + r3;
    return R;
}

int main()
{
    // ПЕРША УМОВА: об'єм циліндра
    double r , h;
    cout << "=== Обчислення об'єму циліндра ===" << endl << "Введіть радіус циліндра(см): ";
    cin >> r;
    cout << endl << "Введіть висоту циліндра(см): ";
    cin >> h;
    cout << endl << "Об'єм циліндра(см. куб): ";
    cout << fixed << setprecision(2) << cylinder(r , h) << endl;
    

     // ДРУГА УМОВА: опір трьох послідовно сполучених резисторів
    cout << " === Опір трьох послідовно сполучених резисторів === " << endl;
    double r1 , r2 , r3;
    cout << "Введіть опір першого резистора(Ом): ";
    cin >> r1;
    cout << endl << "Введіть опір другого резистора(Ом): ";
    cin >> r2;
    cout << endl << "Введіть опір третього резистора(Ом): ";
    cin >> r3;
    cout << endl << "Опір ланцюга(Ом): " << opir(r1 , r2 , r3) << endl;
    cout << "Для завершення натисніть клавішу <Enter>." << endl;
    cin.ignore();
    cin.get();
    return 0;
}