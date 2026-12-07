#include <iostream>
#include <cmath>
using namespace std;

// Вимога 16: власна структура даних - групування вхідних параметрів формули
struct InputData {
    // Вимога 3: дійсні змінні подвійної точності (double) - поля структури
    double x;
    double y;
    double z;
};

// Вимога 12: рекурсивна функція - піднесення числа до цілого степеня
// Вимога 13: параметри функції (base, exp)
double power(double base, int exp) {
    // Вимога 1: цілочисельна змінна (int) - умова виходу з рекурсії
    int zero = 0;
    if (exp == zero) {
        return 1.0;
    }
    return base * power(base, exp - 1);
}

// Вимога 17: вказівники - запис результату обчислення Q напряму за адресою в пам'яті
// Вимога 13: параметри функції (z, resultQ)
void calcQ(double z, double* resultQ) {
    // Вимога 14: математичні операції та функції - pow, cos, atan
    *resultQ = pow(cos(atan(1.0 / z)), 2);
}

int main() {
    // Вимога 4: цілочисельні константи (const int) - показники степенів у формулі
    const int EXP_2 = 2;
    const int EXP_3 = 3;
    const int EXP_4 = 4;

    // Вимога 2: дійсні змінні (float) - точні числові коефіцієнти формули
    float one = 1.0f;
    float two = 2.0f;

    // Вимога 16: ініціалізація змінної власної структури
    InputData data = {0.25, 0.79, 0.81};

    // Вимога 3: дійсні змінні подвійної точності (double) - результати обчислень
    // Вимога 13: передача аргументів у функцію power()
    // Вимога 14: математичні операції та функції - sin, pow, fabs
    double P = (one + pow(sin(data.x + one), EXP_2)) / 
               (two + fabs(data.x - (two * power(data.x, EXP_3)) / 
               (one + power(data.x, EXP_2) * power(data.y, EXP_3)))) + 
               power(data.x, EXP_4);

    double Q = 0.0;
    // Вимога 17: передача адреси змінної Q  у функцію через вказівник
    calcQ(data.z, &Q);

    // Вимога 15: оператор виведення - результати P і Q
    cout << "P: " << P << "\nQ: " << Q << endl;
    
    return 0;
}
