#include <iostream>
#include <cmath>

using namespace std;

int main() {
    //використано цілочисельні константи для задання сторін трикутника
    const int a = 5;
    const int b = 7;
    const int c = 10;
    double p = (a + b + c)/2.0;
    //використано математичні операції та математичні функції для обрахунку площі
    double S = sqrt(p*(p - a)*(p - b)*(p - c));
    cout << "p = " << p << ", S = " << S  << ";" << endl;
    cout << "Висоти трикутника: " << endl;
    double ha = (2*S)/a;
    double hb = (2*S)/b;
    double hc = (2*S)/c;
    cout << "h_a = " << ha << ", h_b = " << hb << ", h_c = " << hc << "." << endl; 
    return 0;
}