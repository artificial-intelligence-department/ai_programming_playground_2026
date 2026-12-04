#include <iostream>
#include <iomanip>

using namespace std;

// Критерій 13: в коді використано параметри та аргументи функції
double Volume(double a) {
    return a*a*a;
}

double Resistance(double r1, double r2) {
    return (r1 * r2) / (r1 + r2);
}

int main() {
    // Критерій 1: в коді використана як мінімум одна цілочисельна змінна використано в Завданні 3)
    int task = 1;
    cout << "=== " << task << ". Обчислення об'єму куба ===\n";
    double edge = 0.0;
    cout << "Введіть довжину ребра (см) і натисніть клавішу <Enter>: ";
    cin >> edge;

    double volume = Volume(edge);
    cout << fixed << setprecision(2);
    cout << "Об'єм куба: " << volume << " куб.см.\n\n";

    task = 2;
    cout << "=== " << task << ". Обчислення опору електричного ланцюга, що складається з двох паралель сполучених резисторів ===\n";
    double r1 = 0.0;
    double r2 = 0.0;
    cout << "Введіть опір першого резистора (Ом): ";
    cin >> r1;
    cout << "Введіть опір другого резистора (Ом): ";
    cin >> r2;

    if (r1 > 0.0 && r2 > 0.0) {
        double totalResistance = Resistance(r1, r2);
        cout << fixed << setprecision(2);
        cout << "Загальний опір: " << totalResistance << " Ом\n";
    } else {
        cout << "Опори мають бути додатними.\n";
    }

    return 0;


}