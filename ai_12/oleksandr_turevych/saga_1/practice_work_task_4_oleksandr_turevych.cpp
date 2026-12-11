#include <iostream>
#include <iomanip>
#include <limits>

using namespace std;

// 13. Параметри та аргументи функції використані для передачі ваги в грамах і ціни за кілограм у функцію розрахунку вартості
double calculateCost(int grams, double pricePerKg) {
    return (grams / 1000.0) * pricePerKg;
}

int main() {
    double pricePerKg = 0.0;
    bool isValid = false;

    // 8. Цикл do while використаний для перевірки коректності введеної ціни (ціна має бути додатною)
    do {
        cout << "Введіть ціну яблук за 1 кг (грн): ";
        if (!(cin >> pricePerKg)) {
            if (cin.eof()) {
                return 0;
            }
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Помилка: введіть коректне число (використовуйте крапку для дробової частини)." << endl;
            isValid = false;
        } else {
            int next = cin.peek();
            cin.ignore(10000, '\n');
            if (next != '\n' && next != ' ' && next != '\t' && next != '\r' && next != EOF) {
                cout << "Помилка: введіть коректне число без зайвих символів." << endl;
                isValid = false;
            } else if (pricePerKg <= 0) {
                cout << "Ціна має бути більшою за 0. Спробуйте ще раз." << endl;
                isValid = false;
            } else {
                isValid = true;
            }
        }
    } while (!isValid);

    cout << endl;
    cout << "Вага (г)\tВартість (грн)" << endl;
    cout << fixed << setprecision(2);

    int weight = 100;

    // 9. Цикл while використаний для формування таблиці вартості яблук від 100 г до 1000 г з кроком 100 г
    while (weight <= 1000) {
        double cost = calculateCost(weight, pricePerKg);
        cout << weight << "\t\t" << cost << endl;
        weight += 100;
    }

    return 0;
}
