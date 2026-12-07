#include <iostream>
#include <cmath>

using namespace std;

int main() {
    //використана дійсна змінна для для обрахунку формули
    float b = 1.2;
    //використано цикл for для обрахунку формули при різних значеннях
    for(float a = 1; a <= 2; a += 0.5) {
        for(float x = 0; x <= 1; x += 0.2) {
            float y1 = 4*a*pow(x, 2) + 37*x + b;
            float y2 = a - 0.5;
            float y = y1/y2;
            cout << "При a = " << a << ", x = " << x << ":" << endl;
            cout << "y = " << y << ";" << endl << endl;
        }
    }
    return 0;
}