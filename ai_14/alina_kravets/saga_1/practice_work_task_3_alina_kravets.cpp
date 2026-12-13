#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

int main()
{
    cout << "---Частина перша: площа трикутника---" << endl;
    int x1 = 0; //Пункт 1 - цілочисельна змінна - координати кутів
    int y1 = 0;
    int x2 = 0;
    int y2 = 0;
    int x3 = 0;
    int y3 = 0;

    cout << "Введіть координати кутів: " << endl;
    cout << "x1, y1: ";
    cin >> x1 >> y1;
    cout << "x2, y2: ";
    cin >> x2 >> y2;
    cout << "x3, y3: ";
    cin >> x3 >> y3;

    double a = sqrt(pow(x1 - x2, 2) + pow(y1 - y2, 2));
    double b = sqrt(pow(x3 - x2, 2) + pow(y3 - y2, 2));
    double c = sqrt(pow(x1 - x3, 2) + pow(y1 - y3, 2));

    double p = (a + b + c)/2;
    double area = sqrt(p * (p - a) * (p - b) * (p - c));
    cout << "Площа трикутника: " << area << " кв. од." << endl;

    cout << "---Частина друга: вартість покупки---" << endl;

    double p_nb = 0;
    int n_nb = 0;
    double p_p = 0; 
    int n_p = 0;

    cout << "Введіть ціну одного зошита: ";
    cin >> p_nb;
    cout << "Введіть кількість зошитів: ";
    cin >> n_nb;
    cout << "Введіть ціну одного олівця: ";
    cin >> p_p;
    cout << "Введіть кількість олівців: ";
    cin >> n_p;

    double price = p_nb * n_nb + p_p * n_p;
    cout << "Вартість покупки: " << fixed << setprecision(2) << price << " грн" << endl;

    return 0;
}