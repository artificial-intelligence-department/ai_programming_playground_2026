#include <iostream>
#include <iomanip>
using namespace std;

int main() {
    cout << setprecision(2) << fixed;

    cout << "Обчислення 1: об'єм паралелепіпеда" << endl;

    double length, width, height;

    cout << "Введіть в одному рядку довжину, ширину і висоту (см) через пропуск: ";
    cin >> length >> width >> height;
    
    cout << "Об'єм паралелепіпеда: " << length * width * height << " см.куб." << endl;

    cout << endl;

    cout << "Обчислення 2: Вартість покупки" << endl;
    
    // Вимога: дійсна змінна (float). Використовується для ваги овочів та цін, які є дробовими числами.
    float tomatoPrice, tomatoKg, cucumberPrice, cucumberKg, dillPrice;
    
    // Вимога: цілочисельна змінна (int). Використовується для кількості пучків кропу, яка є цілим числом.
    int dillCount;

    cout << "Введіть в одному рядку ціну помідорів (грн/кг) і вагу (кг) через пропуск: "; 
    cin >> tomatoPrice >> tomatoKg;

    cout << "Введіть в одному рядку ціну огірків (грн/кг) і вагу (кг) через пропуск: ";
    cin >> cucumberPrice >> cucumberKg;

    cout << "Введіть в одному рядку ціну одного пучка кропу (грн/шт) і кількість пучків (шт) через пропуск: ";
    cin >> dillPrice >> dillCount;

    float totalCost = tomatoPrice * tomatoKg + cucumberPrice * cucumberKg + dillPrice * dillCount;

    cout << "Загальна вартість покупки: " << totalCost << " грн." << endl;

    return 0;
}