#include <iostream>
#include <iomanip>

using namespace std;

double readDouble(const char *prompt, bool notZero = false, bool natural = false) {
    double value;

    while (true) {
        // Критерій 15: оператори введення та виведення - виводить запит і зчитує значення
        cout << prompt;
        if (!(cin >> value)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Потрібно ввести число.\n";
            // Критерій 11: break і continue - break виходить з циклу, continue переходить до наступного введення
            continue;
        }
        if (natural && value < 0) {
            cout << "Введіть додатнє число.\n";
            continue;
        }
        if (value == 0 && notZero) {
            cout << "Значення не може дорівнювати нулю.\n";
            continue;
        }
        break;
    }
    return value;
}

int main() {
    cout << "Обчислення сили струму в електричному ланцюзі.\n\n";
    cout << "Введіть початкові дані: " << endl;

    double U = readDouble("Напруга (вольт) > ", false, true);
    
    double R = readDouble("Опір (Ом) > ", true, true);

    cout << "Сила струму: " << U / R << " Ампер.\n\n";
    
    cout << "Обчислення різниці творів чисел a, b, c, d.\n\n";
    double a = readDouble("a = ");
    double b = readDouble("b = ");
    double c = readDouble("c = ");
    double d = readDouble("d = ");

    cout << "Різниця творів чисел a, b, c, d дорівнює: " << fixed << setprecision(7) <<(a * b) - (c * d) << endl;
    
    return 0;
}