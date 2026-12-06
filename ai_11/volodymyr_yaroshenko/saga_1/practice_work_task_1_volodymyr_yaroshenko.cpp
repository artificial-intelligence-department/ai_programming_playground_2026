#include <iostream>
#include <cmath>
using namespace std;

int main() {
// [Вимога 2] Дійсна змінна (float): вхідні значення x та y
float x = 1.2;
float y = -0.8;
// [Вимога 3] Дійсна змінна подвійної точності (double): результати s та z
double s =0, z =0;
// [Вимога 1] Цілочисельна змінна: показник степеня і лічильник циклу
int k = 1;
// [Вимога 9] Цикл while: додає доданки x^k/k для k від 1 до 4
    while (k <= 4) {
        // [Вимога 14] Математична функція pow: x у степені k
        s += pow(x, k) / k;
        k++;
    }   
z = (sin(pow(x, 3)) + pow(cos(y), 2));
cout << s <<' ' << z;
    return 0;
}