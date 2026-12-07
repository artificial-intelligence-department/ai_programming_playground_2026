#include <iostream>
#include <cmath>

using namespace std;

int main(){
    //в коді використана як мінімум одна дійсна змінна(для зберігання значень a, b ,c)
    float a = 0.3;
    float b = 0.9;
    float x = 0.53;

    //в коді використано математичні операції та математичні функції(для обчислення значення результату)
    double Y = (pow(a, 2 * x) + (pow(b, -x) * cos(a+b) * x)) / abs(x+1);
    double R = sqrt(pow(x, 2) + b) - (pow(b, 2) * pow(sin(x + a), 3)) / x;

    cout << "Y: " << Y << " R: " << R;
}