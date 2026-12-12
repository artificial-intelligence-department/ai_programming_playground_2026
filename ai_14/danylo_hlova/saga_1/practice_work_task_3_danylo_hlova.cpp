#include <iostream>

using namespace std;

//Критерій 16: в коді використано свою структуру даних
struct Product {
    //Критерій 4: в коді використана як мінімум одна цілочисельна константа
    const int price;
    double amount;
};

int main() {
    cout << "--- Задача 1: Обчислення об'єму паралелепіпеда ---" << endl;

    double a, b, c;
    cout << "Обчислення об'єму паралелепіпеда." << endl;
    cout << "Введіть в одному рядку довжину, ширину і висоту паралелепіпеда (в сантиметрах)." << endl;
    cout << "Числа розділяйте пропусками." << endl;
    cout << "Після введення останнього числа натискуйте <Enter> ";

     //Критерій 15: в коді використано оператори виведення та введення даних
    cin >> a >> b >> c;

    cout << "Об'єм паралелепіпеда " << a * b * c << " см.куб." << endl << endl;


    cout << "--- Задача 2: Обчислення вартості покупки ---" << endl;

    Product tomatoes = {85, 0};
    Product cucumbers = {70, 0};
    Product dill = {15, 0};

    cout << "Вага помідорів (кг): ";
    cin >> tomatoes.amount;

    cout << "Вага огірків (кг): ";
    cin >> cucumbers.amount;

    cout << "Кількість пучків кропу (шт.): ";
    cin >> dill.amount;

    double total = tomatoes.price * tomatoes.amount + cucumbers.price * cucumbers.amount + dill.price * dill.amount;
    cout << "Вартість покупки: " << total << " грн." << endl;

    return 0;
}