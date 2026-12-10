// Sofiia Lis AI-11 Saga 1, task 4, variant 19
#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

const float a = 0.5;

int main() {
    cout << "Таблиця значень функції y = |x| при x є [-4; 4]" << endl;
    cout << "+--------------------+" << endl;    
    float x = -4;
    // 9. Використано while цикл
    while(x <= 4) {
        cout << fixed << setprecision(1) << "| x = " << setw(4) << x << " | y = " << fabs(x) << " |" << endl;
        x += a;
    }
    cout << "+--------------------+" << endl;
    return 0;
}