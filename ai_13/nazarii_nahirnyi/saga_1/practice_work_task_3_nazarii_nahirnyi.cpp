#include <iostream>
using namespace std;

const int DAYS_IN_YEAR = 365;
const double PI = 3.14159265358979;

int main() {
    cout.setf(ios::fixed);
    cout.precision(2);
    double deposit;
    int days;
    double rate;
    cout << "Обчислення величини доходу по внеску." << endl;
    cout << "Введіть початкові дані:" << endl;
    do {
        cout << "Величина внеску (грн.) > ";
        cin >> deposit;
    } while (deposit <= 0);
    do {
        cout << "Термін внеску (днів) > ";
        cin >> days;
    } while (days <= 0);
    do {
        cout << "Процентна ставка (річних в %) > ";
        cin >> rate;
    } while (rate <= 0);
    double income = deposit * rate / 100 * days / DAYS_IN_YEAR;
    cout << "Дохід: " << income << " грн." << endl;
    cout << "Сума, після закінчення терміну внеску: " << deposit + income << " грн." << endl;

    float h;
    float r1;
    float r2;
    cout << endl << "Обчислення об'єму порожнистого циліндра." << endl;
    do {
        cout << "Радіус циліндра r1 (см) > ";
        cin >> r1;
        cout << "Радіус отвору r2 (см) > ";
        cin >> r2;
        cout << "Висота циліндра h (см) > ";
        cin >> h;
    } while (r1 <= 0 || r2 <= 0 || h <= 0 || r2 >= r1);
    float v = PI * h * (r1 * r1 - r2 * r2);
    cout << "Об'єм: " << v << " куб.см." << endl;
    return 0;
}
