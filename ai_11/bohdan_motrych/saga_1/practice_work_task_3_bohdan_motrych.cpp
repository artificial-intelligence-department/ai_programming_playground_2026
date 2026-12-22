#include <iostream>
#include <iomanip>
using namespace std;

double cubeVolume(double edge) { // Критерій 13: параметри та аргументи функції
    return (edge * edge * edge);
}

double trapezoidArea(double a, double b, double h) {
    return ((a + b) / 2) * h;
}

int main() {
    double edge;
    double a, b, h;

    cout << "Обчислення об'єму куба" << endl;
    cout << "Введіть довжину ребра (см): ";
    cin >> edge; // Критерій 15: введення та виведення даних

    cout << fixed << setprecision(2);

    cout << "Об'єм куба: " << cubeVolume(edge) << " куб. см." << endl;

    cout << endl;
    cout << "Обчислення площі трапеції" << endl;

    cout << "Введіть довжину першої основи (см): ";
    cin >> a;

    cout << "Введіть довжину другої основи (см): ";
    cin >> b;

    cout << "Введіть довжину висоти (см): ";
    cin >> h;

    cout << "Площа трапеції: " << trapezoidArea(a, b, h) << " кв. см." << endl;

    return 0;
}