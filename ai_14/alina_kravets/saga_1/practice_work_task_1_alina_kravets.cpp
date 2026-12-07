#include <iostream>
#include <cmath>

using namespace std;

int main()
{
    float a = 0; //Пункт 2 - дійсна змінна - довжини сторін, висот, півперимитер, добуток формули Герона
    float b = 0;
    float c = 0;

    cout << "Введіть сторону а: "; //Пункт 15 - оператори введення і виведення - ввід значень, вивід підказок і результатів
    cin >> a;
    cout << "Введіть сторону b: ";
    cin >> b;
    cout << "Введіть сторону c: ";
    cin >> c;

    float p = (a + b + c)/2;
    float product = p * (p - a) * (p - b) * (p - c);

    float ha = 2/a * sqrt(product); //Пункт 14 - математичні операції, математичні функції - необхідні розрахунки
    float hb = 2/b * sqrt(product);
    float hc = 2/c * sqrt(product);

    cout << "Висота, проведеня до сторони a: " << ha << endl;
    cout << "Висота, проведеня до сторони b: " << hb << endl;
    cout << "Висота, проведеня до сторони c: " << hc << endl;

    return 0;
}