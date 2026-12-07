#include <iostream>
#include <iomanip>
using namespace std;

// Вимога 13: функція з параметрами для обчислення вартості
// Вимога 17: передавання масивів через вказівники
double calculateCost(double* prices, int* quantities, int n) {
    // Вимога 3: змінна подвійної точності для загальної вартості
    double sum = 0;

    // Вимога 1: цілочисельна змінна для лічильника
    int i = 0;

    // Вимога 9: цикл while для перебору товарів
    while (i < n) {
        // Вимога 14: математичні операції для обчислення вартості
        sum += prices[i] * quantities[i];
        i++;
    }

    return sum;
}

int main() {
    // Вимога 4: цілочисельна константа для розміру масивів
    const int n = 2;

    // Вимога 6: одновимірні масиви для цін та кількості товарів
    double prices[n];
    int quantities[n];

    // Вимога 15: введення та виведення даних
    cout << "Обчислення вартості покупки." << endl;
    cout << "Введіть початкові дані:" << endl;

    cout << "Ціна зошита (грн.) > ";
    cin >> prices[0];

    cout << "Кількість зошитів > ";
    cin >> quantities[0];

    cout << "Ціна олівця (грн.) > ";
    cin >> prices[1];

    cout << "Кількість олівців > ";
    cin >> quantities[1];

    // Вимога 13: виклик функції з передаванням аргументів
    double total = calculateCost(prices, quantities, n);

    // Вимога 15: виведення загальної вартості покупки
    cout << fixed << setprecision(2);
    cout << "Вартість покупки: " << total << " грн." << endl;

    return 0;
}