#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

const double pi = acos(-1.0);

void print_separator() {
    cout << "\n=========================================================================\n\n";
}

void deposit() {
    cout << "Обчислення величини доходу по внеску." << endl;
    cout << "Введіть початкові дані:" << endl;

    double dep, p;
    int term;

    cout << "Величина внеску (грн.) > ";
    cin >> dep;
    cout << "Термін внеску (днів) > ";
    cin >> term;
    cout << "Процентна ставка (річних в %) > ";
    cin >> p;

    double income = dep * p / 100 * term / 365;
    double total = dep + income;

    cout << fixed << setprecision(2);
    cout << "Дохід: " << income << " грн." << endl;
    cout << "Сума, після закінчення терміну внеску: " << total << " грн." << endl;
}

void hollow_cylinder() {
    cout << "Обчислення об'єму порожнистого циліндра." << endl;
    cout << "Введіть початкові дані:" << endl;

    double r1, r2, h;

    cout << "Радіус циліндра (r1) > ";
    cin >> r1;
    cout << "Радіус отвору (r2) > ";
    cin >> r2;
    cout << "Висота циліндра (h) > ";
    cin >> h;

    double V = pi * h * (r1 * r1 - r2 * r2);

    cout << fixed << setprecision(2);
    cout << "Об'єм циліндра: " << V << endl;
}

int main() {
    deposit();
    print_separator();
    hollow_cylinder();
}