#include <iostream>
#include <cmath>

using namespace std;

int main(){
    
    double a = 0.5, b = 2.9, x = 0.3;  // Критерій 3: змінні double - зберігають a, b, x та результати U, F

    double ex = exp(-x);  // Критерій 14: математичні операції та функції (exp, cos, sin, pow, log, fabs) - обчислення формул
    double bx = b * x;
    double u = (pow(a, 3) + ex * cos(bx)) / (bx - ex * sin(bx) + 1.0);
    double f = exp(2 * x) * log(a + x) - pow(b, 3 * x) * log(fabs(x - b));

    cout << "U = " << u << endl;
    cout << "F = " << f << endl;
    return 0;
}