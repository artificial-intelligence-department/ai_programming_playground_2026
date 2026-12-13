#include <iostream>
#include <cmath>

using namespace std;

int main()
{
    double x;
    double const h = 0.1;
    int count = 0; // цілочисельна змінна: лічильник кількості від'ємних значень функції
    for(float i = 0.3; i <= 5; i += h) // цикл for: перебирає значення x від 0.3 до 5 з кроком h
    {
        x = i;
        double y = cos(pow(x , 2)) * exp(-x);
        if(y < 0)  // умовний оператор: перевіряє, чи значення функції від'ємне
        {
            count++;
        }
    }
    // виведення даних
    cout << "Вхідні дані: " << endl << "Функція - cos(x^2) * e^(-x)" << endl << "h = " << h << endl << "x[0.3;5]" << endl;
    cout << "Кількість разів коли фунція приймає негативне значення: " << count << endl;
    return 0;
}