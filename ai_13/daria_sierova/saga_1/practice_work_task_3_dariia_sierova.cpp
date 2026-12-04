#include <iostream>
#include <cmath>
using namespace std;
//Вимога 16: використано свою структуру даних (struct)
struct coord{
    int x;
    int y;
};

int main(){
    coord first, second, third;

    cout << "Обчислення площі трикутника.\n  Введіть координати кутів(числа розділяйте пропуском): \n";

    cout << "x1,y1 > ";
    cin >> first.x >> first.y;

    cout << "x2,y2 > ";
    cin >> second.x >> second.y;
    cout << "x3,y3 > ";
    cin >> third.x >> third.y;

    double S;
    double a, b, c, p;

    a = sqrt(pow(second.x - first.x, 2) + pow(second.y - first.y, 2));
    b = sqrt(pow(third.x - second.x, 2) + pow(third.y - second.y, 2));
    c = sqrt(pow(first.x - third.x, 2) + pow(first.y - third.y, 2));

    if (a + b <= c || a + c <= b || b + c <= a) {
        cout << "трикутник не існує." << endl;
    } else {
        p = (a + b + c) / 2;
        S = sqrt(p * (p - a) * (p - b) * (p - c));
        cout << "Площа трикутника: " << S << endl;
    }

    cout << "\nОбчислення вартості покупки\n";
    //Вимога 2: використана дійсна змінна (float)
    float priceo = 0.00;
    float pricez = 0.00;
    int counto, countz;

    cout << "Введіть вартість олівців і зошитів через пробіл відповідно:";
    cin >> priceo >> pricez;
    if(cin.fail() || priceo <= 0 || pricez <= 0){
        cout << "Вартість має бути більша за 0 та  бути числом" << endl;
        return 0;
    }

    cout << "Введіть кількість олівців і зошитів через пробіл відповідно:";
    cin >> counto >> countz;
    if(cin.fail() || counto < 0 || countz < 0){
        cout << "Кількість не може бути від'ємною та має бути числом" << endl;
        return 0;
    }

    float budget = priceo * counto + pricez * countz;
    cout << "Вартість покупки:" << budget << endl;

    return 0;
}