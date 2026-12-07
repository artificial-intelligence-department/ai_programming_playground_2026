/* 
Petro Stetsiuk 
AI-12 
Task 4
Variant 8
*/
#include <iostream>
using namespace std;

// Рекурсивна функція з параметром n: рахує суму перших n членів ряду
double sum(int n) {
    if (n == 1) return 1;               // зупинка рекурсії
    return 1.0 / n + sum(n - 1);        // функція викликає саму себе
}

int main() {
    int n;

    // Цикл do while: запитує n, поки не буде введено правильне число
    do {
        cout << "Введіть n (від 1 до 10000): ";
        cin >> n;
        cin.clear();                    // скидаємо помилку введення
        cin.ignore(1000, '\n');         // прибираємо залишки вводу
    } while (n < 1 || n > 10000);

    cout << "Сума = " << sum(n) << endl;   // n передається як аргумент
}