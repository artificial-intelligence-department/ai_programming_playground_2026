#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

int main() {
    double a, b;
    int d;
    cout << "Обчислення вартості покупки."  << endl << "Введіть початкові дані:" << endl << "Ціна зошита (грн.) > ";
    cin >> a;
    cout << "Ціна обкладинок (грн.) > ";
    cin >> b;
    cout << "Кількість комплектів (грн.) > ";
    cin >> d;
    cout << "Вартість покупки: " << fixed << setprecision(2) << (a + b) * d << " грн." << endl;


    return 0;
}