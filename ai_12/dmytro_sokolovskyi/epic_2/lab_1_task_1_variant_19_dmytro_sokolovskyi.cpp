/*
    Lab 1, Task 1, варіант 19
    Соколовський Дмитро
    ШІ-12
*/
#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

int main()
{
     // Вхідні дані: a = 100, b = 0.001 для типів float і double
    float const a_float = 100.0f;
    float const b_float = 0.001f;
    double const a_double = 100.0;
    double const b_double = 0.001;
    float result_float;
    double result_double;
    
     // Рахуємо по частинах через проміжні змінні, для типу float:
    float sum4_float = pow(a_float + b_float , 4);
    float vuraz_ch_float = pow(a_float , 4) + 4 * pow(a_float , 3) * b_float + 6 * pow(a_float , 2) * pow(b_float , 2);
    float vuraz_zn_float = 4 * a_float * pow(b_float , 3) + pow(b_float , 4);
    float riz_float = sum4_float - vuraz_ch_float;
    result_float = riz_float / vuraz_zn_float;

    // Те саме для типу double
    double sum4_double = pow(a_double + b_double , 4);
    double vuraz_ch_double = pow(a_double , 4) + 4 * pow(a_double , 3) * b_double + 6 * pow(a_double , 2) * pow(b_double , 2);
    double vuraz_zn_double = 4 * a_double * pow(b_double , 3) + pow(b_double , 4);
    double riz_double = sum4_double - vuraz_ch_double;
    result_double = riz_double / vuraz_zn_double;

    // Виводимо з 10 знаками після коми, щоб було видно різницю між float і double
    cout << setprecision(10);
    cout << "a = 100, b = 0.001" << endl;
    cout << "--- float ---" << endl;
    cout << "Результат = " << result_float << endl << endl;
 
    cout << "--- double ---" << endl;
    cout << "Результат = " << result_double << endl << endl;
    return 0;
}