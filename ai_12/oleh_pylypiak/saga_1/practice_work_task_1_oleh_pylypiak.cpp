#include <iostream>
#include <cmath>
using namespace std;

int main() {
    // 3. Використана дійсна з подвійною точністю змінна для точного зберігання вхідних параметрів
    double a = 0.7;
    double b = 0.05;
    double x = 0.5;
    // 14. Використані математичні операції та математичні функції для обчислення значень R та S за заданими формулами
    double R = (pow(x, 3) * (x+1)) / pow(b, 2) - pow(sin(x * (x+a)), 2);
    double S = sqrt((x * b) / a) + pow(cos(pow(x+b, 3)), 2);
    cout << "R = " << R << endl;
    cout << "S = " << S << endl;
    return 0;
}