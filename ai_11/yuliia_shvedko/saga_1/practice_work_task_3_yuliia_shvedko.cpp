#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

int main() {
    //використано оператори введення та виведення даних
    cout << "//Обчислення величини доходу по внеску" << endl << endl;
    cout << "Введiть початкові дані:" << endl;
    cout << "Величина внеску (грн) > ";
    int v;
    cin >> v;
    if(cin.fail() || v < 1) {
        cout << "Величина внеску має бути цілим додатнім числом!" << endl;
        return 0;
    }
    cout << "Термін внеску (днів) > ";
    int d;
    cin >> d;
    if(cin.fail() || d < 1) {
        cout << "Термін внеску має бути цілим додатнім числом!" << endl;
        return 0;  
    }
    cout << "Процентна ставка (річних у %) > ";
    int p;
    cin >> p;
    if(cin.fail() || p < 1 || p > 100) {
        cout << "Процентна ставка має бути цілим числом від 1 до 100!" << endl;
        return 0;
    }
    double u = (v * p * d)/(100.0 * 365.0);
    cout << fixed << setprecision(2);
    cout << "Дохід: " << u << " грн." << endl;
    cout << "Сума, після закінчення терміну внеску: " << v + u << " грн." << endl;
    cout << endl << endl;

    cout << "//Обчислення об'єму порожнистого циліндра" << endl << endl;
    cout << "Введiть початкові дані:" << endl;
    cout << "Радіус циліндра > ";
    double r1;
    cin >> r1;
    if(cin.fail() || r1 <= 0) {
        cout << "Радіус циліндра має бути додатнім числом!" << endl;
        return 0;
    }
    cout << "Радіус отвору > ";
    double r2;
    cin >> r2;
    if(cin.fail() || r2 <= 0 || r2 >= r1) {
        cout << "Радіус отвору має бути додатнім числом меншим за радіус!" << endl;
        return 0;
    }
    cout << "Висота циліндра > ";
    double h;
    cin >> h;
    if(cin.fail() || h <= 0) {
        cout << "Висота циліндра має бути додатнім числом!" << endl;
        return 0;
    }
    //використана дійсна з подвійною точністю змінна для точного обрахунку об'єму порожнистого циліндра
    double V = M_PI * h * (pow(r1, 2) - pow(r2, 2));
    cout << "Об'єм порожнистого циліндра: " << V << endl;
    return 0;
}