
//Варіант 12 
#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

//  Власна структура даних зберігає вхідні параметри задачі (16)
struct Params {
    double x, y;
    double a, b;
};

//  Функція з параметрами та аргументами (13)
// приймає структуру за вказівником і повертає значення P
double calcP(const Params* p) {  // вказівник на структуру (17)
   
    double z = p->a * pow(p->x, 3) + p->b * pow(p->y, 2) - p->a * p->b;

    
    double w = p->a * pow(p->x, 3) + p->b * pow(p->y, 2) - p->a;

    //  Математичні операції та функції(14)
    double numerator   = pow(sin(z), 3);
    double denominator = cbrt(pow(w, 2) + M_PI);

    // [Вимога 5] Умовний оператор: захист від ділення на нуль
    // (тут знаменник завжди > 0, бо додається pi, але перевірка не зайва)
    if (denominator == 0) {
        cout << "Помилка: ділення на нуль!" << endl;
        return 0;
    }

    return fabs(numerator / denominator) + tan(z);
}

int main() {
    //  Цілочисельна константа: кількість знаків після коми у виводі (4)
    const int PRECISION = 6;

        //  Цілочисельна змінна (1)
    int variant = 12;

    // Змінна типу float (дійсна) коефіцієнт a (2)
    float a = 3.5f;

    // Змінні типу double подвійна точність решта даних (3)
    // та результат, щоб мінімізувати похибку обчислень
    double x = 0.25, y = 1.31, b = 0.9;

    
    Params data = {x, y, a, b};

    //  Оператори виведення даних (15)
    cout << "x = " << data.x << ", y = " << data.y
         << ", a = " << data.a << ", b = " << data.b << endl;

    
    double P = calcP(&data);

    cout << fixed << setprecision(PRECISION);
    cout << "P = " << P << endl;
    cout << "Варіант: " << variant;

    return 0;
}