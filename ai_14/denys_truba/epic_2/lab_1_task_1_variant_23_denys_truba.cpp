#include <iostream>

using namespace std;

int main() {
    // --- 1. Обчислення для типу float ---
    float af = 1000.0f;
    float bf = 0.0001f;

    float sum_f = af + bf;
    float f1 = sum_f * sum_f * sum_f;  // (a + b)^3
    float f2 = af * af * af;           // a^3
    float f3 = 3 * af * af * bf;       // 3a^2b
    float f4 = f2 + f3;                // a^3 + 3a^2b
    float num_f = f1 - f4;             // Чисельник

    float f5 = 3 * af * bf * bf;       // 3ab^2
    float f6 = bf * bf * bf;           // b^3
    float den_f = f5 + f6;             // Знаменник

    float res_f = num_f / den_f;

    // --- 2. Обчислення для типу double ---
    double ad = 1000.0;
    double bd = 0.0001;

    double sum_d = ad + bd;
    double d1 = sum_d * sum_d * sum_d; // (a + b)^3
    double d2 = ad * ad * ad;          // a^3
    double d3 = 3 * ad * ad * bd;      // 3a^2b
    double d4 = d2 + d3;               // a^3 + 3a^2b
    double num_d = d1 - d4;            // Чисельник

    double d5 = 3 * ad * bd * bd;      // 3ab^2
    double d6 = bd * bd * bd;          // b^3
    double den_d = d5 + d6;            // Знаменник

    double res_d = num_d / den_d;

    // --- Вивід результатів ---
    cout << "Результат (float):  " << res_f << endl;
    cout << "Результат (double): " << res_d << endl;

    return 0;
}