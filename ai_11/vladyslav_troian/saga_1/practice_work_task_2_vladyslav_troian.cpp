#include <iostream>
#include <cmath>
using namespace std;

int main()
{
    // Використав тип даних double для дійсних з подвійною точністю для точних розрахунків
    double h_x = 0.9;
    double h_y = 1;
    double z;
    double a = 1.7;
    double b = 2.3;
    const double eps = 1e-9; // точність з якою порівнюю дробові значення
    // використав for цикл для перебору усіх x
    for (double x = -1; x <= 1+eps; x += h_x){
        for (double y = -2; y <= 2+eps; y += h_y){
            // Використав математичні функції для обчислення виразів
            if ((x*y) <= 0){
                z = (pow(a, x) + pow(b, y));
                cout << "Значення z при (x, y) => " << "(" << x << ", " << y << ") = " << z << endl;
            } else if ((a*x*x + b*y*y*y) > eps && x*y > 0){ // використав умовний оператор if для перевірки значення y
                // Використав оператор cout для виведення інформації
                z = log(sqrt(a*x*x + b*y*y*y));
                cout << "Значення z при (x, y) => " << "(" << x << ", " << y << ") = " << z << endl;
            } else {
                cout << "Значення z при (x, y) => " << "(" << x << ", " << y << ") - Не існує" << endl;
            }
        }
    }
    return 0;
}   
