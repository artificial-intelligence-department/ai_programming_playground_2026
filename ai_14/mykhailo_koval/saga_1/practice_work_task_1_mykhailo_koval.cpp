#include <iostream>
#include <cmath>

using namespace std;

int main(){
    double alpha, betha;
    double a, b, x;
    a = 0.5;
    b = 2.9;
    x = 0.3;

    //14.в коді використано математичні операції +, -, *, / та математичні функції pow(), sin(), cos(), fabs(), sqrt()
    double num_alph = pow(a, x) + pow(b, (-x)) * sin(a - b); 
    double denom_alph = sqrt(fabs(a - b));
    alpha = num_alph / denom_alph;

    double e = exp(1.0);
    betha = a * pow(e, -(sqrt(a))) * cos((b * x) / a);
    
    //15.в коді використано оператори виведення та введення даних для виведення результатів обчислень
    cout << alpha << '\n';
    cout << betha << '\n';

    return 0;
}