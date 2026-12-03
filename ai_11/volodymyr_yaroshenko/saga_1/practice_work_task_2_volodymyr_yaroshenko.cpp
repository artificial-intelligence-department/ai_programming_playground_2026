#include <iostream>
#include <cmath>
using namespace std;

int main() {
int hx = 2, hy =1;
double z =0;
// [Вимога 10] Цикл for: перебирає x від 1 до 10 з кроком hx
for(int x =1; x <=10; x+=hx) {
    if(x == 5) { cout << "Знаменник (x-5) не може дорівнювати нулю.\n"; continue;}
    for(int y=-4; y<=3; y+=hy) {
        // [Вимога 5] Умовні оператори if else: якщо x > y то один вираз, якщо ні інший  
        if(x > y) {
            z = pow(x, 2) / pow((x-5), 3);
            cout << "x = " << x << ", y = " << y << " : z = " << z << endl;
            z = 0;
        }
        else {
            z = pow((x-2), 3)/ (y * pow((x-5), 4));
            cout << "x = " << x << ", y = " << y << " : z = " << z << endl;
            z = 0;
        }
    }
}
    return 0;
}