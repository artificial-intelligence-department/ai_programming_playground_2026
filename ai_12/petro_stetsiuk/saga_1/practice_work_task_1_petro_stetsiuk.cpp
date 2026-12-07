/* 
Petro Stetsiuk 
AI-12 
Task 1 
Variant 20 
*/
#include <iostream>
#include <cmath>
using namespace std;
int main() {
    double a = 0.5, b = 2.9, x = 0.3;   // вхідні дані (тип double)

    // Обчислення alpha та beta за допомогою математичних функцій 
    double alpha = (pow(a, x) + pow(b, -x) * sin(a - b)) / sqrt(fabs(a - b));
    double beta = a * exp(-sqrt(a)) * cos(b * x / a);

    cout << "alpha = " << alpha << endl;   // виведення результатів
    cout << "beta = " << beta << endl;
}