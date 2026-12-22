#include <iostream>
#include <iomanip>
using namespace std;

struct Product { // Критерій 16: структура даних
    string name;
    double pricePerKg;
};

int main() {
    Product apple;
    Product* ptr = &apple; // Критерій 17: вказівник

    cout << "Введіть назву продукта: ";
    cin >> ptr->name;

    cout << "Введіть вартість за 1 кг (UAH): ";
    cin >> ptr->pricePerKg;

    cout << endl;
    cout << "Таблиця вартості: " << ptr->name << endl;
    cout << "-----------------------------" << endl;
    cout << "Маса (г)" << setw(30) << "Вартість (UAH)" << endl;
    cout << "-----------------------------" << endl;

    for (int weight = 100; weight <= 1000; weight += 100) {
        double price = ptr->pricePerKg * weight / 1000.0;

        cout << setw(7) << weight
             << setw(15) << fixed << setprecision(2)
             << price << endl;
    }

    return 0;
}